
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

std::vector<CiphertextT> det_clone_0_0(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<CiphertextT> v1, std::vector<CiphertextT> v2, std::vector<CiphertextT> v3) {
  std::vector<size_t> v4 = {62, 31};
  std::vector<size_t> v5 = {28, 52, 24};
  [[maybe_unused]] size_t v6 = 2;
  [[maybe_unused]] size_t v7 = 1;
  [[maybe_unused]] size_t v8 = 0;
  [[maybe_unused]] size_t v9 = 31;
  [[maybe_unused]] size_t v10 = 16;
  [[maybe_unused]] size_t v11 = 12;
  const auto& ct = v3[0];
  const auto& ct1 = v0[0];
  auto ct2 = cc->EvalMultNoRelin(ct, ct1);
  cc->RelinearizeInPlace(ct2);
  auto ct4 = cc->EvalRotate(ct2, 16);
  cc->EvalSubInPlace(ct4, ct2);
  const auto& ct6 = v2[0];
  auto ct7 = cc->EvalMultNoRelin(ct6, ct4);
  cc->RelinearizeInPlace(ct7);
  const auto& digit_decomp = cc->EvalFastRotationPrecompute(ct7);
  std::vector<CiphertextT> v12(3);
  #pragma omp parallel for
  for (auto v14 = 0; v14 < 3; ++v14) {
    size_t v16 = v5[v14];
    const auto& ct9 = cc->EvalFastRotation(ct7, v16, 2 * cc->GetRingDimension(), digit_decomp);
    const std::vector<CiphertextT> v17 = {ct9};
    v12[v14] = v17[0];
  }
  const auto& ct10 = v12[0];
  auto ct11 = v12[1];
  const auto& ct12 = v12[2];
  cc->EvalSubInPlace(ct11, ct12);
  cc->EvalAddInPlace(ct11, ct10);
  cc->EvalSubInPlace(ct11, ct7);
  const auto& ct16 = cc->EvalRotate(ct11, 12);
  const auto& ct17 = v1[0];
  auto ct18 = cc->EvalMultNoRelin(ct17, ct16);
  cc->RelinearizeInPlace(ct18);
  const auto& digit_decomp1 = cc->EvalFastRotationPrecompute(ct18);
  std::vector<CiphertextT> v18(2);
  #pragma omp parallel for
  for (auto v20 = 0; v20 < 2; ++v20) {
    size_t v22 = v4[v20];
    const auto& ct20 = cc->EvalFastRotation(ct18, v22, 2 * cc->GetRingDimension(), digit_decomp1);
    const std::vector<CiphertextT> v23 = {ct20};
    v18[v20] = v23[0];
  }
  auto ct21 = v18[0];
  const auto& ct22 = v18[1];
  cc->EvalSubInPlace(ct21, ct22);
  cc->EvalAddInPlace(ct21, ct18);
  auto ct25 = cc->EvalRotate(ct21, 31);
  std::vector<CiphertextT> v24(1);
  cc->EvalSubInPlace(ct25, ct18);
  std::vector<CiphertextT> v25(v24);
  v25[0] = ct25;
  return v25;
}
std::vector<CiphertextT> det_clone_0_0__encrypt__arg0(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] size_t v1 = 15;
  [[maybe_unused]] size_t v2 = 12;
  [[maybe_unused]] size_t v3 = 13;
  [[maybe_unused]] size_t v4 = 14;
  int32_t v5 = v0[14];
  int32_t v6 = v0[13];
  int32_t v7 = v0[15];
  int32_t v8 = v0[12];
  const std::vector<int32_t> v9 = {v5, v5, v6, v6, v6, v8, v8, v8, v6, v8, v8, v8, v6, v8, v8, v8, v7, v7, v7, v5, v7, v7, v7, v5, v5, v5, v6, v6, v5, v5, v6, v6, v5, v5, v6, v6, v6, v8, v8, v8, v6, v8, v8, v8, v6, v8, v8, v8, v7, v7, v7, v5, v7, v7, v7, v5, v5, v5, v6, v6, v5, v5, v6, v6, v5, v5, v6, v6, v6, v8, v8, v8, v6, v8, v8, v8, v6, v8, v8, v8, v7, v7, v7, v5, v7, v7, v7, v5, v5, v5, v6, v6, v5, v5, v6, v6, v5, v5, v6, v6, v6, v8, v8, v8, v6, v8, v8, v8, v6, v8, v8, v8, v7, v7, v7, v5, v7, v7, v7, v5, v5, v5, v6, v6, v5, v5, v6, v6};
  std::vector<int32_t> v10(1 * 128);
  for (int64_t v10_i0 = 0; v10_i0 < 1; ++v10_i0) {
    for (int64_t v10_i1 = 0; v10_i1 < 128; ++v10_i1) {
      v10[v10_i1 + 128 * (v10_i0)] = v9[0 + v10_i1 * 1 + 128 * (0 + v10_i0 * 1)];
    }
  }
  std::vector<int64_t> v11(std::begin(v10), std::end(v10));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v11;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v11[i % v11.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v12 = {ct};
  return v12;
}
std::vector<CiphertextT> det_clone_0_0__encrypt__arg1(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 3;
  [[maybe_unused]] size_t v3 = 2;
  [[maybe_unused]] size_t v4 = 1;
  [[maybe_unused]] size_t v5 = 0;
  int32_t v6 = v0[0];
  int32_t v7 = v0[1];
  int32_t v8 = v0[2];
  int32_t v9 = v0[3];
  const std::vector<int32_t> v10 = {v6, v7, v8, v9, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v6, v7, v8, v9, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v6, v7, v8, v9, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v6, v7, v8, v9, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v11(1 * 128);
  for (int64_t v11_i0 = 0; v11_i0 < 1; ++v11_i0) {
    for (int64_t v11_i1 = 0; v11_i1 < 128; ++v11_i1) {
      v11[v11_i1 + 128 * (v11_i0)] = v10[0 + v11_i1 * 1 + 128 * (0 + v11_i0 * 1)];
    }
  }
  std::vector<int64_t> v12(std::begin(v11), std::end(v11));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> det_clone_0_0__encrypt__arg2(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 5;
  [[maybe_unused]] size_t v3 = 7;
  [[maybe_unused]] size_t v4 = 4;
  [[maybe_unused]] size_t v5 = 6;
  int32_t v6 = v0[6];
  int32_t v7 = v0[7];
  int32_t v8 = v0[4];
  int32_t v9 = v0[5];
  const std::vector<int32_t> v10 = {v9, v8, v8, v8, v6, v6, v9, v9, v7, v7, v7, v6, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v9, v8, v8, v8, v6, v6, v9, v9, v7, v7, v7, v6, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v9, v8, v8, v8, v6, v6, v9, v9, v7, v7, v7, v6, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v9, v8, v8, v8, v6, v6, v9, v9, v7, v7, v7, v6, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v11(1 * 128);
  for (int64_t v11_i0 = 0; v11_i0 < 1; ++v11_i0) {
    for (int64_t v11_i1 = 0; v11_i1 < 128; ++v11_i1) {
      v11[v11_i1 + 128 * (v11_i0)] = v10[0 + v11_i1 * 1 + 128 * (0 + v11_i0 * 1)];
    }
  }
  std::vector<int64_t> v12(std::begin(v11), std::end(v11));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v12;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v12[i % v12.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v13 = {ct};
  return v13;
}
std::vector<CiphertextT> det_clone_0_0__encrypt__arg3(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] size_t v1 = 9;
  [[maybe_unused]] size_t v2 = 8;
  [[maybe_unused]] size_t v3 = 10;
  [[maybe_unused]] size_t v4 = 11;
  int32_t v5 = v0[11];
  int32_t v6 = v0[10];
  int32_t v7 = v0[9];
  int32_t v8 = v0[8];
  const std::vector<int32_t> v9 = {v5, v5, v5, v6, v5, v5, v5, v6, v6, v6, v7, v7, v6, v6, v7, v7, v6, v6, v7, v7, v7, v8, v8, v8, v7, v8, v8, v8, v7, v8, v8, v8, v5, v5, v5, v6, v5, v5, v5, v6, v6, v6, v7, v7, v6, v6, v7, v7, v6, v6, v7, v7, v7, v8, v8, v8, v7, v8, v8, v8, v7, v8, v8, v8, v5, v5, v5, v6, v5, v5, v5, v6, v6, v6, v7, v7, v6, v6, v7, v7, v6, v6, v7, v7, v7, v8, v8, v8, v7, v8, v8, v8, v7, v8, v8, v8, v5, v5, v5, v6, v5, v5, v5, v6, v6, v6, v7, v7, v6, v6, v7, v7, v6, v6, v7, v7, v7, v8, v8, v8, v7, v8, v8, v8, v7, v8, v8, v8};
  std::vector<int32_t> v10(1 * 128);
  for (int64_t v10_i0 = 0; v10_i0 < 1; ++v10_i0) {
    for (int64_t v10_i1 = 0; v10_i1 < 128; ++v10_i1) {
      v10[v10_i1 + 128 * (v10_i0)] = v9[0 + v10_i1 * 1 + 128 * (0 + v10_i0 * 1)];
    }
  }
  std::vector<int64_t> v11(std::begin(v10), std::end(v10));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v11;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v11[i % v11.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v12 = {ct};
  return v12;
}
std::vector<int32_t> det_clone_0_0__decrypt__result0(CryptoContextT cc, std::vector<CiphertextT> v0, PrivateKeyT sk) {
  [[maybe_unused]] size_t v1 = 3;
  [[maybe_unused]] size_t v2 = 0;
  const auto& ct = v0[0];
  PlaintextT pt;
  cc->Decrypt(sk, ct, &pt);
  pt->SetLength(128);
  const auto& v3_cast = pt->GetPackedValue();
  std::vector<int32_t> v3(std::begin(v3_cast), std::end(v3_cast));
  int32_t v4 = v3[3 + 128 * (0)];
  const std::vector<int32_t> v5 = {v4};
  return v5;
}
CryptoContextT det_clone_0_0__generate_crypto_context() {
  CCParamsT params;
  params.SetMultiplicativeDepth(3);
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
  cc->EvalRotateKeyGen(sk, {52, 28, 16, 62, 24, 31, 12});
  return cc;
}
