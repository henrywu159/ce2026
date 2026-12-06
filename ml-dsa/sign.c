#include <stdint.h>
#include <string.h>
#include "params.h"
#include "sign.h"
#include "packing.h"
#include "polyvec.h"
#include "poly.h"
#include "randombytes.h"
#include "symmetric.h"
#include "fips202.h"

/*************************************************
* Name:        crypto_sign_keypair_internal
*
* Description: Generates public and private key with deterministic seed.
*
* Arguments:   - uint8_t *pk: pointer to output public key (allocated
*                             array of CRYPTO_PUBLICKEYBYTES bytes)
*              - uint8_t *sk: pointer to output private key (allocated
*                             array of CRYPTO_SECRETKEYBYTES bytes)
*              - const uint8_t *seed: pointer to input seed (SEEDBYTES bytes)
*
* Returns 0 (success)
**************************************************/
int crypto_sign_keypair_internal(uint8_t *pk, uint8_t *sk,
                                const uint8_t seed[SEEDBYTES]) {
  uint8_t seedbuf[2*SEEDBYTES + CRHBYTES];
  uint8_t tr[TRBYTES];
  const uint8_t *rho, *rhoprime, *key;
  poly tmp2, tmp, tmp3;
  unsigned int i, j, nonce = 0;

  /* Use provided seed instead of random bytes */
  memcpy(seedbuf, seed, SEEDBYTES);
  seedbuf[SEEDBYTES+0] = K;
  seedbuf[SEEDBYTES+1] = L;
  shake256(seedbuf, 2*SEEDBYTES + CRHBYTES, seedbuf, SEEDBYTES+2);
  rho = seedbuf;
  rhoprime = rho + SEEDBYTES;
  key = rhoprime + CRHBYTES;

  /* Sample short vectors s1 and s2 */
  for(i = 0; i < L; i++){
    poly_uniform_eta(&tmp, rhoprime, nonce++);
    polyeta_pack(sk + 2*SEEDBYTES + TRBYTES + i*POLYETA_PACKEDBYTES, &tmp);
  }

  for(i = 0; i < SEEDBYTES; ++i)
    pk[i] = rho[i];

  for(i = 0; i < K; i++){
    /* Matrix-vector multiplication */
    polyeta_unpack(&tmp3, sk + 2*SEEDBYTES + TRBYTES + 0*POLYETA_PACKEDBYTES);
    poly_ntt(&tmp3);
    poly_uniform(&tmp, rho, (i << 8) + 0);
    poly_pointwise_montgomery(&tmp2, &tmp, &tmp3);   // j=0：直接寫進 t[i]
    for(j = 1; j < L; ++j) {
      poly_uniform(&tmp, rho, (i << 8) + j);                   // 蓋掉上一個 a

      polyeta_unpack(&tmp3, sk + 2*SEEDBYTES + TRBYTES + j*POLYETA_PACKEDBYTES);
      poly_ntt(&tmp3);
      poly_pointwise_montgomery(&tmp, &tmp, &tmp3);         // 原地：a = a∘v[j]（poly.S 先 ldm 再 stm，安全）
      poly_add(&tmp2, &tmp2, &tmp);                  // t[i] += a；5 項 < 5q，後面的 reduce 照舊
    }
    poly_reduce(&tmp2);
    poly_invntt_tomont(&tmp2);

    /* Add error vector s2 */
    poly_uniform_eta(&tmp, rhoprime, L + i);
    polyeta_pack(sk + 2*SEEDBYTES + TRBYTES + L*POLYETA_PACKEDBYTES + i*POLYETA_PACKEDBYTES, &tmp);
    poly_add(&tmp2, &tmp2, &tmp);

    /* Extract t1 and write public key */
    poly_caddq(&tmp2);

    poly_power2round(&tmp2, &tmp, &tmp2);
    polyt1_pack(pk + SEEDBYTES + i*POLYT1_PACKEDBYTES, &tmp2);
    polyt0_pack(sk + 2*SEEDBYTES + TRBYTES + L*POLYETA_PACKEDBYTES + K*POLYETA_PACKEDBYTES + i*POLYT0_PACKEDBYTES, &tmp);
  }

  shake256(tr, TRBYTES, pk, CRYPTO_PUBLICKEYBYTES);
  
  for(i = 0; i < SEEDBYTES; ++i)
    sk[i] = rho[i];
  sk += SEEDBYTES;

  for(i = 0; i < SEEDBYTES; ++i)
    sk[i] = key[i];
  sk += SEEDBYTES;

  for(i = 0; i < TRBYTES; ++i)
    sk[i] = tr[i];

  return 0;
}

/*************************************************
* Name:        crypto_sign_keypair
*
* Description: Generates public and private key.
*
* Arguments:   - uint8_t *pk: pointer to output public key (allocated
*                             array of CRYPTO_PUBLICKEYBYTES bytes)
*              - uint8_t *sk: pointer to output private key (allocated
*                             array of CRYPTO_SECRETKEYBYTES bytes)
*
* Returns 0 (success)
**************************************************/
int crypto_sign_keypair(uint8_t *pk, uint8_t *sk) {
  uint8_t seed[SEEDBYTES];

  /* Get randomness for seed */
  randombytes(seed, SEEDBYTES);

  return crypto_sign_keypair_internal(pk, sk, seed);
}

/* 2.8：把 h（每個係數 0 或 1）裡 1 的位置依序寫進 hint[n..]，回傳新的 n。
 * 原本是 if(h[i]) hint[n++] = i：分支依 h，位址依 n，兩個都跟秘密有關（被拒的那輪不公開）。
 * 這裡每個 i 都把 hint[0..OMEGA) 整個掃一遍，只在 k == n 而且 h[i] == 1 的位置用 mask 寫入，
 * 迴圈次數和位址都跟秘密無關。呼叫前已經確定 n + (h 裡 1 的個數) ≤ OMEGA。 */
static inline uint32_t ct_barrier(uint32_t x) { __asm__ volatile("" : "+r"(x)); return x; }   /* 見 rounding.c */

static unsigned int __attribute__((noinline)) hint_write_ct(uint8_t *hint, unsigned int n, const poly *h)
{
  unsigned int i, k;
  uint32_t b, d, m;

  for(i = 0; i < N; ++i) {
    b = (uint32_t)h->coeffs[i];
    for(k = 0; k < OMEGA; ++k) {
      d = k ^ n;
      m = (uint32_t)((int32_t)ct_barrier(~(d | (0u - d))) >> 31) & (0u - b);   /* k == n 且 b == 1 時全 1 */
      hint[k] ^= (hint[k] ^ (uint8_t)i) & (uint8_t)m;
    }
    n += b;
  }
  return n;
}

/*************************************************
* Name:        crypto_sign_signature_internal
*
* Description: Computes signature. Internal API.
*
* Arguments:   - uint8_t *sig:   pointer to output signature (of length CRYPTO_BYTES)
*              - size_t *siglen: pointer to output length of signature
*              - uint8_t *m:     pointer to message to be signed
*              - size_t mlen:    length of message
*              - uint8_t *pre:   pointer to prefix string
*              - size_t prelen:  length of prefix string
*              - uint8_t *rnd:   pointer to random seed
*              - uint8_t *sk:    pointer to bit-packed secret key
*
* Returns 0 (success)
**************************************************/
int crypto_sign_signature_internal(uint8_t *sig,
                                   size_t *siglen,
                                   const uint8_t *m,
                                   size_t mlen,
                                   const uint8_t *pre,
                                   size_t prelen,
                                   const uint8_t rnd[RNDBYTES],
                                   const uint8_t *sk)
{
  unsigned int n;
  int i;
  uint8_t seedbuf[2*CRHBYTES];
  const uint8_t *rho, *tr, *key;
  uint8_t *mu, *rhoprime;
  uint16_t nonce = -1;   // 0xFFFF，rej 一進來 ++ 就變成 0
  poly cp, tmp, tmp2, wi;   // wi：w 的一列（第一階段最後算第 0 列、留到 hint 迴圈用）
  uint8_t *hint;
  unsigned int j, jj;
  keccak_state state;

  mu = seedbuf;
  rhoprime = mu + CRHBYTES;

  rho = sk;
  key = sk + SEEDBYTES;
  tr = sk + 2 * SEEDBYTES;

  /* Compute mu = CRH(tr, pre, msg) */
  shake256_init(&state);
  shake256_absorb(&state, tr, TRBYTES);
  shake256_absorb(&state, pre, prelen);
  shake256_absorb(&state, m, mlen);
  shake256_finalize(&state);
  shake256_squeeze(mu, CRHBYTES, &state);

  /* Compute rhoprime = CRH(key, rnd, mu) */
  shake256_init(&state);
  shake256_absorb(&state, key, SEEDBYTES);
  shake256_absorb(&state, rnd, RNDBYTES);
  shake256_absorb(&state, mu, CRHBYTES);
  shake256_finalize(&state);
  shake256_squeeze(rhoprime, CRHBYTES, &state);

rej:
  /* w = A·y 一列一列算：每列重新產生 y[0..L-1]，算完就 decompose、w1 pack 進 sig */
  /* 順序是 1, 2, …, K-1, 0：最後算第 0 列，wi 留著給 hint 迴圈的 j = 0 用，不用重算 */
  nonce ++;
  for(jj = 0; jj < K; jj++) {
    j = (jj + 1) % K;
    for(i = 0; i < L; i++) {
      poly_uniform_gamma1(&tmp, rhoprime, L*nonce + i);
      poly_ntt(&tmp);
      poly_uniform(&tmp2, rho, (j << 8) + i);
      if (i == 0){
        poly_pointwise_montgomery(&wi, &tmp2, &tmp);
      }else{ 
        poly_pointwise_montgomery(&tmp2, &tmp2, &tmp);  
        poly_add(&wi, &wi, &tmp2); 
      }   // 同 S2
    }

    poly_reduce(&wi);
    poly_invntt_tomont(&wi);
    poly_caddq(&wi);
    poly_decompose(&tmp, &cp, &wi);
    polyw1_pack(sig + j*POLYW1_PACKEDBYTES, &tmp);
  }

  shake256_init(&state);
  shake256_absorb(&state, mu, CRHBYTES);
  shake256_absorb(&state, sig, K*POLYW1_PACKEDBYTES);
  shake256_finalize(&state);
  shake256_squeeze(sig, CTILDEBYTES, &state);
  poly_challenge(&cp, sig);
  poly_ntt(&cp);

  /* Compute z, reject if it reveals secret */
  for(i = 0; i < L; i++) {
    polyeta_unpack(&tmp2, sk + 2 * SEEDBYTES + TRBYTES + i*POLYETA_PACKEDBYTES);
    poly_ntt(&tmp2);
    poly_pointwise_montgomery(&tmp2, &cp, &tmp2); 

    poly_invntt_tomont(&tmp2);
    poly_uniform_gamma1(&tmp, rhoprime, L*nonce + i);
    poly_add(&tmp2, &tmp, &tmp2);
    poly_reduce(&tmp2);

    if(poly_chknorm(&tmp2, GAMMA1 - BETA))
      goto rej;
    polyz_pack(sig + CTILDEBYTES + i*POLYZ_PACKEDBYTES, &tmp2);
  }

  /* Check that subtracting cs2 does not change high bits of w and low bits
   * do not reveal secret information */
  /* Compute hints for w1 */
  hint = sig + CTILDEBYTES + L*POLYZ_PACKEDBYTES;
  for(j = 0; j < OMEGA + K; ++j)
    hint[j] = 0;

  n = 0;
  for(j = 0; j < K; j++) {
    /* j = 0：wi 還是第一階段最後算的第 0 列，直接用。
     * 其他列重算（同一個 nonce，跟第一階段逐 bit 相同）；cp 是 ĉ，只能借 tmp、tmp2 */
    if(j != 0) {
      for(i = 0; i < L; i++) {
        poly_uniform_gamma1(&tmp, rhoprime, L*nonce + i);
        poly_ntt(&tmp);
        poly_uniform(&tmp2, rho, (j << 8) + i);
        if (i == 0){
          poly_pointwise_montgomery(&wi, &tmp2, &tmp);
        }else{ 
          poly_pointwise_montgomery(&tmp2, &tmp2, &tmp);  
          poly_add(&wi, &wi, &tmp2); 
        }   // 同 S2
      }

      poly_reduce(&wi);
      poly_invntt_tomont(&wi);
      poly_caddq(&wi);
    }

    /* w1 放 tmp、w0 放 wi；tmp2 = c*s2[j]，w0 -= tmp2 */
    poly_decompose(&tmp, &wi, &wi);
    polyeta_unpack(&tmp2, sk + 2 * SEEDBYTES + TRBYTES + L*POLYETA_PACKEDBYTES + j*POLYETA_PACKEDBYTES);
    poly_ntt(&tmp2);
    poly_pointwise_montgomery(&tmp2, &cp, &tmp2);
    poly_invntt_tomont(&tmp2);
    poly_sub(&wi, &wi, &tmp2);
    poly_reduce(&wi);
    if(poly_chknorm(&wi, GAMMA2 - BETA))
      goto rej;

    /* tmp2 = c*t0[j] */
    polyt0_unpack(&tmp2, sk + 2 * SEEDBYTES + TRBYTES + L*POLYETA_PACKEDBYTES + K*POLYETA_PACKEDBYTES + j*POLYT0_PACKEDBYTES);
    poly_ntt(&tmp2);
    poly_pointwise_montgomery(&tmp2, &cp, &tmp2);
    poly_invntt_tomont(&tmp2);
    poly_reduce(&tmp2);
    if(poly_chknorm(&tmp2, GAMMA2))
      goto rej;

    /* hint：tmp2 變成 0/1，1 的位置寫進 sig */
    poly_add(&wi, &wi, &tmp2);
    if(n + poly_make_hint(&tmp2, &wi, &tmp) > OMEGA)
      goto rej;
      
    n = hint_write_ct(hint, n, &tmp2);   // 2.8：無分支、位址不依秘密
    hint[OMEGA + j] = n;
  }

  /* Write signature：c~ 已經在 sig[0..CTILDEBYTES)，h 也寫好了，只剩 z */
  *siglen = CRYPTO_BYTES;
  return 0;
}

/*************************************************
* Name:        crypto_sign_signature
*
* Description: Computes signature.
*
* Arguments:   - uint8_t *sig:   pointer to output signature (of length CRYPTO_BYTES)
*              - size_t *siglen: pointer to output length of signature
*              - uint8_t *m:     pointer to message to be signed
*              - size_t mlen:    length of message
*              - uint8_t *ctx:   pointer to contex string
*              - size_t ctxlen:  length of contex string
*              - uint8_t *sk:    pointer to bit-packed secret key
*
* Returns 0 (success) or -1 (context string too long)
**************************************************/
int crypto_sign_signature(uint8_t *sig,
                          size_t *siglen,
                          const uint8_t *m,
                          size_t mlen,
                          const uint8_t *ctx,
                          size_t ctxlen,
                          const uint8_t *sk)
{
  size_t i;
  uint8_t pre[257];
  uint8_t rnd[RNDBYTES];

  if(ctxlen > 255)
    return -1;

  /* Prepare pre = (0, ctxlen, ctx) */
  pre[0] = 0;
  pre[1] = ctxlen;
  for(i = 0; i < ctxlen; i++)
    pre[2 + i] = ctx[i];

#ifdef DILITHIUM_RANDOMIZED_SIGNING
  randombytes(rnd, RNDBYTES);
#else
  for(i=0;i<RNDBYTES;i++)
    rnd[i] = 0;
#endif

  crypto_sign_signature_internal(sig,siglen,m,mlen,pre,2+ctxlen,rnd,sk);
  return 0;
}

/*************************************************
* Name:        crypto_sign
*
* Description: Compute signed message.
*
* Arguments:   - uint8_t *sm: pointer to output signed message (allocated
*                             array with CRYPTO_BYTES + mlen bytes),
*                             can be equal to m
*              - size_t *smlen: pointer to output length of signed
*                               message
*              - const uint8_t *m: pointer to message to be signed
*              - size_t mlen: length of message
*              - const uint8_t *ctx: pointer to context string
*              - size_t ctxlen: length of context string
*              - const uint8_t *sk: pointer to bit-packed secret key
*
* Returns 0 (success) or -1 (context string too long)
**************************************************/
int crypto_sign(uint8_t *sm,
                size_t *smlen,
                const uint8_t *m,
                size_t mlen,
                const uint8_t *ctx,
                size_t ctxlen,
                const uint8_t *sk)
{
  int ret;
  size_t i;

  for(i = 0; i < mlen; ++i)
    sm[CRYPTO_BYTES + mlen - 1 - i] = m[mlen - 1 - i];
  ret = crypto_sign_signature(sm, smlen, sm + CRYPTO_BYTES, mlen, ctx, ctxlen, sk);
  *smlen += mlen;
  return ret;
}

/*************************************************
* Name:        crypto_sign_verify_internal
*
* Description: Verifies signature. Internal API.
*
* Arguments:   - uint8_t *m: pointer to input signature
*              - size_t siglen: length of signature
*              - const uint8_t *m: pointer to message
*              - size_t mlen: length of message
*              - const uint8_t *pre: pointer to prefix string
*              - size_t prelen: length of prefix string
*              - const uint8_t *pk: pointer to bit-packed public key
*
* Returns 0 if signature could be verified correctly and -1 otherwise
**************************************************/
int crypto_sign_verify_internal(const uint8_t *sig,
                                size_t siglen,
                                const uint8_t *m,
                                size_t mlen,
                                const uint8_t *pre,
                                size_t prelen,
                                const uint8_t *pk)
{
  unsigned int i, j, k;
  uint8_t rho[SEEDBYTES];
  uint8_t mu[CRHBYTES];
  uint8_t c[CTILDEBYTES];
  uint8_t c2[CTILDEBYTES];
  poly cp, tmp, acc, tmp2;
  keccak_state state;

  if(siglen != CRYPTO_BYTES)
    return -1;

  for(i = 0; i < SEEDBYTES; ++i)
    rho[i] = pk[i];

  for(i = 0; i < CTILDEBYTES; ++i)
    c[i] = sig[i];
  sig += CTILDEBYTES;

  sig += L*POLYZ_PACKEDBYTES;

  /* Decode h */
  k = 0;
  for(i = 0; i < K; ++i) {
    if(sig[OMEGA + i] < k || sig[OMEGA + i] > OMEGA)
      return -1;

    for(j = k; j < sig[OMEGA + i]; ++j) {
      /* Coefficients are ordered for strong unforgeability */
      if(j > k && sig[j] <= sig[j-1]) return -1;
    }

    k = sig[OMEGA + i];
  }

  /* Extra indices are zero for strong unforgeability */
  for(j = k; j < OMEGA; ++j)
    if(sig[j])
      return -1;

      
      
  for(i = 0; i < L; ++i){
    polyz_unpack(&tmp2, sig + i*POLYZ_PACKEDBYTES - L*POLYZ_PACKEDBYTES);
    if(poly_chknorm(&tmp2, GAMMA1 - BETA))
      return -1;
  }
  /* Compute CRH(H(rho, t1), pre, msg) */
  shake256(mu, TRBYTES, pk, CRYPTO_PUBLICKEYBYTES);
  shake256_init(&state);
  shake256_absorb(&state, mu, TRBYTES);
  shake256_absorb(&state, pre, prelen);
  shake256_absorb(&state, m, mlen);
  shake256_finalize(&state);
  shake256_squeeze(mu, CRHBYTES, &state);

  /* Matrix-vector multiplication; compute Az - c2^dt1 */
  poly_challenge(&cp, c);

  poly_ntt(&cp);

  k = 0;
  shake256_init(&state);
  shake256_absorb(&state, mu, CRHBYTES);
  for(i = 0; i < K; i++) {
    poly_uniform(&tmp, rho, (i << 8) + 0);
    polyz_unpack(&tmp2, sig - L*POLYZ_PACKEDBYTES);
    poly_ntt(&tmp2);

    poly_pointwise_montgomery(&acc, &tmp, &tmp2);   // j=0：直接寫進 acc
    for(j = 1; j < L; ++j) {
      poly_uniform(&tmp, rho, (i << 8) + j);  
      polyz_unpack(&tmp2, sig + j*POLYZ_PACKEDBYTES - L*POLYZ_PACKEDBYTES);
      poly_ntt(&tmp2);                 // 蓋掉上一個 a
      poly_pointwise_montgomery(&tmp, &tmp, &tmp2);       // 原地：a = a∘z[j]（poly.S 先 ldm 再 stm，安全）
      poly_add(&acc, &acc, &tmp);                  // acc += a；5 項 < 5q，後面的 reduce 照舊
    }

    polyt1_unpack(&tmp, pk + SEEDBYTES + i*POLYT1_PACKEDBYTES);
    poly_shiftl(&tmp);  
    poly_ntt(&tmp);  
    poly_pointwise_montgomery(&tmp, &cp, &tmp);
    poly_sub(&acc, &acc, &tmp);

    poly_reduce(&acc);
    poly_invntt_tomont(&acc);

    /* Reconstruct w1 */
    poly_caddq(&acc);

    for(j = 0; j < N; ++j)
      tmp.coeffs[j] = 0;

    for(j = k; j < sig[OMEGA + i]; ++j) {
      tmp.coeffs[sig[j]] = 1;
    }
    k = sig[OMEGA + i];

    poly_use_hint(&acc, &acc, &tmp);
    polyw1_pack((uint8_t *)tmp.coeffs, &acc);   // hint 用完了，tmp 借來放 pack 好的 128 B
    shake256_absorb(&state, (uint8_t *)tmp.coeffs, POLYW1_PACKEDBYTES);
  }

  /* Call random oracle and verify challenge */
  shake256_finalize(&state);
  shake256_squeeze(c2, CTILDEBYTES, &state);
  for(i = 0; i < CTILDEBYTES; ++i)
    if(c[i] != c2[i])
      return -1;

  return 0;
}

/*************************************************
* Name:        crypto_sign_verify
*
* Description: Verifies signature.
*
* Arguments:   - uint8_t *m: pointer to input signature
*              - size_t siglen: length of signature
*              - const uint8_t *m: pointer to message
*              - size_t mlen: length of message
*              - const uint8_t *ctx: pointer to context string
*              - size_t ctxlen: length of context string
*              - const uint8_t *pk: pointer to bit-packed public key
*
* Returns 0 if signature could be verified correctly and -1 otherwise
**************************************************/
int crypto_sign_verify(const uint8_t *sig,
                       size_t siglen,
                       const uint8_t *m,
                       size_t mlen,
                       const uint8_t *ctx,
                       size_t ctxlen,
                       const uint8_t *pk)
{
  size_t i;
  uint8_t pre[257];

  if(ctxlen > 255)
    return -1;

  pre[0] = 0;
  pre[1] = ctxlen;
  for(i = 0; i < ctxlen; i++)
    pre[2 + i] = ctx[i];

  return crypto_sign_verify_internal(sig,siglen,m,mlen,pre,2+ctxlen,pk);
}

/*************************************************
* Name:        crypto_sign_open
*
* Description: Verify signed message.
*
* Arguments:   - uint8_t *m: pointer to output message (allocated
*                            array with smlen bytes), can be equal to sm
*              - size_t *mlen: pointer to output length of message
*              - const uint8_t *sm: pointer to signed message
*              - size_t smlen: length of signed message
*              - const uint8_t *ctx: pointer to context tring
*              - size_t ctxlen: length of context string
*              - const uint8_t *pk: pointer to bit-packed public key
*
* Returns 0 if signed message could be verified correctly and -1 otherwise
**************************************************/
int crypto_sign_open(uint8_t *m,
                     size_t *mlen,
                     const uint8_t *sm,
                     size_t smlen,
                     const uint8_t *ctx,
                     size_t ctxlen,
                     const uint8_t *pk)
{
  size_t i;

  if(smlen < CRYPTO_BYTES)
    goto badsig;

  *mlen = smlen - CRYPTO_BYTES;
  if(crypto_sign_verify(sm, CRYPTO_BYTES, sm + CRYPTO_BYTES, *mlen, ctx, ctxlen, pk))
    goto badsig;
  else {
    /* All good, copy msg, return 0 */
    for(i = 0; i < *mlen; ++i)
      m[i] = sm[CRYPTO_BYTES + i];
    return 0;
  }

badsig:
  /* Signature verification failed */
  *mlen = 0;
  for(i = 0; i < smlen; ++i)
    m[i] = 0;

  return -1;
}
