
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

std::vector<CiphertextT> mm_clone_0_0(CryptoContextT cc, std::vector<CiphertextT> v0, std::vector<CiphertextT> v1, std::vector<CiphertextT> v2, std::vector<CiphertextT> v3) {
  std::vector<size_t> v4 = {254, 255};
  [[maybe_unused]] size_t v5 = 1;
  [[maybe_unused]] size_t v6 = 0;
  const auto& ct = v1[0];
  const auto& ct1 = v2[0];
  auto ct2 = cc->EvalMultNoRelin(ct, ct1);
  const auto& ct3 = v0[0];
  const auto& ct4 = v3[0];
  const auto& ct5 = cc->EvalMultNoRelin(ct3, ct4);
  cc->EvalAddInPlace(ct2, ct5);
  cc->RelinearizeInPlace(ct2);
  const auto& digit_decomp = cc->EvalFastRotationPrecompute(ct2);
  std::vector<CiphertextT> v7(2);
  #pragma omp parallel for
  for (auto v9 = 0; v9 < 2; ++v9) {
    size_t v11 = v4[v9];
    const auto& ct8 = cc->EvalFastRotation(ct2, v11, 2 * cc->GetRingDimension(), digit_decomp);
    const std::vector<CiphertextT> v12 = {ct8};
    v7[v9] = v12[0];
  }
  auto ct9 = v7[0];
  const auto& ct10 = v7[1];
  cc->EvalAddInPlace(ct9, ct10);
  std::vector<CiphertextT> v13(1);
  cc->EvalAddInPlace(ct9, ct2);
  std::vector<CiphertextT> v14(v13);
  v14[0] = ct9;
  return v14;
}
std::vector<CiphertextT> mm_clone_0_0__encrypt__arg0(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 25;
  [[maybe_unused]] size_t v3 = 23;
  [[maybe_unused]] size_t v4 = 17;
  [[maybe_unused]] size_t v5 = 21;
  [[maybe_unused]] size_t v6 = 15;
  [[maybe_unused]] size_t v7 = 19;
  [[maybe_unused]] size_t v8 = 13;
  [[maybe_unused]] size_t v9 = 35;
  [[maybe_unused]] size_t v10 = 33;
  [[maybe_unused]] size_t v11 = 31;
  [[maybe_unused]] size_t v12 = 11;
  [[maybe_unused]] size_t v13 = 29;
  [[maybe_unused]] size_t v14 = 5;
  [[maybe_unused]] size_t v15 = 9;
  [[maybe_unused]] size_t v16 = 3;
  [[maybe_unused]] size_t v17 = 7;
  [[maybe_unused]] size_t v18 = 27;
  [[maybe_unused]] size_t v19 = 1;
  int32_t v20 = v0[1];
  int32_t v21 = v0[7];
  int32_t v22 = v0[3];
  int32_t v23 = v0[9];
  int32_t v24 = v0[5];
  int32_t v25 = v0[11];
  int32_t v26 = v0[13];
  int32_t v27 = v0[19];
  int32_t v28 = v0[15];
  int32_t v29 = v0[21];
  int32_t v30 = v0[17];
  int32_t v31 = v0[23];
  int32_t v32 = v0[25];
  int32_t v33 = v0[31];
  int32_t v34 = v0[27];
  int32_t v35 = v0[33];
  int32_t v36 = v0[29];
  int32_t v37 = v0[35];
  const std::vector<int32_t> v38 = {v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v39(1 * 1024);
  for (int64_t v39_i0 = 0; v39_i0 < 1; ++v39_i0) {
    for (int64_t v39_i1 = 0; v39_i1 < 1024; ++v39_i1) {
      v39[v39_i1 + 1024 * (v39_i0)] = v38[0 + v39_i1 * 1 + 1024 * (0 + v39_i0 * 1)];
    }
  }
  std::vector<int64_t> v40(std::begin(v39), std::end(v39));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v40;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v40[i % v40.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v41 = {ct};
  return v41;
}
std::vector<CiphertextT> mm_clone_0_0__encrypt__arg1(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 26;
  [[maybe_unused]] size_t v3 = 24;
  [[maybe_unused]] size_t v4 = 22;
  [[maybe_unused]] size_t v5 = 16;
  [[maybe_unused]] size_t v6 = 20;
  [[maybe_unused]] size_t v7 = 14;
  [[maybe_unused]] size_t v8 = 18;
  [[maybe_unused]] size_t v9 = 12;
  [[maybe_unused]] size_t v10 = 34;
  [[maybe_unused]] size_t v11 = 32;
  [[maybe_unused]] size_t v12 = 30;
  [[maybe_unused]] size_t v13 = 10;
  [[maybe_unused]] size_t v14 = 4;
  [[maybe_unused]] size_t v15 = 8;
  [[maybe_unused]] size_t v16 = 28;
  [[maybe_unused]] size_t v17 = 2;
  [[maybe_unused]] size_t v18 = 6;
  [[maybe_unused]] size_t v19 = 0;
  int32_t v20 = v0[0];
  int32_t v21 = v0[6];
  int32_t v22 = v0[2];
  int32_t v23 = v0[8];
  int32_t v24 = v0[4];
  int32_t v25 = v0[10];
  int32_t v26 = v0[12];
  int32_t v27 = v0[18];
  int32_t v28 = v0[14];
  int32_t v29 = v0[20];
  int32_t v30 = v0[16];
  int32_t v31 = v0[22];
  int32_t v32 = v0[24];
  int32_t v33 = v0[30];
  int32_t v34 = v0[26];
  int32_t v35 = v0[32];
  int32_t v36 = v0[28];
  int32_t v37 = v0[34];
  const std::vector<int32_t> v38 = {v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v20, v22, v24, v20, v22, v24, v20, v22, v24, v26, v28, v30, v26, v28, v30, v26, v28, v30, v32, v34, v36, v32, v34, v36, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v21, v23, v25, v21, v23, v25, v27, v29, v31, v27, v29, v31, v27, v29, v31, v33, v35, v37, v33, v35, v37, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v39(1 * 1024);
  for (int64_t v39_i0 = 0; v39_i0 < 1; ++v39_i0) {
    for (int64_t v39_i1 = 0; v39_i1 < 1024; ++v39_i1) {
      v39[v39_i1 + 1024 * (v39_i0)] = v38[0 + v39_i1 * 1 + 1024 * (0 + v39_i0 * 1)];
    }
  }
  std::vector<int64_t> v40(std::begin(v39), std::end(v39));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v40;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v40[i % v40.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v41 = {ct};
  return v41;
}
std::vector<CiphertextT> mm_clone_0_0__encrypt__arg2(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 16;
  [[maybe_unused]] size_t v3 = 17;
  [[maybe_unused]] size_t v4 = 4;
  [[maybe_unused]] size_t v5 = 5;
  [[maybe_unused]] size_t v6 = 26;
  [[maybe_unused]] size_t v7 = 14;
  [[maybe_unused]] size_t v8 = 15;
  [[maybe_unused]] size_t v9 = 2;
  [[maybe_unused]] size_t v10 = 3;
  [[maybe_unused]] size_t v11 = 24;
  [[maybe_unused]] size_t v12 = 29;
  [[maybe_unused]] size_t v13 = 25;
  [[maybe_unused]] size_t v14 = 12;
  [[maybe_unused]] size_t v15 = 28;
  [[maybe_unused]] size_t v16 = 13;
  [[maybe_unused]] size_t v17 = 27;
  [[maybe_unused]] size_t v18 = 0;
  [[maybe_unused]] size_t v19 = 1;
  int32_t v20 = v0[1];
  int32_t v21 = v0[0];
  int32_t v22 = v0[13];
  int32_t v23 = v0[12];
  int32_t v24 = v0[25];
  int32_t v25 = v0[24];
  int32_t v26 = v0[3];
  int32_t v27 = v0[2];
  int32_t v28 = v0[15];
  int32_t v29 = v0[14];
  int32_t v30 = v0[27];
  int32_t v31 = v0[26];
  int32_t v32 = v0[5];
  int32_t v33 = v0[4];
  int32_t v34 = v0[17];
  int32_t v35 = v0[16];
  int32_t v36 = v0[29];
  int32_t v37 = v0[28];
  const std::vector<int32_t> v38 = {v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v39(1 * 1024);
  for (int64_t v39_i0 = 0; v39_i0 < 1; ++v39_i0) {
    for (int64_t v39_i1 = 0; v39_i1 < 1024; ++v39_i1) {
      v39[v39_i1 + 1024 * (v39_i0)] = v38[0 + v39_i1 * 1 + 1024 * (0 + v39_i0 * 1)];
    }
  }
  std::vector<int64_t> v40(std::begin(v39), std::end(v39));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v40;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v40[i % v40.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v41 = {ct};
  return v41;
}
std::vector<CiphertextT> mm_clone_0_0__encrypt__arg3(CryptoContextT cc, std::vector<int32_t> v0, PublicKeyT pk) {
  [[maybe_unused]] int32_t v1 = 0;
  [[maybe_unused]] size_t v2 = 35;
  [[maybe_unused]] size_t v3 = 22;
  [[maybe_unused]] size_t v4 = 34;
  [[maybe_unused]] size_t v5 = 23;
  [[maybe_unused]] size_t v6 = 10;
  [[maybe_unused]] size_t v7 = 11;
  [[maybe_unused]] size_t v8 = 32;
  [[maybe_unused]] size_t v9 = 33;
  [[maybe_unused]] size_t v10 = 20;
  [[maybe_unused]] size_t v11 = 21;
  [[maybe_unused]] size_t v12 = 8;
  [[maybe_unused]] size_t v13 = 9;
  [[maybe_unused]] size_t v14 = 30;
  [[maybe_unused]] size_t v15 = 31;
  [[maybe_unused]] size_t v16 = 18;
  [[maybe_unused]] size_t v17 = 19;
  [[maybe_unused]] size_t v18 = 6;
  [[maybe_unused]] size_t v19 = 7;
  int32_t v20 = v0[7];
  int32_t v21 = v0[6];
  int32_t v22 = v0[19];
  int32_t v23 = v0[18];
  int32_t v24 = v0[31];
  int32_t v25 = v0[30];
  int32_t v26 = v0[9];
  int32_t v27 = v0[8];
  int32_t v28 = v0[21];
  int32_t v29 = v0[20];
  int32_t v30 = v0[33];
  int32_t v31 = v0[32];
  int32_t v32 = v0[11];
  int32_t v33 = v0[10];
  int32_t v34 = v0[23];
  int32_t v35 = v0[22];
  int32_t v36 = v0[35];
  int32_t v37 = v0[34];
  const std::vector<int32_t> v38 = {v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v20, v22, v24, v26, v28, v30, v32, v34, v36, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v21, v23, v25, v27, v29, v31, v33, v35, v37, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1, v1};
  std::vector<int32_t> v39(1 * 1024);
  for (int64_t v39_i0 = 0; v39_i0 < 1; ++v39_i0) {
    for (int64_t v39_i1 = 0; v39_i1 < 1024; ++v39_i1) {
      v39[v39_i1 + 1024 * (v39_i0)] = v38[0 + v39_i1 * 1 + 1024 * (0 + v39_i0 * 1)];
    }
  }
  std::vector<int64_t> v40(std::begin(v39), std::end(v39));
  auto pt_filled_n = cc->GetCryptoParameters()->GetElementParams()->GetRingDimension() / 2;
  auto pt_filled = v40;
  pt_filled.clear();
  pt_filled.reserve(pt_filled_n);
  for (unsigned i = 0; i < pt_filled_n; ++i) {
    pt_filled.push_back(v40[i % v40.size()]);
  }
  auto pt = cc->MakePackedPlaintext(pt_filled);
  const auto& ct = cc->Encrypt(pk, pt);
  const std::vector<CiphertextT> v41 = {ct};
  return v41;
}
std::vector<int32_t> mm_clone_0_0__decrypt__result0(CryptoContextT cc, std::vector<CiphertextT> v0, PrivateKeyT sk) {
  [[maybe_unused]] size_t v1 = 107;
  [[maybe_unused]] size_t v2 = 188;
  [[maybe_unused]] size_t v3 = 104;
  [[maybe_unused]] size_t v4 = 185;
  [[maybe_unused]] size_t v5 = 101;
  [[maybe_unused]] size_t v6 = 182;
  [[maybe_unused]] size_t v7 = 53;
  [[maybe_unused]] size_t v8 = 134;
  [[maybe_unused]] size_t v9 = 50;
  [[maybe_unused]] size_t v10 = 131;
  [[maybe_unused]] size_t v11 = 47;
  [[maybe_unused]] size_t v12 = 128;
  [[maybe_unused]] size_t v13 = 98;
  [[maybe_unused]] size_t v14 = 179;
  [[maybe_unused]] size_t v15 = 95;
  [[maybe_unused]] size_t v16 = 176;
  [[maybe_unused]] size_t v17 = 92;
  [[maybe_unused]] size_t v18 = 173;
  [[maybe_unused]] size_t v19 = 44;
  [[maybe_unused]] size_t v20 = 125;
  [[maybe_unused]] size_t v21 = 41;
  [[maybe_unused]] size_t v22 = 122;
  [[maybe_unused]] size_t v23 = 38;
  [[maybe_unused]] size_t v24 = 119;
  [[maybe_unused]] size_t v25 = 89;
  [[maybe_unused]] size_t v26 = 170;
  [[maybe_unused]] size_t v27 = 86;
  [[maybe_unused]] size_t v28 = 167;
  [[maybe_unused]] size_t v29 = 83;
  [[maybe_unused]] size_t v30 = 164;
  [[maybe_unused]] size_t v31 = 35;
  [[maybe_unused]] size_t v32 = 116;
  [[maybe_unused]] size_t v33 = 32;
  [[maybe_unused]] size_t v34 = 113;
  [[maybe_unused]] size_t v35 = 29;
  [[maybe_unused]] size_t v36 = 110;
  [[maybe_unused]] size_t v37 = 0;
  const auto& ct = v0[0];
  PlaintextT pt;
  cc->Decrypt(sk, ct, &pt);
  pt->SetLength(1024);
  const auto& v38_cast = pt->GetPackedValue();
  std::vector<int32_t> v38(std::begin(v38_cast), std::end(v38_cast));
  int32_t v39 = v38[110 + 1024 * (0)];
  int32_t v40 = v38[29 + 1024 * (0)];
  int32_t v41 = v38[113 + 1024 * (0)];
  int32_t v42 = v38[32 + 1024 * (0)];
  int32_t v43 = v38[116 + 1024 * (0)];
  int32_t v44 = v38[35 + 1024 * (0)];
  int32_t v45 = v38[164 + 1024 * (0)];
  int32_t v46 = v38[83 + 1024 * (0)];
  int32_t v47 = v38[167 + 1024 * (0)];
  int32_t v48 = v38[86 + 1024 * (0)];
  int32_t v49 = v38[170 + 1024 * (0)];
  int32_t v50 = v38[89 + 1024 * (0)];
  int32_t v51 = v38[119 + 1024 * (0)];
  int32_t v52 = v38[38 + 1024 * (0)];
  int32_t v53 = v38[122 + 1024 * (0)];
  int32_t v54 = v38[41 + 1024 * (0)];
  int32_t v55 = v38[125 + 1024 * (0)];
  int32_t v56 = v38[44 + 1024 * (0)];
  int32_t v57 = v38[173 + 1024 * (0)];
  int32_t v58 = v38[92 + 1024 * (0)];
  int32_t v59 = v38[176 + 1024 * (0)];
  int32_t v60 = v38[95 + 1024 * (0)];
  int32_t v61 = v38[179 + 1024 * (0)];
  int32_t v62 = v38[98 + 1024 * (0)];
  int32_t v63 = v38[128 + 1024 * (0)];
  int32_t v64 = v38[47 + 1024 * (0)];
  int32_t v65 = v38[131 + 1024 * (0)];
  int32_t v66 = v38[50 + 1024 * (0)];
  int32_t v67 = v38[134 + 1024 * (0)];
  int32_t v68 = v38[53 + 1024 * (0)];
  int32_t v69 = v38[182 + 1024 * (0)];
  int32_t v70 = v38[101 + 1024 * (0)];
  int32_t v71 = v38[185 + 1024 * (0)];
  int32_t v72 = v38[104 + 1024 * (0)];
  int32_t v73 = v38[188 + 1024 * (0)];
  int32_t v74 = v38[107 + 1024 * (0)];
  const std::vector<int32_t> v75 = {v39, v40, v41, v42, v43, v44, v45, v46, v47, v48, v49, v50, v51, v52, v53, v54, v55, v56, v57, v58, v59, v60, v61, v62, v63, v64, v65, v66, v67, v68, v69, v70, v71, v72, v73, v74};
  return v75;
}
CryptoContextT mm_clone_0_0__generate_crypto_context() {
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
CryptoContextT mm_clone_0_0__configure_crypto_context(CryptoContextT cc, PrivateKeyT sk) {
  cc->EvalMultKeyGen(sk);
  cc->EvalRotateKeyGen(sk, {255, 254});
  return cc;
}
