// Verify + time the MONOLITHIC MLP baseline (mm->square->mm compiled as one
// Biscotti/Coyote schedule). Confirms it decrypts to the plaintext reference,
// and reports median end-to-end latency.
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <vector>

#include "kernel.h"
#include "reference.h"

using namespace lbcrypto;

int main() {
  constexpr int K = 4;
  std::vector<int32_t> A(16), B(16), C(16);
  for (int i = 0; i < 16; ++i) { A[i] = i + 1; B[i] = 100 + i; C[i] = (i % 3) + 1; }

  auto R1 = mm_bench::reference_matmul(A, B, K);
  std::vector<int32_t> R1sq(16);
  for (int i = 0; i < 16; ++i)
    R1sq[i] = mm_bench::balanced_mod((int64_t)R1[i] * R1[i], 65537);
  auto MLP_ref = mm_bench::reference_matmul(R1sq, C, K);

  auto cc = mlp_clone_0_0__generate_crypto_context();
  auto keys = cc->KeyGen();
  cc = mlp_clone_0_0__configure_crypto_context(cc, keys.secretKey);
  std::cout << "Ring dim = "
            << cc->GetCryptoParameters()->GetElementParams()->GetRingDimension()
            << "\n";

  auto a = mlp_clone_0_0__encrypt__arg0(cc, A, keys.publicKey);
  auto b = mlp_clone_0_0__encrypt__arg1(cc, B, keys.publicKey);
  auto c = mlp_clone_0_0__encrypt__arg2(cc, C, keys.publicKey);

  auto R = mlp_clone_0_0(cc, a, b, c);
  auto dec = mlp_clone_0_0__decrypt__result0(cc, R, keys.secretKey);
  bool ok = (dec == MLP_ref);
  std::cout << "[Monolithic MLP] decrypt-correct: " << (ok ? "PASS" : "FAIL") << "\n";
  std::cout << "  ref = [";
  for (int i = 0; i < 16; ++i) std::cout << MLP_ref[i] << (i < 15 ? ", " : "]\n");
  std::cout << "  dec = [";
  for (int i = 0; i < 16; ++i) std::cout << dec[i] << (i < 15 ? ", " : "]\n");

  std::vector<double> t;
  for (int it = 0; it < 11; ++it) {
    auto p = std::chrono::steady_clock::now();
    volatile auto rr = mlp_clone_0_0(cc, a, b, c);
    t.push_back(std::chrono::duration<double, std::milli>(
        std::chrono::steady_clock::now() - p).count());
    (void)rr;
  }
  std::sort(t.begin(), t.end());
  std::cout << "  end-to-end latency (median of 11) = " << t[t.size()/2] << " ms\n";
  return 0;
}
