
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

std::vector<Plaintext> conv_clone_0_0__preprocessing(CryptoContextT cc) {
  [[maybe_unused]] size_t v0 = 0;
  [[maybe_unused]] size_t v1 = 1;
  std::vector<int64_t> v2 = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  std::vector<int64_t> v3 = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  std::vector<Plaintext> v4(2);
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v2;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v2[i % v2.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  v4[0] = pt;
  auto pt1_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt1_filled = v3;
  pt1_filled.clear();
  pt1_filled.reserve(pt1_filled_n);
  for (unsigned i = 0; i < pt1_filled_n; ++i) {
    pt1_filled.push_back(v3[i % v3.size()]);
  }
  auto pt1 = cc->MakePackedPlaintext(pt1_filled);
  v4[1] = pt1;
  return v4;
}
std::vector<CiphertextT> conv_clone_0_0__preprocessed(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<CiphertextT> v1, const std::vector<Plaintext>& v2) {
  std::vector<size_t> v3 = {192, 224, 240, 464};
  [[maybe_unused]] size_t v4 = 3;
  [[maybe_unused]] size_t v5 = 2;
  [[maybe_unused]] size_t v6 = 0;
  [[maybe_unused]] size_t v7 = 192;
  [[maybe_unused]] size_t v8 = 1;
  const auto& ct = v0[0];
  const auto& ct1 = v1[0];
  auto ct2 = cc->EvalMultNoRelin(ct, ct1);
  cc->RelinearizeInPlace(ct2);
  const auto& ct4 = cc->EvalRotate(ct2, 192);
  Plaintext pt = v2[0];
  auto ct5 = cc->EvalMult(ct4, pt);
  Plaintext pt1 = v2[1];
  const auto& ct6 = cc->EvalMult(ct2, pt1);
  cc->EvalAddInPlace(ct5, ct6);
  auto ct8 = cc->EvalMult(ct4, pt1);
  const auto& ct9 = cc->EvalMult(ct2, pt);
  cc->EvalAddInPlace(ct8, ct9);
  cc->EvalAddInPlace(ct5, ct8);
  const auto& digit_decomp = cc->EvalFastRotationPrecompute(ct5);
  std::vector<CiphertextT> v9(4);
  #pragma omp parallel for
  for (auto v11 = 0; v11 < 4; ++v11) {
    size_t v13 = v3[v11];
    const auto& ct12 = cc->EvalFastRotation(ct5, v13, 2 * cc->GetRingDimension(), digit_decomp);
    const std::vector<CiphertextT> v14 = {ct12};
    v9[v11] = v14[0];
  }
  auto ct13 = v9[0];
  auto ct14 = v9[1];
  const auto& ct15 = v9[2];
  const auto& ct16 = v9[3];
  cc->EvalAddInPlace(ct14, ct16);
  std::vector<CiphertextT> v15(1);
  cc->EvalAddInPlace(ct13, ct15);
  cc->EvalAddInPlace(ct14, ct13);
  cc->EvalAddInPlace(ct14, ct2);
  std::vector<CiphertextT> v16(v15);
  v16[0] = ct14;
  return v16;
}
std::vector<CiphertextT> conv_clone_0_0(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<CiphertextT> v1) {
  const auto& v2 = conv_clone_0_0__preprocessing(cc);
  const auto& v3 = conv_clone_0_0__preprocessed(cc, v0, v1, v2);
  return v3;
}
std::vector<CiphertextT> conv_clone_0_0__encrypt__arg0(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 35;
  [[maybe_unused]] size_t v3 = 27;
  [[maybe_unused]] size_t v4 = 31;
  [[maybe_unused]] size_t v5 = 34;
  [[maybe_unused]] size_t v6 = 30;
  [[maybe_unused]] size_t v7 = 26;
  [[maybe_unused]] size_t v8 = 23;
  [[maybe_unused]] size_t v9 = 22;
  [[maybe_unused]] size_t v10 = 33;
  [[maybe_unused]] size_t v11 = 29;
  [[maybe_unused]] size_t v12 = 11;
  [[maybe_unused]] size_t v13 = 25;
  [[maybe_unused]] size_t v14 = 17;
  [[maybe_unused]] size_t v15 = 5;
  [[maybe_unused]] size_t v16 = 10;
  [[maybe_unused]] size_t v17 = 21;
  [[maybe_unused]] size_t v18 = 18;
  [[maybe_unused]] size_t v19 = 15;
  [[maybe_unused]] size_t v20 = 19;
  [[maybe_unused]] size_t v21 = 6;
  [[maybe_unused]] size_t v22 = 1;
  [[maybe_unused]] size_t v23 = 32;
  [[maybe_unused]] size_t v24 = 28;
  [[maybe_unused]] size_t v25 = 9;
  [[maybe_unused]] size_t v26 = 24;
  [[maybe_unused]] size_t v27 = 20;
  [[maybe_unused]] size_t v28 = 3;
  [[maybe_unused]] size_t v29 = 16;
  [[maybe_unused]] size_t v30 = 2;
  [[maybe_unused]] size_t v31 = 12;
  [[maybe_unused]] size_t v32 = 14;
  [[maybe_unused]] size_t v33 = 13;
  [[maybe_unused]] size_t v34 = 4;
  [[maybe_unused]] size_t v35 = 8;
  [[maybe_unused]] size_t v36 = 0;
  [[maybe_unused]] size_t v37 = 7;
  int32_t v38 = v0[7];
  int32_t v39 = v0[8];
  int32_t v40 = v0[13];
  int32_t v41 = v0[14];
  int32_t v42 = v0[2];
  int32_t v43 = v0[3];
  int32_t v44 = v0[9];
  int32_t v45 = v0[0];
  int32_t v46 = v0[1];
  int32_t v47 = v0[6];
  int32_t v48 = v0[19];
  int32_t v49 = v0[20];
  int32_t v50 = v0[15];
  int32_t v51 = v0[12];
  int32_t v52 = v0[18];
  int32_t v53 = v0[21];
  int32_t v54 = v0[10];
  int32_t v55 = v0[16];
  int32_t v56 = v0[4];
  int32_t v57 = v0[5];
  int32_t v58 = v0[11];
  int32_t v59 = v0[22];
  int32_t v60 = v0[17];
  int32_t v61 = v0[23];
  int32_t v62 = v0[25];
  int32_t v63 = v0[26];
  int32_t v64 = v0[31];
  int32_t v65 = v0[32];
  int32_t v66 = v0[27];
  int32_t v67 = v0[24];
  int32_t v68 = v0[30];
  int32_t v69 = v0[33];
  int32_t v70 = v0[28];
  int32_t v71 = v0[34];
  int32_t v72 = v0[29];
  int32_t v73 = v0[35];
  const std::vector<int32_t> v74 = {v38, v44, v48, v53, v39, v54, v49, v59, v40, v50, v62, v66, v41, v55, v63, v70, v42, v56, v41, v55, v43, v57, v50, v60, v39, v54, v49, v59, v44, v58, v53, v61, v45, v42, v51, v41, v46, v43, v40, v50, v47, v39, v52, v49, v38, v44, v48, v53, v40, v50, v62, v66, v41, v55, v63, v70, v48, v53, v64, v69, v49, v59, v65, v71, v39, v54, v49, v59, v44, v58, v53, v61, v41, v55, v63, v70, v50, v60, v66, v72, v47, v39, v52, v49, v38, v44, v48, v53, v51, v41, v67, v63, v40, v50, v62, v66, v46, v43, v40, v50, v42, v56, v41, v55, v38, v44, v48, v53, v39, v54, v49, v59, v51, v41, v67, v63, v40, v50, v62, v66, v52, v49, v68, v65, v48, v53, v64, v69, v41, v55, v63, v70, v50, v60, v66, v72, v49, v59, v65, v71, v53, v61, v69, v73, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v38, v44, v48, v53, v39, v54, v49, v59, v40, v50, v62, v66, v41, v55, v63, v70, v42, v56, v41, v55, v43, v57, v50, v60, v39, v54, v49, v59, v44, v58, v53, v61, v45, v42, v51, v41, v46, v43, v40, v50, v47, v39, v52, v49, v38, v44, v48, v53, v40, v50, v62, v66, v41, v55, v63, v70, v48, v53, v64, v69, v49, v59, v65, v71, v39, v54, v49, v59, v44, v58, v53, v61, v41, v55, v63, v70, v50, v60, v66, v72, v47, v39, v52, v49, v38, v44, v48, v53, v51, v41, v67, v63, v40, v50, v62, v66, v46, v43, v40, v50, v42, v56, v41, v55, v38, v44, v48, v53, v39, v54, v49, v59, v51, v41, v67, v63, v40, v50, v62, v66, v52, v49, v68, v65, v48, v53, v64, v69, v41, v55, v63, v70, v50, v60, v66, v72, v49, v59, v65, v71, v53, v61, v69, v73, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v38, v44, v48, v53, v39, v54, v49, v59, v40, v50, v62, v66, v41, v55, v63, v70, v42, v56, v41, v55, v43, v57, v50, v60, v39, v54, v49, v59, v44, v58, v53, v61, v45, v42, v51, v41, v46, v43, v40, v50, v47, v39, v52, v49, v38, v44, v48, v53, v40, v50, v62, v66, v41, v55, v63, v70, v48, v53, v64, v69, v49, v59, v65, v71, v39, v54, v49, v59, v44, v58, v53, v61, v41, v55, v63, v70, v50, v60, v66, v72, v47, v39, v52, v49, v38, v44, v48, v53, v51, v41, v67, v63, v40, v50, v62, v66, v46, v43, v40, v50, v42, v56, v41, v55, v38, v44, v48, v53, v39, v54, v49, v59, v51, v41, v67, v63, v40, v50, v62, v66, v52, v49, v68, v65, v48, v53, v64, v69, v41, v55, v63, v70, v50, v60, v66, v72, v49, v59, v65, v71, v53, v61, v69, v73, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v38, v44, v48, v53, v39, v54, v49, v59, v40, v50, v62, v66, v41, v55, v63, v70, v42, v56, v41, v55, v43, v57, v50, v60, v39, v54, v49, v59, v44, v58, v53, v61, v45, v42, v51, v41, v46, v43, v40, v50, v47, v39, v52, v49, v38, v44, v48, v53, v40, v50, v62, v66, v41, v55, v63, v70, v48, v53, v64, v69, v49, v59, v65, v71, v39, v54, v49, v59, v44, v58, v53, v61, v41, v55, v63, v70, v50, v60, v66, v72, v47, v39, v52, v49, v38, v44, v48, v53, v51, v41, v67, v63, v40, v50, v62, v66, v46, v43, v40, v50, v42, v56, v41, v55, v38, v44, v48, v53, v39, v54, v49, v59, v51, v41, v67, v63, v40, v50, v62, v66, v52, v49, v68, v65, v48, v53, v64, v69, v41, v55, v63, v70, v50, v60, v66, v72, v49, v59, v65, v71, v53, v61, v69, v73, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v75(1 * 1024);
  for (int64_t v75_i0 = 0; v75_i0 < 1; ++v75_i0) {
    for (int64_t v75_i1 = 0; v75_i1 < 1024; ++v75_i1) {
      v75[v75_i1 + 1024 * (v75_i0)] = v74[0 + v75_i1 * 1 + 1024 * (0 + v75_i0 * 1)];
    }
  }
  std::vector<int64_t> v76(std::begin(v75), std::end(v75));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v76;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v76[i % v76.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v77 = {ct};
  return v77;
}
std::vector<CiphertextT> conv_clone_0_0__encrypt__arg1(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 6;
  [[maybe_unused]] size_t v3 = 1;
  [[maybe_unused]] size_t v4 = 3;
  [[maybe_unused]] size_t v5 = 5;
  [[maybe_unused]] size_t v6 = 7;
  [[maybe_unused]] size_t v7 = 2;
  [[maybe_unused]] size_t v8 = 8;
  [[maybe_unused]] size_t v9 = 0;
  [[maybe_unused]] size_t v10 = 4;
  int32_t v11 = v0[4];
  int32_t v12 = v0[2];
  int32_t v13 = v0[0];
  int32_t v14 = v0[7];
  int32_t v15 = v0[5];
  int32_t v16 = v0[3];
  int32_t v17 = v0[1];
  int32_t v18 = v0[6];
  int32_t v19 = v0[8];
  const std::vector<int32_t> v20 = {v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v11, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v12, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v13, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v14, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v15, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v16, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v17, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v18, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v19, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v21(1 * 1024);
  for (int64_t v21_i0 = 0; v21_i0 < 1; ++v21_i0) {
    for (int64_t v21_i1 = 0; v21_i1 < 1024; ++v21_i1) {
      v21[v21_i1 + 1024 * (v21_i0)] = v20[0 + v21_i1 * 1 + 1024 * (0 + v21_i0 * 1)];
    }
  }
  std::vector<int64_t> v22(std::begin(v21), std::end(v21));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v22;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v22[i % v22.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v23 = {ct};
  return v23;
}
std::vector<int32_t> conv_clone_0_0__decrypt__result0(CryptoContextT cc, std::vector<CiphertextT> v0, PrivateKeyT sk) {
  [[maybe_unused]] size_t v1 = 143;
  [[maybe_unused]] size_t v2 = 139;
  [[maybe_unused]] size_t v3 = 142;
  [[maybe_unused]] size_t v4 = 138;
  [[maybe_unused]] size_t v5 = 135;
  [[maybe_unused]] size_t v6 = 131;
  [[maybe_unused]] size_t v7 = 134;
  [[maybe_unused]] size_t v8 = 130;
  [[maybe_unused]] size_t v9 = 141;
  [[maybe_unused]] size_t v10 = 137;
  [[maybe_unused]] size_t v11 = 140;
  [[maybe_unused]] size_t v12 = 136;
  [[maybe_unused]] size_t v13 = 133;
  [[maybe_unused]] size_t v14 = 129;
  [[maybe_unused]] size_t v15 = 132;
  [[maybe_unused]] size_t v16 = 128;
  [[maybe_unused]] size_t v17 = 0;
  const auto& ct = v0[0];
  PlaintextT pt;
  cc->Decrypt(sk, ct, &pt);
  pt->SetLength(1024);
  const auto& v18_cast = pt->GetPackedValue();
  std::vector<int32_t> v18(std::begin(v18_cast), std::end(v18_cast));
  int32_t v19 = v18[128 + 1024 * (0)];
  int32_t v20 = v18[132 + 1024 * (0)];
  int32_t v21 = v18[129 + 1024 * (0)];
  int32_t v22 = v18[133 + 1024 * (0)];
  int32_t v23 = v18[136 + 1024 * (0)];
  int32_t v24 = v18[140 + 1024 * (0)];
  int32_t v25 = v18[137 + 1024 * (0)];
  int32_t v26 = v18[141 + 1024 * (0)];
  int32_t v27 = v18[130 + 1024 * (0)];
  int32_t v28 = v18[134 + 1024 * (0)];
  int32_t v29 = v18[131 + 1024 * (0)];
  int32_t v30 = v18[135 + 1024 * (0)];
  int32_t v31 = v18[138 + 1024 * (0)];
  int32_t v32 = v18[142 + 1024 * (0)];
  int32_t v33 = v18[139 + 1024 * (0)];
  int32_t v34 = v18[143 + 1024 * (0)];
  const std::vector<int32_t> v35 = {v19, v20, v21, v22, v23, v24, v25, v26, v27, v28, v29, v30, v31, v32, v33, v34};
  return v35;
}
CryptoContextT conv_clone_0_0__generate_crypto_context() {
  CCParamsT params;
  params.SetMultiplicativeDepth(2);
  params.SetPlaintextModulus(65537);
  params.SetKeySwitchTechnique(HYBRID);
  CryptoContextT cc = GenCryptoContext(params);
  cc->Enable(PKE);
  cc->Enable(KEYSWITCH);
  cc->Enable(LEVELEDSHE);
  return cc;
}
CryptoContextT conv_clone_0_0__configure_crypto_context(CryptoContextT cc, PrivateKeyT sk) {
  cc->EvalMultKeyGen(sk);
  cc->EvalRotateKeyGen(sk, {192, 464, 224, 240});
  return cc;
}
