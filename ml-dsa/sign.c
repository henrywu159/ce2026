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
  // polyvecl mat[K];
  polyvecl s1;
  polyveck t1;
  poly tmp;
  unsigned int i;


  /* Use provided seed instead of random bytes */
  memcpy(seedbuf, seed, SEEDBYTES);
  seedbuf[SEEDBYTES+0] = K;
  seedbuf[SEEDBYTES+1] = L;
  shake256(seedbuf, 2*SEEDBYTES + CRHBYTES, seedbuf, SEEDBYTES+2);
  rho = seedbuf;
  rhoprime = rho + SEEDBYTES;
  key = rhoprime + CRHBYTES;

  /* Sample short vectors s1 and s2 */
  polyvecl_uniform_eta(&s1, rhoprime, 0);

  for(i = 0; i < L; i++){
    polyeta_pack(sk + 2*SEEDBYTES + TRBYTES + i*POLYETA_PACKEDBYTES, &s1.vec[i]);
  }

  /* Matrix-vector multiplication */
  polyvecl_ntt(&s1);
  polyvec_matrix_pointwise_rho(&t1, rho, &s1);
  polyveck_reduce(&t1);
  polyveck_invntt_tomont(&t1);

  /* Add error vector s2 */
  // polyveck_add(&t1, &t1, &s2);

  for(i = 0; i < K; i++){
    poly_uniform_eta(&tmp, rhoprime, L + i);
    polyeta_pack(sk + 2*SEEDBYTES + TRBYTES + L*POLYETA_PACKEDBYTES + i*POLYETA_PACKEDBYTES, &tmp);
    poly_add(&t1.vec[i], &t1.vec[i], &tmp);
  }

  /* Extract t1 and write public key */
  polyveck_caddq(&t1);
  // polyveck_power2round(&t1, &t0, &t1);
  // pack_pk(pk, rho, &t1);
  for(i = 0; i < SEEDBYTES; ++i)
    pk[i] = rho[i];

  for(i = 0; i < K; ++i){
    poly_power2round(&t1.vec[i], &tmp, &t1.vec[i]);
    polyt1_pack(pk + SEEDBYTES + i*POLYT1_PACKEDBYTES, &t1.vec[i]);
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
  uint16_t nonce = 0;
  // polyvecl mat[K], s1, y, z;
  polyvecl y;
  polyveck w;
  poly cp, tmp;
  uint8_t *hint;
  unsigned int j;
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

  /* Expand matrix and transform vectors */
  // polyvecl_ntt(&s1);
  // polyveck_ntt(&s2);
  // polyveck_ntt(&t0);

rej:
  /* Sample intermediate vector y */
  // polyvecl_uniform_gamma1(&y, rhoprime, nonce++);

  /* Matrix-vector multiplication */
  // z = y;
  // polyvecl_ntt(&z);
  // polyvec_matrix_pointwise_rho(&w1, rho, &z);

  for(i = 0; i < L; i++) {
    poly_uniform_gamma1(&y.vec[i], rhoprime, L*nonce + i);
    tmp = y.vec[i];
    poly_ntt(&tmp);
    for(j = 0; j < K; j++) {
      poly a;
      poly_uniform(&a, rho, (j << 8) + i);
      if (i == 0){
        poly_pointwise_montgomery(&w.vec[j], &a, &tmp);
      }else{ 
        poly_pointwise_montgomery(&a, &a, &tmp);  
        poly_add(&w.vec[j], &w.vec[j], &a); 
      }   // 同 S2
    }
  }
  nonce ++;
  polyveck_reduce(&w);
  polyveck_invntt_tomont(&w);

  /* Decompose w and call the random oracle */
  polyveck_caddq(&w);
  for(i = 0; i < K; i++) {
    poly_decompose(&tmp, &cp, &w.vec[i]);
    polyw1_pack(sig + i*POLYW1_PACKEDBYTES, &tmp);
  }

  shake256_init(&state);
  shake256_absorb(&state, mu, CRHBYTES);
  shake256_absorb(&state, sig, K*POLYW1_PACKEDBYTES);
  shake256_finalize(&state);
  shake256_squeeze(sig, CTILDEBYTES, &state);
  poly_challenge(&cp, sig);
  poly_ntt(&cp);

  /* Compute z, reject if it reveals secret */
  // polyvecl_pointwise_poly_montgomery(&z, &cp, &s1);
  // for(i = 0; i < L; i++){
  //   polyeta_unpack(&z.vec[i], sk + 2 * SEEDBYTES + TRBYTES + i*POLYETA_PACKEDBYTES);
  //   poly_ntt(&z.vec[i]);
  //   poly_pointwise_montgomery(&z.vec[i], &cp, &z.vec[i]);
  // }
  // polyvecl_invntt_tomont(&z);
  // polyvecl_add(&z, &z, &y);
  // polyvecl_reduce(&z);
  // if(polyvecl_chknorm(&z, GAMMA1 - BETA))
  //   goto rej;

  for(i = 0; i < L; i++) {
    polyeta_unpack(&tmp, sk + 2 * SEEDBYTES + TRBYTES + i*POLYETA_PACKEDBYTES);
    poly_ntt(&tmp);
    poly_pointwise_montgomery(&tmp, &cp, &tmp); 

    poly_invntt_tomont(&tmp);
    poly_add(&tmp, &y.vec[i], &tmp);
    poly_reduce(&tmp);

    if(poly_chknorm(&tmp, GAMMA1 - BETA))
      goto rej;
    polyz_pack(sig + CTILDEBYTES + i*POLYZ_PACKEDBYTES, &tmp);
  }

  /* Check that subtracting cs2 does not change high bits of w and low bits
   * do not reveal secret information */
  // polyveck_pointwise_poly_montgomery(&h, &cp, &s2);
  // for(i = 0; i < K; i++){
  //   polyeta_unpack(&h.vec[i], sk + 2 * SEEDBYTES + TRBYTES + L*POLYETA_PACKEDBYTES + i*POLYETA_PACKEDBYTES);
  //   poly_ntt(&h.vec[i]);
  //   poly_pointwise_montgomery(&h.vec[i], &cp, &h.vec[i]);
  // }
  // polyveck_invntt_tomont(&h);
  // polyveck_sub(&w0, &w0, &h);
  // polyveck_reduce(&w0);
  // if(polyveck_chknorm(&w0, GAMMA2 - BETA))
  //   goto rej;

  /* Compute hints for w1 */
  // polyveck_pointwise_poly_montgomery(&h, &cp, &t0);
  // for(i = 0; i < K; i++){
  //   polyt0_unpack(&h.vec[i], sk + 2 * SEEDBYTES + TRBYTES + L*POLYETA_PACKEDBYTES + K*POLYETA_PACKEDBYTES + i*POLYT0_PACKEDBYTES);
  //   poly_ntt(&h.vec[i]);
  //   poly_pointwise_montgomery(&h.vec[i], &cp, &h.vec[i]);
  // }
  // polyveck_invntt_tomont(&h);
  // polyveck_reduce(&h);
  // if(polyveck_chknorm(&h, GAMMA2))
  //   goto rej;

  // polyveck_add(&w0, &w0, &h);
  // n = polyveck_make_hint(&h, &w0, &w1);
  // if(n > OMEGA)
  //   goto rej;

  hint = sig + CTILDEBYTES + L*POLYZ_PACKEDBYTES;
  for(j = 0; j < OMEGA + K; ++j)
    hint[j] = 0;

  poly *w1i = &y.vec[0];
  n = 0;
  for(i = 0; i < K; i++) {
    /* tmp = c*s2[i]；w0[i] -= tmp */
    poly_decompose(w1i, &w.vec[i], &w.vec[i]);
    polyeta_unpack(&tmp, sk + 2 * SEEDBYTES + TRBYTES + L*POLYETA_PACKEDBYTES + i*POLYETA_PACKEDBYTES);
    poly_ntt(&tmp);
    poly_pointwise_montgomery(&tmp, &cp, &tmp);
    poly_invntt_tomont(&tmp);
    poly_sub(&w.vec[i], &w.vec[i], &tmp);
    poly_reduce(&w.vec[i]);
    if(poly_chknorm(&w.vec[i], GAMMA2 - BETA))
      goto rej;

    /* tmp = c*t0[i] */
    polyt0_unpack(&tmp, sk + 2 * SEEDBYTES + TRBYTES + L*POLYETA_PACKEDBYTES + K*POLYETA_PACKEDBYTES + i*POLYT0_PACKEDBYTES);
    poly_ntt(&tmp);
    poly_pointwise_montgomery(&tmp, &cp, &tmp);
    poly_invntt_tomont(&tmp);
    poly_reduce(&tmp);
    if(poly_chknorm(&tmp, GAMMA2))
      goto rej;

    /* hint：tmp 變成 0/1，1 的位置寫進 sig */
    poly_add(&w.vec[i], &w.vec[i], &tmp);
    if(n + poly_make_hint(&tmp, &w.vec[i], w1i) > OMEGA)
      goto rej;
      
    for(j = 0; j < N; ++j)
      if(tmp.coeffs[j] != 0)
        hint[n++] = j;
    hint[OMEGA + i] = n;
  }

  /* Write signature：c~ 已經在 sig[0..CTILDEBYTES)，h 也寫好了，只剩 z */
  // pack_sig(sig, sig, &z, &h);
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
  uint8_t buf[K*POLYW1_PACKEDBYTES];
  uint8_t rho[SEEDBYTES];
  uint8_t mu[CRHBYTES];
  uint8_t c[CTILDEBYTES];
  uint8_t c2[CTILDEBYTES];
  poly cp, tmp, acc;
  // polyvecl mat[K], z;
  polyvecl z;
  keccak_state state;

  if(siglen != CRYPTO_BYTES)
    return -1;

  for(i = 0; i < SEEDBYTES; ++i)
    rho[i] = pk[i];

  // if(unpack_sig(c, &z, &h, sig))
  //   return -1;

  for(i = 0; i < CTILDEBYTES; ++i)
    c[i] = sig[i];
  sig += CTILDEBYTES;

  for(i = 0; i < L; ++i)
    polyz_unpack(&z.vec[i], sig + i*POLYZ_PACKEDBYTES);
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

  if(polyvecl_chknorm(&z, GAMMA1 - BETA))
    return -1;
    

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

  polyvecl_ntt(&z);
  // polyvec_matrix_pointwise_rho(&w1, rho, &z);

  poly_ntt(&cp);
  // polyveck_shiftl(&t1);
  // polyveck_ntt(&t1);
  // polyveck_pointwise_poly_montgomery(&t1, &cp, &t1);

  // polyveck_sub(&w1, &w1, &t1);

  k = 0;
  for(i = 0; i < K; i++) {
    // polyvec_matrix_pointwise_rho(&w1, rho, &z)
    // poly a;                                        // a 借 tmp：tmp 要到 j 迴圈結束後才用
    poly_uniform(&tmp, rho, (i << 8) + 0);
    poly_pointwise_montgomery(&acc, &tmp, &z.vec[0]);   // j=0：直接寫進 acc
    for(j = 1; j < L; ++j) {
      poly_uniform(&tmp, rho, (i << 8) + j);                   // 蓋掉上一個 a
      poly_pointwise_montgomery(&tmp, &tmp, &z.vec[j]);       // 原地：a = a∘z[j]（poly.S 先 ldm 再 stm，安全）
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
    polyw1_pack(buf + i*POLYW1_PACKEDBYTES, &acc);
  }

  // polyveck_reduce(&w1);
  // polyveck_invntt_tomont(&w1);

  // /* Reconstruct w1 */
  // polyveck_caddq(&w1);
  // polyveck_use_hint(&w1, &w1, &h);
  // polyveck_pack_w1(buf, &w1);

  /* Call random oracle and verify challenge */
  shake256_init(&state);
  shake256_absorb(&state, mu, CRHBYTES);
  shake256_absorb(&state, buf, K*POLYW1_PACKEDBYTES);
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
