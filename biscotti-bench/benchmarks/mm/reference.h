// Matmul-specific reference implementation and input generator.
// Consumed by benchmarks/mm/bench_hooks.h — everything workload-shaped
// stays here so bench_hooks stays thin.

#pragma once

#include <cstdint>
#include <random>
#include <vector>

#include "types.h"

namespace mm_bench {

// BFV plaintext modulus used by every emitted mm kernel
// (params.SetPlaintextModulus(65537) in kernel.cpp). The FHE result is
// only ever defined modulo this t, and OpenFHE decrypt returns values in
// *balanced* form — centered in (-t/2, t/2]. The reference must match
// that representation, else any true output above t/2 spuriously fails
// the correctness check even though it is congruent mod t (this is why
// mm8x8/mm16x16 "failed" while mm4x4 passed: only the larger matrices
// produce outputs that cross t/2).
static constexpr int64_t kPlaintextModulus = 65537;

// Reduce x into the balanced residue system mod t: (-t/2, t/2].
inline int32_t balanced_mod(int64_t x, int64_t t) {
  int64_t r = ((x % t) + t) % t;  // [0, t)
  if (r > t / 2) r -= t;          // (-t/2, t/2]
  return int32_t(r);
}

// C = A * B on K*K int32 row-major matrices, reduced to balanced form
// mod the plaintext modulus so it matches the BFV-decrypted output.
inline std::vector<int32_t> reference_matmul(const std::vector<int32_t>& A,
                                             const std::vector<int32_t>& B,
                                             int K) {
  std::vector<int32_t> C(K * K, 0);
  for (int i = 0; i < K; ++i) {
    for (int j = 0; j < K; ++j) {
      int64_t acc = 0;
      for (int k = 0; k < K; ++k)
        acc += int64_t(A[i * K + k]) * int64_t(B[k * K + j]);
      C[i * K + j] = balanced_mod(acc, kPlaintextModulus);
    }
  }
  return C;
}

// Small values (0..8) so partial products fit in int32 without
// approaching plaintextModulus.
inline std::vector<int32_t> gen_random_matrix(int K, uint32_t seed) {
  std::mt19937 rng(seed);
  std::uniform_int_distribution<int32_t> dist(0, 8);
  std::vector<int32_t> M(K * K);
  for (auto& v : M) v = dist(rng);
  return M;
}

}  // namespace mm_bench
