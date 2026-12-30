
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

std::vector<Plaintext> dot_clone_0_0__preprocessing(CryptoContextT cc) {
  [[maybe_unused]] size_t v0 = 0;
  [[maybe_unused]] size_t v1 = 1;
  [[maybe_unused]] size_t v2 = 2;
  [[maybe_unused]] size_t v3 = 3;
  [[maybe_unused]] size_t v4 = 4;
  [[maybe_unused]] size_t v5 = 5;
  std::vector<int64_t> v6 = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  std::vector<int64_t> v7 = {1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  std::vector<int64_t> v8 = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  std::vector<int64_t> v9 = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  std::vector<int64_t> v10 = {0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  std::vector<int64_t> v11 = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  std::vector<Plaintext> v12(6);
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v6;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v6[i % v6.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  v12[0] = pt;
  auto pt1_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt1_filled = v7;
  pt1_filled.clear();
  pt1_filled.reserve(pt1_filled_n);
  for (unsigned i = 0; i < pt1_filled_n; ++i) {
    pt1_filled.push_back(v7[i % v7.size()]);
  }
  auto pt1 = cc->MakePackedPlaintext(pt1_filled);
  v12[1] = pt1;
  auto pt2_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt2_filled = v8;
  pt2_filled.clear();
  pt2_filled.reserve(pt2_filled_n);
  for (unsigned i = 0; i < pt2_filled_n; ++i) {
    pt2_filled.push_back(v8[i % v8.size()]);
  }
  auto pt2 = cc->MakePackedPlaintext(pt2_filled);
  v12[2] = pt2;
  auto pt3_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt3_filled = v9;
  pt3_filled.clear();
  pt3_filled.reserve(pt3_filled_n);
  for (unsigned i = 0; i < pt3_filled_n; ++i) {
    pt3_filled.push_back(v9[i % v9.size()]);
  }
  auto pt3 = cc->MakePackedPlaintext(pt3_filled);
  v12[3] = pt3;
  auto pt4_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt4_filled = v10;
  pt4_filled.clear();
  pt4_filled.reserve(pt4_filled_n);
  for (unsigned i = 0; i < pt4_filled_n; ++i) {
    pt4_filled.push_back(v10[i % v10.size()]);
  }
  auto pt4 = cc->MakePackedPlaintext(pt4_filled);
  v12[4] = pt4;
  auto pt5_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt5_filled = v11;
  pt5_filled.clear();
  pt5_filled.reserve(pt5_filled_n);
  for (unsigned i = 0; i < pt5_filled_n; ++i) {
    pt5_filled.push_back(v11[i % v11.size()]);
  }
  auto pt5 = cc->MakePackedPlaintext(pt5_filled);
  v12[5] = pt5;
  return v12;
}
std::vector<CiphertextT> dot_clone_0_0__preprocessed(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<CiphertextT> v1, const std::vector<Plaintext>& v2) {
  std::vector<size_t> v3 = {40, 16};
  std::vector<size_t> v4 = {60, 4};
  [[maybe_unused]] size_t v5 = 0;
  [[maybe_unused]] size_t v6 = 68;
  [[maybe_unused]] size_t v7 = 52;
  [[maybe_unused]] size_t v8 = 60;
  [[maybe_unused]] size_t v9 = 4;
  [[maybe_unused]] size_t v10 = 2;
  [[maybe_unused]] size_t v11 = 1;
  [[maybe_unused]] size_t v12 = 3;
  [[maybe_unused]] size_t v13 = 5;
  const auto& ct = v0[0];
  const auto& ct1 = v1[0];
  auto ct2 = cc->EvalMultNoRelin(ct, ct1);
  cc->RelinearizeInPlace(ct2);
  const auto& digit_decomp = cc->EvalFastRotationPrecompute(ct2);
  Plaintext pt = v2[0];
  Plaintext pt1 = v2[1];
  const auto& ct4 = cc->EvalMult(ct2, pt1);
  std::vector<CiphertextT> v14(2);
  auto v15 = v14;
  #pragma omp parallel for
  for (auto v16 = 0; v16 < 2; ++v16) {
    size_t v18 = v4[v16];
    const auto& ct5 = cc->EvalFastRotation(ct2, v18, 2 * cc->GetRingDimension(), digit_decomp);
    const std::vector<CiphertextT> v19 = {ct5};
    v15[v16] = v19[0];
  }
  const auto& ct6 = v15[0];
  auto ct7 = v15[1];
  Plaintext pt2 = v2[2];
  const auto& ct8 = cc->EvalMult(ct7, pt2);
  auto ct9 = cc->EvalMult(ct6, pt2);
  const auto& ct10 = cc->EvalMult(ct2, pt);
  cc->EvalAddInPlace(ct9, ct10);
  const auto& ct12 = cc->EvalMult(ct7, pt1);
  cc->EvalAddInPlace(ct9, ct12);
  Plaintext pt3 = v2[3];
  auto ct14 = cc->EvalMult(ct2, pt3);
  Plaintext pt4 = v2[4];
  const auto& ct15 = cc->EvalMult(ct7, pt4);
  cc->EvalAddInPlace(ct14, ct15);
  Plaintext pt5 = v2[5];
  auto ct17 = cc->EvalMult(ct6, pt5);
  const auto& ct18 = cc->EvalMult(ct7, pt5);
  std::vector<CiphertextT> v20(1);
  auto ct19 = cc->EvalMult(ct6, pt);
  cc->EvalAddInPlace(ct19, ct4);
  cc->EvalAddInPlace(ct19, ct8);
  cc->EvalAddInPlace(ct19, ct9);
  const auto& ct23 = cc->EvalRotate(ct19, 60);
  const auto& ct24 = cc->EvalMult(ct23, pt4);
  cc->EvalAddInPlace(ct17, ct24);
  const auto& ct26 = cc->EvalMult(ct19, pt2);
  cc->EvalAddInPlace(ct17, ct26);
  cc->EvalAddInPlace(ct14, ct17);
  const auto& digit_decomp1 = cc->EvalFastRotationPrecompute(ct14);
  cc->EvalAddInPlace(ct7, ct19);
  auto ct30 = cc->EvalMult(ct7, pt);
  cc->EvalAddInPlace(ct30, ct18);
  const auto& ct32 = cc->EvalFastRotation(ct14, 52, 2 * cc->GetRingDimension(), digit_decomp1);
  auto ct33 = cc->EvalMult(ct32, pt);
  const auto& ct34 = cc->EvalMult(ct14, pt5);
  cc->EvalAddInPlace(ct33, ct34);
  cc->EvalAddInPlace(ct30, ct33);
  const auto& digit_decomp2 = cc->EvalFastRotationPrecompute(ct30);
  auto v21 = v14;
  #pragma omp parallel for
  for (auto v22 = 0; v22 < 2; ++v22) {
    size_t v24 = v3[v22];
    const auto& ct37 = cc->EvalFastRotation(ct30, v24, 2 * cc->GetRingDimension(), digit_decomp2);
    const std::vector<CiphertextT> v25 = {ct37};
    v21[v22] = v25[0];
  }
  auto ct38 = v21[0];
  auto ct39 = v21[1];
  const auto& ct40 = cc->EvalFastRotation(ct14, 68, 2 * cc->GetRingDimension(), digit_decomp1);
  cc->EvalAddInPlace(ct39, ct40);
  cc->EvalAddInPlace(ct38, ct39);
  const auto& ct43 = cc->EvalRotate(ct38, 2);
  cc->EvalAddInPlace(ct38, ct43);
  const auto& ct45 = cc->EvalRotate(ct38, 1);
  cc->EvalAddInPlace(ct38, ct45);
  std::vector<CiphertextT> v26(v20);
  v26[0] = ct38;
  return v26;
}
std::vector<CiphertextT> dot_clone_0_0(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<CiphertextT> v1) {
  const auto& v2 = dot_clone_0_0__preprocessing(cc);
  const auto& v3 = dot_clone_0_0__preprocessed(cc, v0, v1, v2);
  return v3;
}
std::vector<CiphertextT> dot_clone_0_0__encrypt__arg0(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 37;
  [[maybe_unused]] size_t v3 = 39;
  [[maybe_unused]] size_t v4 = 27;
  [[maybe_unused]] size_t v5 = 41;
  [[maybe_unused]] size_t v6 = 25;
  [[maybe_unused]] size_t v7 = 29;
  [[maybe_unused]] size_t v8 = 43;
  [[maybe_unused]] size_t v9 = 31;
  [[maybe_unused]] size_t v10 = 45;
  [[maybe_unused]] size_t v11 = 33;
  [[maybe_unused]] size_t v12 = 47;
  [[maybe_unused]] size_t v13 = 35;
  [[maybe_unused]] size_t v14 = 46;
  [[maybe_unused]] size_t v15 = 44;
  [[maybe_unused]] size_t v16 = 42;
  [[maybe_unused]] size_t v17 = 40;
  [[maybe_unused]] size_t v18 = 38;
  [[maybe_unused]] size_t v19 = 13;
  [[maybe_unused]] size_t v20 = 36;
  [[maybe_unused]] size_t v21 = 1;
  [[maybe_unused]] size_t v22 = 34;
  [[maybe_unused]] size_t v23 = 32;
  [[maybe_unused]] size_t v24 = 30;
  [[maybe_unused]] size_t v25 = 15;
  [[maybe_unused]] size_t v26 = 28;
  [[maybe_unused]] size_t v27 = 3;
  [[maybe_unused]] size_t v28 = 26;
  [[maybe_unused]] size_t v29 = 17;
  [[maybe_unused]] size_t v30 = 24;
  [[maybe_unused]] size_t v31 = 5;
  [[maybe_unused]] size_t v32 = 18;
  [[maybe_unused]] size_t v33 = 19;
  [[maybe_unused]] size_t v34 = 16;
  [[maybe_unused]] size_t v35 = 7;
  [[maybe_unused]] size_t v36 = 14;
  [[maybe_unused]] size_t v37 = 20;
  [[maybe_unused]] size_t v38 = 12;
  [[maybe_unused]] size_t v39 = 21;
  [[maybe_unused]] size_t v40 = 8;
  [[maybe_unused]] size_t v41 = 9;
  [[maybe_unused]] size_t v42 = 6;
  [[maybe_unused]] size_t v43 = 23;
  [[maybe_unused]] size_t v44 = 4;
  [[maybe_unused]] size_t v45 = 11;
  [[maybe_unused]] size_t v46 = 2;
  [[maybe_unused]] size_t v47 = 22;
  [[maybe_unused]] size_t v48 = 0;
  [[maybe_unused]] size_t v49 = 10;
  int32_t v50 = v0[10];
  int32_t v51 = v0[22];
  int32_t v52 = v0[11];
  int32_t v53 = v0[23];
  int32_t v54 = v0[9];
  int32_t v55 = v0[21];
  int32_t v56 = v0[8];
  int32_t v57 = v0[20];
  int32_t v58 = v0[7];
  int32_t v59 = v0[19];
  int32_t v60 = v0[6];
  int32_t v61 = v0[18];
  int32_t v62 = v0[5];
  int32_t v63 = v0[17];
  int32_t v64 = v0[3];
  int32_t v65 = v0[15];
  int32_t v66 = v0[4];
  int32_t v67 = v0[16];
  int32_t v68 = v0[1];
  int32_t v69 = v0[13];
  int32_t v70 = v0[2];
  int32_t v71 = v0[14];
  int32_t v72 = v0[0];
  int32_t v73 = v0[12];
  int32_t v74 = v0[34];
  int32_t v75 = v0[46];
  int32_t v76 = v0[35];
  int32_t v77 = v0[47];
  int32_t v78 = v0[33];
  int32_t v79 = v0[45];
  int32_t v80 = v0[32];
  int32_t v81 = v0[44];
  int32_t v82 = v0[31];
  int32_t v83 = v0[43];
  int32_t v84 = v0[30];
  int32_t v85 = v0[42];
  int32_t v86 = v0[29];
  int32_t v87 = v0[41];
  int32_t v88 = v0[27];
  int32_t v89 = v0[39];
  int32_t v90 = v0[28];
  int32_t v91 = v0[40];
  int32_t v92 = v0[25];
  int32_t v93 = v0[37];
  int32_t v94 = v0[26];
  int32_t v95 = v0[38];
  int32_t v96 = v0[24];
  int32_t v97 = v0[36];
  const std::vector<int32_t> v98 = {v50, v74, v51, v75, v52, v76, v53, v77, v54, v78, v55, v79, v56, v80, v57, v81, v58, v82, v59, v83, v60, v84, v61, v85, v62, v86, v63, v87, v64, v88, v65, v89, v66, v90, v67, v91, v68, v92, v69, v93, v70, v94, v71, v95, v72, v96, v73, v97, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v50, v74, v51, v75, v52, v76, v53, v77, v54, v78, v55, v79, v56, v80, v57, v81, v58, v82, v59, v83, v60, v84, v61, v85, v62, v86, v63, v87, v64, v88, v65, v89, v66, v90, v67, v91, v68, v92, v69, v93, v70, v94, v71, v95, v72, v96, v73, v97, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v50, v74, v51, v75, v52, v76, v53, v77, v54, v78, v55, v79, v56, v80, v57, v81, v58, v82, v59, v83, v60, v84, v61, v85, v62, v86, v63, v87, v64, v88, v65, v89, v66, v90, v67, v91, v68, v92, v69, v93, v70, v94, v71, v95, v72, v96, v73, v97, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v50, v74, v51, v75, v52, v76, v53, v77, v54, v78, v55, v79, v56, v80, v57, v81, v58, v82, v59, v83, v60, v84, v61, v85, v62, v86, v63, v87, v64, v88, v65, v89, v66, v90, v67, v91, v68, v92, v69, v93, v70, v94, v71, v95, v72, v96, v73, v97, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v99(1 * 256);
  for (int64_t v99_i0 = 0; v99_i0 < 1; ++v99_i0) {
    for (int64_t v99_i1 = 0; v99_i1 < 256; ++v99_i1) {
      v99[v99_i1 + 256 * (v99_i0)] = v98[0 + v99_i1 * 1 + 256 * (0 + v99_i0 * 1)];
    }
  }
  std::vector<int64_t> v100(std::begin(v99), std::end(v99));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v100;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v100[i % v100.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v101 = {ct};
  return v101;
}
std::vector<CiphertextT> dot_clone_0_0__encrypt__arg1(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 37;
  [[maybe_unused]] size_t v3 = 39;
  [[maybe_unused]] size_t v4 = 27;
  [[maybe_unused]] size_t v5 = 41;
  [[maybe_unused]] size_t v6 = 25;
  [[maybe_unused]] size_t v7 = 29;
  [[maybe_unused]] size_t v8 = 43;
  [[maybe_unused]] size_t v9 = 31;
  [[maybe_unused]] size_t v10 = 45;
  [[maybe_unused]] size_t v11 = 33;
  [[maybe_unused]] size_t v12 = 47;
  [[maybe_unused]] size_t v13 = 35;
  [[maybe_unused]] size_t v14 = 46;
  [[maybe_unused]] size_t v15 = 44;
  [[maybe_unused]] size_t v16 = 42;
  [[maybe_unused]] size_t v17 = 40;
  [[maybe_unused]] size_t v18 = 38;
  [[maybe_unused]] size_t v19 = 13;
  [[maybe_unused]] size_t v20 = 36;
  [[maybe_unused]] size_t v21 = 1;
  [[maybe_unused]] size_t v22 = 34;
  [[maybe_unused]] size_t v23 = 32;
  [[maybe_unused]] size_t v24 = 30;
  [[maybe_unused]] size_t v25 = 15;
  [[maybe_unused]] size_t v26 = 28;
  [[maybe_unused]] size_t v27 = 3;
  [[maybe_unused]] size_t v28 = 26;
  [[maybe_unused]] size_t v29 = 17;
  [[maybe_unused]] size_t v30 = 24;
  [[maybe_unused]] size_t v31 = 5;
  [[maybe_unused]] size_t v32 = 18;
  [[maybe_unused]] size_t v33 = 19;
  [[maybe_unused]] size_t v34 = 16;
  [[maybe_unused]] size_t v35 = 7;
  [[maybe_unused]] size_t v36 = 14;
  [[maybe_unused]] size_t v37 = 20;
  [[maybe_unused]] size_t v38 = 12;
  [[maybe_unused]] size_t v39 = 21;
  [[maybe_unused]] size_t v40 = 8;
  [[maybe_unused]] size_t v41 = 9;
  [[maybe_unused]] size_t v42 = 6;
  [[maybe_unused]] size_t v43 = 23;
  [[maybe_unused]] size_t v44 = 4;
  [[maybe_unused]] size_t v45 = 11;
  [[maybe_unused]] size_t v46 = 2;
  [[maybe_unused]] size_t v47 = 22;
  [[maybe_unused]] size_t v48 = 0;
  [[maybe_unused]] size_t v49 = 10;
  int32_t v50 = v0[10];
  int32_t v51 = v0[22];
  int32_t v52 = v0[11];
  int32_t v53 = v0[23];
  int32_t v54 = v0[9];
  int32_t v55 = v0[21];
  int32_t v56 = v0[8];
  int32_t v57 = v0[20];
  int32_t v58 = v0[7];
  int32_t v59 = v0[19];
  int32_t v60 = v0[6];
  int32_t v61 = v0[18];
  int32_t v62 = v0[5];
  int32_t v63 = v0[17];
  int32_t v64 = v0[3];
  int32_t v65 = v0[15];
  int32_t v66 = v0[4];
  int32_t v67 = v0[16];
  int32_t v68 = v0[1];
  int32_t v69 = v0[13];
  int32_t v70 = v0[2];
  int32_t v71 = v0[14];
  int32_t v72 = v0[0];
  int32_t v73 = v0[12];
  int32_t v74 = v0[34];
  int32_t v75 = v0[46];
  int32_t v76 = v0[35];
  int32_t v77 = v0[47];
  int32_t v78 = v0[33];
  int32_t v79 = v0[45];
  int32_t v80 = v0[32];
  int32_t v81 = v0[44];
  int32_t v82 = v0[31];
  int32_t v83 = v0[43];
  int32_t v84 = v0[30];
  int32_t v85 = v0[42];
  int32_t v86 = v0[29];
  int32_t v87 = v0[41];
  int32_t v88 = v0[27];
  int32_t v89 = v0[39];
  int32_t v90 = v0[28];
  int32_t v91 = v0[40];
  int32_t v92 = v0[25];
  int32_t v93 = v0[37];
  int32_t v94 = v0[26];
  int32_t v95 = v0[38];
  int32_t v96 = v0[24];
  int32_t v97 = v0[36];
  const std::vector<int32_t> v98 = {v50, v74, v51, v75, v52, v76, v53, v77, v54, v78, v55, v79, v56, v80, v57, v81, v58, v82, v59, v83, v60, v84, v61, v85, v62, v86, v63, v87, v64, v88, v65, v89, v66, v90, v67, v91, v68, v92, v69, v93, v70, v94, v71, v95, v72, v96, v73, v97, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v50, v74, v51, v75, v52, v76, v53, v77, v54, v78, v55, v79, v56, v80, v57, v81, v58, v82, v59, v83, v60, v84, v61, v85, v62, v86, v63, v87, v64, v88, v65, v89, v66, v90, v67, v91, v68, v92, v69, v93, v70, v94, v71, v95, v72, v96, v73, v97, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v50, v74, v51, v75, v52, v76, v53, v77, v54, v78, v55, v79, v56, v80, v57, v81, v58, v82, v59, v83, v60, v84, v61, v85, v62, v86, v63, v87, v64, v88, v65, v89, v66, v90, v67, v91, v68, v92, v69, v93, v70, v94, v71, v95, v72, v96, v73, v97, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v50, v74, v51, v75, v52, v76, v53, v77, v54, v78, v55, v79, v56, v80, v57, v81, v58, v82, v59, v83, v60, v84, v61, v85, v62, v86, v63, v87, v64, v88, v65, v89, v66, v90, v67, v91, v68, v92, v69, v93, v70, v94, v71, v95, v72, v96, v73, v97, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v99(1 * 256);
  for (int64_t v99_i0 = 0; v99_i0 < 1; ++v99_i0) {
    for (int64_t v99_i1 = 0; v99_i1 < 256; ++v99_i1) {
      v99[v99_i1 + 256 * (v99_i0)] = v98[0 + v99_i1 * 1 + 256 * (0 + v99_i0 * 1)];
    }
  }
  std::vector<int64_t> v100(std::begin(v99), std::end(v99));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v100;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v100[i % v100.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v101 = {ct};
  return v101;
}
std::vector<int32_t> dot_clone_0_0__decrypt__result0(CryptoContextT cc, std::vector<CiphertextT> v0, PrivateKeyT sk) {
  [[maybe_unused]] size_t v1 = 0;
  const auto& ct = v0[0];
  PlaintextT pt;
  cc->Decrypt(sk, ct, &pt);
  pt->SetLength(256);
  const auto& v2_cast = pt->GetPackedValue();
  std::vector<int32_t> v2(std::begin(v2_cast), std::end(v2_cast));
  int32_t v3 = v2[0 + 256 * (0)];
  const std::vector<int32_t> v4 = {v3};
  return v4;
}
CryptoContextT dot_clone_0_0__generate_crypto_context() {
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
CryptoContextT dot_clone_0_0__configure_crypto_context(CryptoContextT cc, PrivateKeyT sk) {
  cc->EvalMultKeyGen(sk);
  cc->EvalRotateKeyGen(sk, {52, 40, 2, 16, 4, 68, 1, 60});
  return cc;
}
