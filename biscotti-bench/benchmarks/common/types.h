// Shared OpenFHE type aliases used by every benchmark suite. Kept
// separate from workload-specific reference implementations so that
// per-suite headers can pull in just what they need.

#pragma once

// Match the include style used by HEIR-emitted kernels when built
// under Bazel (via --openfhe-include-type=source-relative). Under a
// cmake-installed OpenFHE these would be "openfhe/pke/openfhe.h" etc.
#include "src/pke/include/cryptocontext.h"      // from @openfhe
#include "src/pke/include/gen-cryptocontext.h"  // from @openfhe
#include "src/pke/include/scheme/bfvrns/gen-cryptocontext-bfvrns.h"  // from @openfhe

namespace mm_bench {

using CiphertextT = lbcrypto::Ciphertext<lbcrypto::DCRTPoly>;
using PlaintextT = lbcrypto::Plaintext;
using CryptoContextT = lbcrypto::CryptoContext<lbcrypto::DCRTPoly>;
using PublicKeyT = lbcrypto::PublicKey<lbcrypto::DCRTPoly>;
using PrivateKeyT = lbcrypto::PrivateKey<lbcrypto::DCRTPoly>;

}  // namespace mm_bench

namespace bench_common {

// Every emitted kernel sets params.SetPlaintextModulus(65537). The FHE
// result is only ever defined modulo this t, and OpenFHE decrypt returns
// values in *balanced* form — centered in (-t/2, t/2]. Each suite's
// reference must reduce its outputs the same way, else any true output
// above t/2 spuriously fails the harness check even though it is correct
// mod t (this is exactly why larger matmuls / determinants "failed").
inline constexpr int64_t kPlaintextModulus = 65537;

// Reduce x into the balanced residue system mod t: (-t/2, t/2].
inline int32_t balanced_mod(int64_t x, int64_t t = kPlaintextModulus) {
  int64_t r = ((x % t) + t) % t;  // [0, t)
  if (r > t / 2) r -= t;          // (-t/2, t/2]
  return static_cast<int32_t>(r);
}

}  // namespace bench_common
