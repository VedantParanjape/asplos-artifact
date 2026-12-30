
#include <cassert>
#include "src/pke/include/openfhe.h"  // from @openfhe

using namespace lbcrypto;
using CiphertextT = Ciphertext<DCRTPoly>;
using ConstCiphertextT = ConstCiphertext<DCRTPoly>;
using CCParamsT = CCParams<CryptoContextBFVRNS>;
using CryptoContextT = CryptoContext<DCRTPoly>;
using EvalKeyT = EvalKey<DCRTPoly>;
using PlaintextT = Plaintext;
using PrivateKeyT = PrivateKey<DCRTPoly>;
using PublicKeyT = PublicKey<DCRTPoly>;

std::vector<CiphertextT> det_clone_0_0(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<CiphertextT> v1, std::vector<CiphertextT> v2, std::vector<CiphertextT> v3, std::vector<CiphertextT> v4) {
  std::vector<size_t> v5 = {255, 254, 253, 1};
  std::vector<size_t> v6 = {246, 251, 15, 20};
  std::vector<size_t> v7 = {206, 231};
  [[maybe_unused]] size_t v8 = 3;
  [[maybe_unused]] size_t v9 = 2;
  [[maybe_unused]] size_t v10 = 0;
  [[maybe_unused]] size_t v11 = 100;
  [[maybe_unused]] size_t v12 = 206;
  [[maybe_unused]] size_t v13 = 125;
  [[maybe_unused]] size_t v14 = 1;
  [[maybe_unused]] size_t v15 = 266;
  const auto& ct = v4[0];
  const auto& ct1 = v0[0];
  auto ct2 = cc->EvalMultNoRelin(ct, ct1);
  cc->RelinearizeInPlace(ct2);
  auto ct4 = cc->EvalRotate(ct2, 125);
  cc->EvalSubInPlace(ct4, ct2);
  const auto& ct6 = v2[0];
  auto ct7 = cc->EvalMultNoRelin(ct6, ct4);
  cc->RelinearizeInPlace(ct7);
  const auto& digit_decomp = cc->EvalFastRotationPrecompute(ct7);
  std::vector<CiphertextT> v16(2);
  #pragma omp parallel for
  for (auto v18 = 0; v18 < 2; ++v18) {
    size_t v20 = v7[v18];
    const auto& ct9 = cc->EvalFastRotation(ct7, v20, 2 * cc->GetRingDimension(), digit_decomp);
    const std::vector<CiphertextT> v21 = {ct9};
    v16[v18] = v21[0];
  }
  auto ct10 = v16[0];
  const auto& ct11 = v16[1];
  cc->EvalSubInPlace(ct10, ct11);
  cc->EvalAddInPlace(ct10, ct7);
  auto ct14 = cc->EvalRotate(ct10, 206);
  cc->EvalSubInPlace(ct14, ct11);
  cc->EvalAddInPlace(ct14, ct7);
  const auto& ct17 = cc->EvalRotate(ct14, 100);
  const auto& ct18 = v3[0];
  auto ct19 = cc->EvalMultNoRelin(ct18, ct17);
  cc->RelinearizeInPlace(ct19);
  const auto& digit_decomp1 = cc->EvalFastRotationPrecompute(ct19);
  std::vector<CiphertextT> v22(4);
  auto v23 = v22;
  #pragma omp parallel for
  for (auto v24 = 0; v24 < 4; ++v24) {
    size_t v26 = v6[v24];
    const auto& ct21 = cc->EvalFastRotation(ct19, v26, 2 * cc->GetRingDimension(), digit_decomp1);
    const std::vector<CiphertextT> v27 = {ct21};
    v23[v24] = v27[0];
  }
  auto ct22 = v23[0];
  const auto& ct23 = v23[1];
  const auto& ct24 = v23[2];
  const auto& ct25 = v23[3];
  const auto& ct26 = v1[0];
  std::vector<CiphertextT> v28(1);
  cc->EvalSubInPlace(ct22, ct23);
  cc->EvalAddInPlace(ct22, ct19);
  auto ct29 = cc->EvalRotate(ct22, 266);
  cc->EvalSubInPlace(ct29, ct24);
  cc->EvalAddInPlace(ct29, ct25);
  auto ct32 = cc->EvalMultNoRelin(ct26, ct29);
  cc->RelinearizeInPlace(ct32);
  const auto& digit_decomp2 = cc->EvalFastRotationPrecompute(ct32);
  auto v29 = v22;
  #pragma omp parallel for
  for (auto v30 = 0; v30 < 4; ++v30) {
    size_t v32 = v5[v30];
    const auto& ct34 = cc->EvalFastRotation(ct32, v32, 2 * cc->GetRingDimension(), digit_decomp2);
    const std::vector<CiphertextT> v33 = {ct34};
    v29[v30] = v33[0];
  }
  const auto& ct35 = v29[0];
  const auto& ct36 = v29[1];
  auto ct37 = v29[2];
  const auto& ct38 = v29[3];
  cc->EvalSubInPlace(ct37, ct36);
  cc->EvalAddInPlace(ct37, ct35);
  cc->EvalSubInPlace(ct37, ct32);
  cc->EvalAddInPlace(ct37, ct38);
  std::vector<CiphertextT> v34(v28);
  v34[0] = ct37;
  return v34;
}
std::vector<CiphertextT> det_clone_0_0__encrypt__arg0(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 24;
  [[maybe_unused]] size_t v3 = 21;
  [[maybe_unused]] size_t v4 = 20;
  [[maybe_unused]] size_t v5 = 22;
  [[maybe_unused]] size_t v6 = 23;
  int32_t v7 = v0[23];
  int32_t v8 = v0[22];
  int32_t v9 = v0[21];
  int32_t v10 = v0[24];
  int32_t v11 = v0[20];
  const std::vector<int32_t> v12 = {v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v1, v1, v1, v1, v1, v1, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v1, v1, v1, v1, v1, v1, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v1, v1, v1, v1, v1, v1, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v8, v8, v9, v9, v9, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v9, v11, v11, v11, v11, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v10, v10, v10, v10, v7, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v7, v7, v7, v8, v8, v7, v7, v7, v8, v8, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v8, v8, v9, v9, v9, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v13(1 * 1024);
  for (int64_t v13_i0 = 0; v13_i0 < 1; ++v13_i0) {
    for (int64_t v13_i1 = 0; v13_i1 < 1024; ++v13_i1) {
      v13[v13_i1 + 1024 * (v13_i0)] = v12[0 + v13_i1 * 1 + 1024 * (0 + v13_i0 * 1)];
    }
  }
  std::vector<int64_t> v14(std::begin(v13), std::end(v13));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v14;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v14[i % v14.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v15 = {ct};
  return v15;
}
std::vector<CiphertextT> det_clone_0_0__encrypt__arg1(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 4;
  [[maybe_unused]] size_t v3 = 3;
  [[maybe_unused]] size_t v4 = 1;
  [[maybe_unused]] size_t v5 = 0;
  [[maybe_unused]] size_t v6 = 2;
  int32_t v7 = v0[2];
  int32_t v8 = v0[1];
  int32_t v9 = v0[0];
  int32_t v10 = v0[3];
  int32_t v11 = v0[4];
  const std::vector<int32_t> v12 = {v9, v8, v7, v10, v11, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v9, v8, v7, v10, v11, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v9, v8, v7, v10, v11, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v9, v8, v7, v10, v11, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v13(1 * 1024);
  for (int64_t v13_i0 = 0; v13_i0 < 1; ++v13_i0) {
    for (int64_t v13_i1 = 0; v13_i1 < 1024; ++v13_i1) {
      v13[v13_i1 + 1024 * (v13_i0)] = v12[0 + v13_i1 * 1 + 1024 * (0 + v13_i0 * 1)];
    }
  }
  std::vector<int64_t> v14(std::begin(v13), std::end(v13));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v14;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v14[i % v14.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v15 = {ct};
  return v15;
}
std::vector<CiphertextT> det_clone_0_0__encrypt__arg2(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 14;
  [[maybe_unused]] size_t v3 = 12;
  [[maybe_unused]] size_t v4 = 13;
  [[maybe_unused]] size_t v5 = 10;
  [[maybe_unused]] size_t v6 = 11;
  int32_t v7 = v0[11];
  int32_t v8 = v0[13];
  int32_t v9 = v0[12];
  int32_t v10 = v0[14];
  int32_t v11 = v0[10];
  const std::vector<int32_t> v12 = {v9, v9, v7, v7, v7, v7, v11, v11, v11, v11, v7, v11, v11, v11, v11, v7, v11, v11, v11, v11, v7, v11, v11, v11, v11, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v7, v7, v7, v9, v9, v7, v7, v7, v9, v9, v7, v7, v7, v10, v10, v10, v10, v8, v10, v10, v10, v10, v8, v10, v10, v10, v10, v8, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v9, v9, v7, v7, v7, v7, v11, v11, v11, v11, v7, v11, v11, v11, v11, v7, v11, v11, v11, v11, v7, v11, v11, v11, v11, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v7, v7, v7, v9, v9, v7, v7, v7, v9, v9, v7, v7, v7, v10, v10, v10, v10, v8, v10, v10, v10, v10, v8, v10, v10, v10, v10, v8, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v9, v9, v7, v7, v7, v7, v11, v11, v11, v11, v7, v11, v11, v11, v11, v7, v11, v11, v11, v11, v7, v11, v11, v11, v11, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v7, v7, v7, v9, v9, v7, v7, v7, v9, v9, v7, v7, v7, v10, v10, v10, v10, v8, v10, v10, v10, v10, v8, v10, v10, v10, v10, v8, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v9, v9, v7, v7, v7, v7, v11, v11, v11, v11, v7, v11, v11, v11, v11, v7, v11, v11, v11, v11, v7, v11, v11, v11, v11, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v7, v7, v7, v9, v9, v7, v7, v7, v9, v9, v7, v7, v7, v10, v10, v10, v10, v8, v10, v10, v10, v10, v8, v10, v10, v10, v10, v8, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v13(1 * 1024);
  for (int64_t v13_i0 = 0; v13_i0 < 1; ++v13_i0) {
    for (int64_t v13_i1 = 0; v13_i1 < 1024; ++v13_i1) {
      v13[v13_i1 + 1024 * (v13_i0)] = v12[0 + v13_i1 * 1 + 1024 * (0 + v13_i0 * 1)];
    }
  }
  std::vector<int64_t> v14(std::begin(v13), std::end(v13));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v14;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v14[i % v14.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v15 = {ct};
  return v15;
}
std::vector<CiphertextT> det_clone_0_0__encrypt__arg3(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 6;
  [[maybe_unused]] size_t v3 = 9;
  [[maybe_unused]] size_t v4 = 8;
  [[maybe_unused]] size_t v5 = 7;
  [[maybe_unused]] size_t v6 = 5;
  int32_t v7 = v0[5];
  int32_t v8 = v0[7];
  int32_t v9 = v0[8];
  int32_t v10 = v0[9];
  int32_t v11 = v0[6];
  const std::vector<int32_t> v12 = {v11, v7, v7, v7, v7, v8, v8, v11, v11, v11, v9, v9, v9, v8, v8, v10, v10, v10, v10, v9, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v11, v7, v7, v7, v7, v8, v8, v11, v11, v11, v9, v9, v9, v8, v8, v10, v10, v10, v10, v9, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v11, v7, v7, v7, v7, v8, v8, v11, v11, v11, v9, v9, v9, v8, v8, v10, v10, v10, v10, v9, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v11, v7, v7, v7, v7, v8, v8, v11, v11, v11, v9, v9, v9, v8, v8, v10, v10, v10, v10, v9, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v13(1 * 1024);
  for (int64_t v13_i0 = 0; v13_i0 < 1; ++v13_i0) {
    for (int64_t v13_i1 = 0; v13_i1 < 1024; ++v13_i1) {
      v13[v13_i1 + 1024 * (v13_i0)] = v12[0 + v13_i1 * 1 + 1024 * (0 + v13_i0 * 1)];
    }
  }
  std::vector<int64_t> v14(std::begin(v13), std::end(v13));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v14;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v14[i % v14.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v15 = {ct};
  return v15;
}
std::vector<CiphertextT> det_clone_0_0__encrypt__arg4(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 16;
  [[maybe_unused]] size_t v3 = 17;
  [[maybe_unused]] size_t v4 = 15;
  [[maybe_unused]] size_t v5 = 18;
  [[maybe_unused]] size_t v6 = 19;
  int32_t v7 = v0[19];
  int32_t v8 = v0[18];
  int32_t v9 = v0[17];
  int32_t v10 = v0[16];
  int32_t v11 = v0[15];
  const std::vector<int32_t> v12 = {v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v1, v1, v1, v1, v1, v1, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v1, v1, v1, v1, v1, v1, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v1, v1, v1, v1, v1, v1, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v7, v7, v7, v7, v8, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v8, v8, v8, v9, v9, v8, v8, v8, v9, v9, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v9, v9, v10, v10, v10, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v10, v11, v11, v11, v11, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v13(1 * 1024);
  for (int64_t v13_i0 = 0; v13_i0 < 1; ++v13_i0) {
    for (int64_t v13_i1 = 0; v13_i1 < 1024; ++v13_i1) {
      v13[v13_i1 + 1024 * (v13_i0)] = v12[0 + v13_i1 * 1 + 1024 * (0 + v13_i0 * 1)];
    }
  }
  std::vector<int64_t> v14(std::begin(v13), std::end(v13));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v14;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v14[i % v14.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v15 = {ct};
  return v15;
}
std::vector<int32_t> det_clone_0_0__decrypt__result0(CryptoContextT cc, std::vector<CiphertextT> v0, PrivateKeyT sk) {
  [[maybe_unused]] size_t v1 = 3;
  [[maybe_unused]] size_t v2 = 0;
  const auto& ct = v0[0];
  PlaintextT pt;
  cc->Decrypt(sk, ct, &pt);
  pt->SetLength(1024);
  const auto& v3_cast = pt->GetPackedValue();
  std::vector<int32_t> v3(std::begin(v3_cast), std::end(v3_cast));
  int32_t v4 = v3[3 + 1024 * (0)];
  const std::vector<int32_t> v5 = {v4};
  return v5;
}
CryptoContextT det_clone_0_0__generate_crypto_context() {
  CCParamsT params;
  params.SetMultiplicativeDepth(4);
  params.SetPlaintextModulus(65537);
  params.SetKeySwitchTechnique(HYBRID);
  CryptoContextT cc = GenCryptoContext(params);
  cc->Enable(PKE);
  cc->Enable(KEYSWITCH);
  cc->Enable(LEVELEDSHE);
  return cc;
}
CryptoContextT det_clone_0_0__configure_crypto_context(CryptoContextT cc, PrivateKeyT sk) {
  cc->EvalMultKeyGen(sk);
  cc->EvalRotateKeyGen(sk, {206, 251, 246, 125, 253, 255, 231, 20, 1, 15, 266, 100, 254});
  return cc;
}
