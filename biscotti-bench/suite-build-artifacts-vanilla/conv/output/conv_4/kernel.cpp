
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
  std::vector<int64_t> v2 = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  std::vector<int64_t> v3 = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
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
  std::vector<size_t> v3 = {48, 56, 116, 60};
  [[maybe_unused]] size_t v4 = 3;
  [[maybe_unused]] size_t v5 = 2;
  [[maybe_unused]] size_t v6 = 0;
  [[maybe_unused]] size_t v7 = 48;
  [[maybe_unused]] size_t v8 = 1;
  const auto& ct = v0[0];
  const auto& ct1 = v1[0];
  auto ct2 = cc->EvalMultNoRelin(ct, ct1);
  cc->RelinearizeInPlace(ct2);
  const auto& ct4 = cc->EvalRotate(ct2, 48);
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
  std::vector<CiphertextT> v10(1);
  #pragma omp parallel for
  for (auto v12 = 0; v12 < 4; ++v12) {
    size_t v14 = v3[v12];
    const auto& ct12 = cc->EvalFastRotation(ct5, v14, 2 * cc->GetRingDimension(), digit_decomp);
    const std::vector<CiphertextT> v15 = {ct12};
    v9[v12] = v15[0];
  }
  auto ct13 = v9[0];
  auto ct14 = v9[1];
  const auto& ct15 = v9[2];
  const auto& ct16 = v9[3];
  cc->EvalAddInPlace(ct13, ct16);
  cc->EvalAddInPlace(ct14, ct15);
  cc->EvalAddInPlace(ct14, ct13);
  cc->EvalAddInPlace(ct14, ct2);
  std::vector<CiphertextT> v16(v10);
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
  [[maybe_unused]] size_t v2 = 15;
  [[maybe_unused]] size_t v3 = 14;
  [[maybe_unused]] size_t v4 = 11;
  [[maybe_unused]] size_t v5 = 7;
  [[maybe_unused]] size_t v6 = 13;
  [[maybe_unused]] size_t v7 = 3;
  [[maybe_unused]] size_t v8 = 10;
  [[maybe_unused]] size_t v9 = 1;
  [[maybe_unused]] size_t v10 = 6;
  [[maybe_unused]] size_t v11 = 12;
  [[maybe_unused]] size_t v12 = 9;
  [[maybe_unused]] size_t v13 = 8;
  [[maybe_unused]] size_t v14 = 4;
  [[maybe_unused]] size_t v15 = 2;
  [[maybe_unused]] size_t v16 = 0;
  [[maybe_unused]] size_t v17 = 5;
  int32_t v18 = v0[5];
  int32_t v19 = v0[2];
  int32_t v20 = v0[0];
  int32_t v21 = v0[9];
  int32_t v22 = v0[6];
  int32_t v23 = v0[4];
  int32_t v24 = v0[1];
  int32_t v25 = v0[8];
  int32_t v26 = v0[10];
  int32_t v27 = v0[3];
  int32_t v28 = v0[7];
  int32_t v29 = v0[11];
  int32_t v30 = v0[13];
  int32_t v31 = v0[12];
  int32_t v32 = v0[14];
  int32_t v33 = v0[15];
  const std::vector<int32_t> v34 = {v18, v22, v21, v26, v19, v27, v22, v28, v20, v24, v23, v18, v21, v26, v30, v32, v22, v28, v26, v29, v23, v18, v25, v21, v24, v19, v18, v22, v25, v21, v31, v30, v26, v29, v32, v33, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v18, v22, v21, v26, v19, v27, v22, v28, v20, v24, v23, v18, v21, v26, v30, v32, v22, v28, v26, v29, v23, v18, v25, v21, v24, v19, v18, v22, v25, v21, v31, v30, v26, v29, v32, v33, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v18, v22, v21, v26, v19, v27, v22, v28, v20, v24, v23, v18, v21, v26, v30, v32, v22, v28, v26, v29, v23, v18, v25, v21, v24, v19, v18, v22, v25, v21, v31, v30, v26, v29, v32, v33, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v18, v22, v21, v26, v19, v27, v22, v28, v20, v24, v23, v18, v21, v26, v30, v32, v22, v28, v26, v29, v23, v18, v25, v21, v24, v19, v18, v22, v25, v21, v31, v30, v26, v29, v32, v33, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v35(1 * 256);
  for (int64_t v35_i0 = 0; v35_i0 < 1; ++v35_i0) {
    for (int64_t v35_i1 = 0; v35_i1 < 256; ++v35_i1) {
      v35[v35_i1 + 256 * (v35_i0)] = v34[0 + v35_i1 * 1 + 256 * (0 + v35_i0 * 1)];
    }
  }
  std::vector<int64_t> v36(std::begin(v35), std::end(v35));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v36;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v36[i % v36.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v37 = {ct};
  return v37;
}
std::vector<CiphertextT> conv_clone_0_0__encrypt__arg1(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 6;
  [[maybe_unused]] size_t v3 = 1;
  [[maybe_unused]] size_t v4 = 3;
  [[maybe_unused]] size_t v5 = 5;
  [[maybe_unused]] size_t v6 = 7;
  [[maybe_unused]] size_t v7 = 8;
  [[maybe_unused]] size_t v8 = 2;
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
  const std::vector<int32_t> v20 = {v11, v11, v11, v11, v12, v12, v12, v12, v13, v13, v13, v13, v14, v14, v14, v14, v15, v15, v15, v15, v16, v16, v16, v16, v17, v17, v17, v17, v18, v18, v18, v18, v19, v19, v19, v19, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v11, v11, v11, v11, v12, v12, v12, v12, v13, v13, v13, v13, v14, v14, v14, v14, v15, v15, v15, v15, v16, v16, v16, v16, v17, v17, v17, v17, v18, v18, v18, v18, v19, v19, v19, v19, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v11, v11, v11, v11, v12, v12, v12, v12, v13, v13, v13, v13, v14, v14, v14, v14, v15, v15, v15, v15, v16, v16, v16, v16, v17, v17, v17, v17, v18, v18, v18, v18, v19, v19, v19, v19, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v11, v11, v11, v11, v12, v12, v12, v12, v13, v13, v13, v13, v14, v14, v14, v14, v15, v15, v15, v15, v16, v16, v16, v16, v17, v17, v17, v17, v18, v18, v18, v18, v19, v19, v19, v19, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v21(1 * 256);
  for (int64_t v21_i0 = 0; v21_i0 < 1; ++v21_i0) {
    for (int64_t v21_i1 = 0; v21_i1 < 256; ++v21_i1) {
      v21[v21_i1 + 256 * (v21_i0)] = v20[0 + v21_i1 * 1 + 256 * (0 + v21_i0 * 1)];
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
  [[maybe_unused]] size_t v1 = 35;
  [[maybe_unused]] size_t v2 = 34;
  [[maybe_unused]] size_t v3 = 33;
  [[maybe_unused]] size_t v4 = 32;
  [[maybe_unused]] size_t v5 = 0;
  const auto& ct = v0[0];
  PlaintextT pt;
  cc->Decrypt(sk, ct, &pt);
  pt->SetLength(256);
  const auto& v6_cast = pt->GetPackedValue();
  std::vector<int32_t> v6(std::begin(v6_cast), std::end(v6_cast));
  int32_t v7 = v6[32 + 256 * (0)];
  int32_t v8 = v6[33 + 256 * (0)];
  int32_t v9 = v6[34 + 256 * (0)];
  int32_t v10 = v6[35 + 256 * (0)];
  const std::vector<int32_t> v11 = {v7, v8, v9, v10};
  return v11;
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
  cc->EvalRotateKeyGen(sk, {116, 56, 60, 48});
  return cc;
}
