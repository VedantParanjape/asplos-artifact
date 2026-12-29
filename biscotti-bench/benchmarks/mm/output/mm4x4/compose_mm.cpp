// Hand-rolled composition driver for (A*B)*C using two invocations of the
// Biscotti-emitted mm4x4 kernel, under ONE shared CryptoContext.
//
// Purpose: determine empirically whether Biscotti-emitted kernels can be
// chained at the ciphertext level, and if so what the seam costs.
//
// Three stages:
//   1. Single kernel under a shared depth-2 context: R1 = A*B. Validates the
//      shared-context/keys/build path and that one kernel decrypts correctly
//      at depth 2 (chain depth), not just its own emitted depth-1 context.
//   2a. ORACLE seam (insecure placeholder): decrypt R1, re-encrypt through the
//       kernel's own arg0/arg1 encoders, feed to kernel 2 with C. If this is
//       correct, the composition is LOGICALLY sound and the only missing piece
//       is doing that repack *homomorphically* (without the decrypt).
//   2b. DIRECT-feed seam: feed R1's output ciphertext straight into kernel 2's
//       A-slots (arg0,arg1). Tests whether kernel 1's output layout already
//       equals kernel 2's input layout (zero-rotation seam, "mode A").
//
// Not a benchmark; prints PASS/FAIL lines and exits 0.

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <vector>

#include "kernel.h"      // emitted mm_clone_0_0 API
#include "bench_hooks.h"  // gen_input_A/B, reference_matmul
#include "seam_tables.h"  // SEAM_ROTS, SEAM_ARG0, SEAM_ARG1 (generated)

using namespace lbcrypto;

static void dump(const char* tag, const std::vector<int32_t>& v) {
  std::cout << "  " << tag << " = [";
  for (size_t i = 0; i < v.size(); ++i)
    std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
  std::cout << "]\n";
}

int main() {
  constexpr int K = 4;

  // ---- inputs / plaintext references ----
  auto A = bench_hooks::gen_input_A(K, 42);  // [1..16]
  auto B = bench_hooks::gen_input_B(K, 43);  // [100..115]
  std::vector<int32_t> Cmat(K * K);
  for (int i = 0; i < K * K; ++i) Cmat[i] = (i % 3) + 1;  // small 1..3

  auto R1_ref = mm_bench::reference_matmul(A, B, K);          // A*B
  auto R2_ref = mm_bench::reference_matmul(R1_ref, Cmat, K);  // (A*B)*C

  // ---- one shared context, sized for the WHOLE chain depth (2 sequential
  // matmuls => multiplicative depth 2), matching the emitted BFV params. ----
  CCParamsT params;
  params.SetMultiplicativeDepth(3);  // mm -> square -> mm (MLP) = depth 3
  params.SetPlaintextModulus(65537);
  params.SetKeySwitchTechnique(HYBRID);
  CryptoContextT cc = GenCryptoContext(params);
  cc->Enable(PKE);
  cc->Enable(KEYSWITCH);
  cc->Enable(LEVELEDSHE);
  auto keys = cc->KeyGen();
  cc->EvalMultKeyGen(keys.secretKey);
  cc->EvalRotateKeyGen(keys.secretKey, {1});
  // Seam rotation keys for the homomorphic repack (Stage 2c). The kernel
  // itself only needs rotation {1}; these are the ADDITIONAL keys the
  // mode-B glue costs.
  {
    std::vector<int32_t> seam_rot_keys;
    for (int r : SEAM_ROTS)
      if (r != 0) seam_rot_keys.push_back(r);
    cc->EvalRotateKeyGen(keys.secretKey, seam_rot_keys);
  }

  std::cout << "Ring dim = "
            << cc->GetCryptoParameters()->GetElementParams()->GetRingDimension()
            << "  (usable slots = ringDim/2)\n";

  // ===== Stage 1: R1 = A * B =====
  auto a0 = mm_clone_0_0__encrypt__arg0(cc, A, keys.publicKey);
  auto a1 = mm_clone_0_0__encrypt__arg1(cc, A, keys.publicKey);
  auto b0 = mm_clone_0_0__encrypt__arg2(cc, B, keys.publicKey);
  auto b1 = mm_clone_0_0__encrypt__arg3(cc, B, keys.publicKey);
  auto R1 = mm_clone_0_0(cc, a0, a1, b0, b1);
  auto R1_dec = mm_clone_0_0__decrypt__result0(cc, R1, keys.secretKey);

  bool s1 = (R1_dec == R1_ref);
  std::cout << "\n[Stage 1] single kernel A*B under shared depth-2 context: "
            << (s1 ? "PASS" : "FAIL") << "\n";
  dump("ref  A*B", R1_ref);
  dump("dec  A*B", R1_dec);

  // ===== Stage 2a: ORACLE seam (decrypt + re-encrypt) =====
  // Insecure placeholder for a homomorphic repack: take R1's logical 16
  // values and re-encode them through kernel 2's own arg0/arg1 encoders.
  auto Aseam = R1_dec;  // the (A*B) matrix, in logical row-major form
  auto a0_2 = mm_clone_0_0__encrypt__arg0(cc, Aseam, keys.publicKey);
  auto a1_2 = mm_clone_0_0__encrypt__arg1(cc, Aseam, keys.publicKey);
  auto c0 = mm_clone_0_0__encrypt__arg2(cc, Cmat, keys.publicKey);
  auto c1 = mm_clone_0_0__encrypt__arg3(cc, Cmat, keys.publicKey);
  auto R2_oracle = mm_clone_0_0(cc, a0_2, a1_2, c0, c1);
  auto R2o_dec = mm_clone_0_0__decrypt__result0(cc, R2_oracle, keys.secretKey);

  bool s2a = (R2o_dec == R2_ref);
  std::cout << "\n[Stage 2a] (A*B)*C via ORACLE repack (decrypt+re-encrypt seam): "
            << (s2a ? "PASS" : "FAIL") << "\n";
  dump("ref  (A*B)*C", R2_ref);
  dump("dec  (A*B)*C", R2o_dec);

  // ===== Stage 2b: DIRECT feed (no repack) =====
  // Feed R1's output ciphertext straight into kernel 2's A-slots.
  auto R2_direct = mm_clone_0_0(cc, R1, R1, c0, c1);
  auto R2d_dec = mm_clone_0_0__decrypt__result0(cc, R2_direct, keys.secretKey);
  bool s2b = (R2d_dec == R2_ref);
  std::cout << "\n[Stage 2b] (A*B)*C via DIRECT feed (output layout == input layout?): "
            << (s2b ? "PASS (zero-rotation seam!)" : "FAIL (layouts differ)") << "\n";
  dump("ref  (A*B)*C", R2_ref);
  dump("dec  direct ", R2d_dec);

  // ===== Stage 2c: HOMOMORPHIC repack (mode B glue, no decrypt) =====
  // Build arg0_2 / arg1_2 directly from the ciphertext R1 using rotate + mask
  // + add. For each distinct rotation index, rotate R1 once and scatter the
  // selected slots into the accumulator via a 0/1 plaintext mask. This is the
  // secure replacement for the Stage-2a oracle.
  auto repack = [&](CiphertextT src,
                    const std::vector<std::pair<int, std::vector<int>>>& table) {
    CiphertextT acc;
    bool first = true;
    for (const auto& ent : table) {
      int rotIdx = ent.first;
      // 0/1 mask selecting this rotation's target slots.
      std::vector<int64_t> maskv(256, 0);
      for (int s : ent.second) maskv[s] = 1;
      auto mask = cc->MakePackedPlaintext(maskv);
      CiphertextT rotated = (rotIdx == 0) ? src : cc->EvalRotate(src, rotIdx);
      CiphertextT term = cc->EvalMult(rotated, mask);  // ct * plaintext
      if (first) { acc = term; first = false; }
      else cc->EvalAddInPlace(acc, term);
    }
    return acc;
  };

  // Period-factored repack: build only the first 64-slot period, then
  // replicate it across the 256-slot layout with 2 rotate-adds. The layout is
  // exactly 4 identical copies of a 64-slot block, so this is exact.
  auto repack_fast = [&](CiphertextT src,
                         const std::vector<std::pair<int, std::vector<int>>>& table) {
    CiphertextT acc;
    bool first = true;
    for (const auto& ent : table) {
      int rotIdx = ent.first;
      std::vector<int64_t> maskv(256, 0);
      for (int s : ent.second) maskv[s] = 1;
      auto mask = cc->MakePackedPlaintext(maskv);
      CiphertextT rotated = (rotIdx == 0) ? src : cc->EvalRotate(src, rotIdx);
      CiphertextT term = cc->EvalMult(rotated, mask);
      if (first) { acc = term; first = false; }
      else cc->EvalAddInPlace(acc, term);
    }
    // acc now holds period 0 in slots [0,64). Replicate to [64,256).
    cc->EvalAddInPlace(acc, cc->EvalRotate(acc, SEAM_REPLICATE[0]));  // -> [0,128)
    cc->EvalAddInPlace(acc, cc->EvalRotate(acc, SEAM_REPLICATE[1]));  // -> [0,256)
    return acc;
  };

  std::vector<CiphertextT> a0_3 = {repack(R1[0], SEAM_ARG0)};
  std::vector<CiphertextT> a1_3 = {repack(R1[0], SEAM_ARG1)};
  auto R2_hom = mm_clone_0_0(cc, a0_3, a1_3, c0, c1);
  auto R2h_dec = mm_clone_0_0__decrypt__result0(cc, R2_hom, keys.secretKey);
  bool s2c = (R2h_dec == R2_ref);
  int seam_rots = 0;
  for (int r : SEAM_ROTS) if (r != 0) ++seam_rots;
  std::cout << "\n[Stage 2c] (A*B)*C via HOMOMORPHIC repack (mode-B glue, NO decrypt): "
            << (s2c ? "PASS" : "FAIL") << "\n";
  std::cout << "  seam rotations = " << seam_rots
            << " (kernel itself uses 1)\n";
  dump("ref  (A*B)*C", R2_ref);
  dump("dec  hom-repack", R2h_dec);

  // ===== Stage 3: MNIST-shaped MLP  matmul -> square -> matmul =====
  // Polynomial (square) activation keeps it in leveled BFV (CryptoNets-style).
  // square is elementwise => layout-preserving => costs ZERO seam rotations;
  // the only seam is the mm->mm repack (same 55 rotations as Stage 2c).
  std::vector<int32_t> R1sq_ref(K * K);
  for (int i = 0; i < K * K; ++i)
    R1sq_ref[i] = mm_bench::balanced_mod((int64_t)R1_ref[i] * R1_ref[i], 65537);
  auto MLP_ref = mm_bench::reference_matmul(R1sq_ref, Cmat, K);

  CiphertextT R1sq = cc->EvalMult(R1[0], R1[0]);  // square activation (depth +1)
  std::vector<CiphertextT> m0 = {repack(R1sq, SEAM_ARG0)};
  std::vector<CiphertextT> m1 = {repack(R1sq, SEAM_ARG1)};
  auto MLP = mm_clone_0_0(cc, m0, m1, c0, c1);
  auto MLP_dec = mm_clone_0_0__decrypt__result0(cc, MLP, keys.secretKey);
  bool s3 = (MLP_dec == MLP_ref);
  // Period-factored (fast) repack: same MLP, 22 rotations instead of 55.
  std::vector<CiphertextT> mf0 = {repack_fast(R1sq, SEAM_ARG0_P)};
  std::vector<CiphertextT> mf1 = {repack_fast(R1sq, SEAM_ARG1_P)};
  auto MLP_fast = mm_clone_0_0(cc, mf0, mf1, c0, c1);
  auto MLPf_dec = mm_clone_0_0__decrypt__result0(cc, MLP_fast, keys.secretKey);
  bool s3f = (MLPf_dec == MLP_ref);

  std::cout << "\n[Stage 3] MLP  mm -> square -> mm  (fully homomorphic, NO decrypt): "
            << (s3 ? "PASS" : "FAIL") << "\n";
  std::cout << "  [period-factored fast repack, 22 rotations]: "
            << (s3f ? "PASS" : "FAIL") << "\n";
  std::cout << "  seam rotations = " << seam_rots
            << " (square activation adds 0; it is layout-preserving)\n";
  dump("ref  MLP", MLP_ref);
  dump("dec  MLP", MLP_dec);

  // ===== Timing: seam (mode-B glue) vs kernel compute =====
  // Report the 55-rotation seam as a latency fraction of the end-to-end MLP.
  // Baseline = pure kernel compute (mm + square + mm), no seam. The seam is
  // the marginal cost mode-B composition adds over that baseline.
  auto med_ms = [](std::vector<double>& v) {
    std::sort(v.begin(), v.end());
    return v[v.size() / 2];
  };
  const int ITERS = 15;

  std::vector<double> t_mm, t_sq, t_seam, t_seamf, t_e2e;
  for (int it = 0; it < ITERS; ++it) {
    using clk = std::chrono::steady_clock;
    // one matmul kernel call
    auto p = clk::now();
    volatile auto mmres = mm_clone_0_0(cc, a0, a1, b0, b1);
    t_mm.push_back(std::chrono::duration<double, std::milli>(clk::now() - p).count());
    (void)mmres;
    // square activation
    p = clk::now();
    volatile auto sq = cc->EvalMult(R1[0], R1[0]);
    t_sq.push_back(std::chrono::duration<double, std::milli>(clk::now() - p).count());
    // seam: full mode-B repack producing both A-inputs for kernel 2 (55 rot)
    p = clk::now();
    auto rp0 = repack(R1sq, SEAM_ARG0);
    auto rp1 = repack(R1sq, SEAM_ARG1);
    t_seam.push_back(std::chrono::duration<double, std::milli>(clk::now() - p).count());
    (void)rp0; (void)rp1;
    // period-factored seam (22 rot)
    p = clk::now();
    auto rf0 = repack_fast(R1sq, SEAM_ARG0_P);
    auto rf1 = repack_fast(R1sq, SEAM_ARG1_P);
    t_seamf.push_back(std::chrono::duration<double, std::milli>(clk::now() - p).count());
    (void)rf0; (void)rf1;
    // end-to-end MLP: mm -> square -> seam -> mm
    p = clk::now();
    auto e_r1 = mm_clone_0_0(cc, a0, a1, b0, b1);
    auto e_sq = cc->EvalMult(e_r1[0], e_r1[0]);
    std::vector<CiphertextT> e_m0 = {repack(e_sq, SEAM_ARG0)};
    std::vector<CiphertextT> e_m1 = {repack(e_sq, SEAM_ARG1)};
    volatile auto e_out = mm_clone_0_0(cc, e_m0, e_m1, c0, c1);
    t_e2e.push_back(std::chrono::duration<double, std::milli>(clk::now() - p).count());
    (void)e_out;
  }
  double mm = med_ms(t_mm), sq = med_ms(t_sq), seam = med_ms(t_seam),
         seamf = med_ms(t_seamf), e2e = med_ms(t_e2e);
  double baseline = 2 * mm + sq;      // kernel compute only, no seam
  double e2e_fast = baseline + seamf; // MLP with the period-factored seam

  std::cout << "\n[Timing]  (median of " << ITERS << " runs, ring "
            << cc->GetCryptoParameters()->GetElementParams()->GetRingDimension()
            << ")\n";
  std::cout << "  one mm4x4 kernel call ............ " << mm    << " ms\n";
  std::cout << "  square activation ............... " << sq    << " ms\n";
  std::cout << "  seam repack, naive (55 rot) ..... " << seam  << " ms\n";
  std::cout << "  seam repack, factored (22 rot) .. " << seamf << " ms\n";
  std::cout << "  ---- MLP mm->square->mm ----\n";
  std::cout << "  kernel-only baseline (2mm+sq) ... " << baseline << " ms\n";
  std::cout << "  end-to-end, naive seam .......... " << e2e   << " ms  ("
            << (100.0 * seam / e2e) << "% seam)\n";
  std::cout << "  end-to-end, factored seam ....... " << e2e_fast << " ms  ("
            << (100.0 * seamf / e2e_fast) << "% seam)\n";
  std::cout << "  factored seam speedup ........... " << (seam / seamf) << "x\n";

  std::cout << "\nSUMMARY: stage1=" << (s1 ? "PASS" : "FAIL")
            << " stage2a_oracle=" << (s2a ? "PASS" : "FAIL")
            << " stage2b_direct=" << (s2b ? "PASS" : "FAIL")
            << " stage2c_homomorphic=" << (s2c ? "PASS" : "FAIL")
            << " stage3_MLP=" << (s3 ? "PASS" : "FAIL")
            << " stage3_MLP_fastseam=" << (s3f ? "PASS" : "FAIL") << "\n";
  return 0;
}
