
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

std::vector<CiphertextT> square_clone_0_0(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<CiphertextT> v1) {
  [[maybe_unused]] size_t v2 = 0;
  const auto& ct = v1[0];
  const auto& ct1 = v0[0];
  auto ct2 = cc->EvalMultNoRelin(ct, ct1);
  std::vector<CiphertextT> v3(1);
  cc->RelinearizeInPlace(ct2);
  std::vector<CiphertextT> v4(v3);
  v4[0] = ct2;
  return v4;
}
std::vector<CiphertextT> square_clone_0_0__encrypt__arg0(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 13;
  [[maybe_unused]] size_t v3 = 14;
  [[maybe_unused]] size_t v4 = 12;
  [[maybe_unused]] size_t v5 = 11;
  [[maybe_unused]] size_t v6 = 15;
  [[maybe_unused]] size_t v7 = 8;
  [[maybe_unused]] size_t v8 = 9;
  [[maybe_unused]] size_t v9 = 6;
  [[maybe_unused]] size_t v10 = 5;
  [[maybe_unused]] size_t v11 = 3;
  [[maybe_unused]] size_t v12 = 10;
  [[maybe_unused]] size_t v13 = 2;
  [[maybe_unused]] size_t v14 = 4;
  [[maybe_unused]] size_t v15 = 1;
  [[maybe_unused]] size_t v16 = 7;
  [[maybe_unused]] size_t v17 = 0;
  int32_t v18 = v0[0];
  int32_t v19 = v0[1];
  int32_t v20 = v0[2];
  int32_t v21 = v0[3];
  int32_t v22 = v0[4];
  int32_t v23 = v0[5];
  int32_t v24 = v0[6];
  int32_t v25 = v0[7];
  int32_t v26 = v0[8];
  int32_t v27 = v0[9];
  int32_t v28 = v0[10];
  int32_t v29 = v0[11];
  int32_t v30 = v0[12];
  int32_t v31 = v0[13];
  int32_t v32 = v0[14];
  int32_t v33 = v0[15];
  const std::vector<int32_t> v34 = {v1, v22, v23, v1, v19, v1, v31, v18, v1, v25, v20, v1, v1, v1, v30, v26, v1, v1, v33, v1, v28, v1, v1, v1, v24, v32, v21, v1, v29, v1, v27, v1, v1, v22, v23, v1, v19, v1, v31, v18, v1, v25, v20, v1, v1, v1, v30, v26, v1, v1, v33, v1, v28, v1, v1, v1, v24, v32, v21, v1, v29, v1, v27, v1, v1, v22, v23, v1, v19, v1, v31, v18, v1, v25, v20, v1, v1, v1, v30, v26, v1, v1, v33, v1, v28, v1, v1, v1, v24, v32, v21, v1, v29, v1, v27, v1, v1, v22, v23, v1, v19, v1, v31, v18, v1, v25, v20, v1, v1, v1, v30, v26, v1, v1, v33, v1, v28, v1, v1, v1, v24, v32, v21, v1, v29, v1, v27, v1};
  std::vector<int32_t> v35(1 * 128);
  for (int64_t v35_i0 = 0; v35_i0 < 1; ++v35_i0) {
    for (int64_t v35_i1 = 0; v35_i1 < 128; ++v35_i1) {
      v35[v35_i1 + 128 * (v35_i0)] = v34[0 + v35_i1 * 1 + 128 * (0 + v35_i0 * 1)];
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
std::vector<CiphertextT> square_clone_0_0__encrypt__arg1(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 13;
  [[maybe_unused]] size_t v3 = 14;
  [[maybe_unused]] size_t v4 = 12;
  [[maybe_unused]] size_t v5 = 11;
  [[maybe_unused]] size_t v6 = 15;
  [[maybe_unused]] size_t v7 = 8;
  [[maybe_unused]] size_t v8 = 9;
  [[maybe_unused]] size_t v9 = 6;
  [[maybe_unused]] size_t v10 = 5;
  [[maybe_unused]] size_t v11 = 3;
  [[maybe_unused]] size_t v12 = 10;
  [[maybe_unused]] size_t v13 = 2;
  [[maybe_unused]] size_t v14 = 4;
  [[maybe_unused]] size_t v15 = 1;
  [[maybe_unused]] size_t v16 = 7;
  [[maybe_unused]] size_t v17 = 0;
  int32_t v18 = v0[0];
  int32_t v19 = v0[1];
  int32_t v20 = v0[2];
  int32_t v21 = v0[3];
  int32_t v22 = v0[4];
  int32_t v23 = v0[5];
  int32_t v24 = v0[6];
  int32_t v25 = v0[7];
  int32_t v26 = v0[8];
  int32_t v27 = v0[9];
  int32_t v28 = v0[10];
  int32_t v29 = v0[11];
  int32_t v30 = v0[12];
  int32_t v31 = v0[13];
  int32_t v32 = v0[14];
  int32_t v33 = v0[15];
  const std::vector<int32_t> v34 = {v1, v22, v23, v1, v19, v1, v31, v18, v1, v25, v20, v1, v1, v1, v30, v26, v1, v1, v33, v1, v28, v1, v1, v1, v24, v32, v21, v1, v29, v1, v27, v1, v1, v22, v23, v1, v19, v1, v31, v18, v1, v25, v20, v1, v1, v1, v30, v26, v1, v1, v33, v1, v28, v1, v1, v1, v24, v32, v21, v1, v29, v1, v27, v1, v1, v22, v23, v1, v19, v1, v31, v18, v1, v25, v20, v1, v1, v1, v30, v26, v1, v1, v33, v1, v28, v1, v1, v1, v24, v32, v21, v1, v29, v1, v27, v1, v1, v22, v23, v1, v19, v1, v31, v18, v1, v25, v20, v1, v1, v1, v30, v26, v1, v1, v33, v1, v28, v1, v1, v1, v24, v32, v21, v1, v29, v1, v27, v1};
  std::vector<int32_t> v35(1 * 128);
  for (int64_t v35_i0 = 0; v35_i0 < 1; ++v35_i0) {
    for (int64_t v35_i1 = 0; v35_i1 < 128; ++v35_i1) {
      v35[v35_i1 + 128 * (v35_i0)] = v34[0 + v35_i1 * 1 + 128 * (0 + v35_i0 * 1)];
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
std::vector<int32_t> square_clone_0_0__decrypt__result0(CryptoContextT cc, std::vector<CiphertextT> v0, PrivateKeyT sk) {
  [[maybe_unused]] size_t v1 = 18;
  [[maybe_unused]] size_t v2 = 25;
  [[maybe_unused]] size_t v3 = 14;
  [[maybe_unused]] size_t v4 = 28;
  [[maybe_unused]] size_t v5 = 20;
  [[maybe_unused]] size_t v6 = 30;
  [[maybe_unused]] size_t v7 = 15;
  [[maybe_unused]] size_t v8 = 9;
  [[maybe_unused]] size_t v9 = 6;
  [[maybe_unused]] size_t v10 = 24;
  [[maybe_unused]] size_t v11 = 26;
  [[maybe_unused]] size_t v12 = 2;
  [[maybe_unused]] size_t v13 = 10;
  [[maybe_unused]] size_t v14 = 1;
  [[maybe_unused]] size_t v15 = 4;
  [[maybe_unused]] size_t v16 = 7;
  [[maybe_unused]] size_t v17 = 0;
  const auto& ct = v0[0];
  PlaintextT pt;
  cc->Decrypt(sk, ct, &pt);
  pt->SetLength(128);
  const auto& v18_cast = pt->GetPackedValue();
  std::vector<int32_t> v18(std::begin(v18_cast), std::end(v18_cast));
  int32_t v19 = v18[7 + 128 * (0)];
  int32_t v20 = v18[4 + 128 * (0)];
  int32_t v21 = v18[10 + 128 * (0)];
  int32_t v22 = v18[26 + 128 * (0)];
  int32_t v23 = v18[1 + 128 * (0)];
  int32_t v24 = v18[2 + 128 * (0)];
  int32_t v25 = v18[24 + 128 * (0)];
  int32_t v26 = v18[9 + 128 * (0)];
  int32_t v27 = v18[15 + 128 * (0)];
  int32_t v28 = v18[30 + 128 * (0)];
  int32_t v29 = v18[20 + 128 * (0)];
  int32_t v30 = v18[28 + 128 * (0)];
  int32_t v31 = v18[14 + 128 * (0)];
  int32_t v32 = v18[6 + 128 * (0)];
  int32_t v33 = v18[25 + 128 * (0)];
  int32_t v34 = v18[18 + 128 * (0)];
  const std::vector<int32_t> v35 = {v19, v20, v21, v22, v23, v24, v25, v26, v27, v28, v29, v30, v31, v32, v33, v34};
  return v35;
}
CryptoContextT square_clone_0_0__generate_crypto_context() {
  CCParamsT params;
  params.SetMultiplicativeDepth(1);
  params.SetPlaintextModulus(65537);
  params.SetKeySwitchTechnique(HYBRID);
  CryptoContextT cc = GenCryptoContext(params);
  cc->Enable(PKE);
  cc->Enable(KEYSWITCH);
  cc->Enable(LEVELEDSHE);
  return cc;
}
CryptoContextT square_clone_0_0__configure_crypto_context(CryptoContextT cc, PrivateKeyT sk) {
  cc->EvalMultKeyGen(sk);
  return cc;
}
