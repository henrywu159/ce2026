#include "group.h"
#include "smult.h"

/* ---- Shared: signed radix-16 recoding ---- */

static void recode16(signed char e[64], const unsigned char t[32]){
  int i, carry = 0;
  for(i = 0; i < 32; i++){
    e[2*i]   = t[i] & 15;
    e[2*i+1] = t[i] >> 4;
  }
      
  for(i = 0; i < 63; i++){
    e[i] += carry;
    carry = (e[i] + 8) >> 4;
    e[i] -= carry << 4;
  }
  e[63] += carry;
}

/* ---- Variable base: crypto_scalarmult ---- */

static void select_cached(group_ge_cached *r, const group_ge_cached table[8], signed char d){
  uint32_t neg = (uint32_t)d >> 31;
  uint32_t a = (d ^ -neg) + neg;

  group_ge_setzero_cached(r);
  for(int i = 1; i <= 8; i++){
      uint32_t eq = ((a ^ i) - 1) >> 31;
      group_ge_cmov_cached(r, &table[i-1], eq);
  }

  group_ge_cached m;
  group_ge_neg_cached(&m, r);
  group_ge_cmov_cached(r, &m, neg);
}

int crypto_scalarmult(unsigned char *ss, const unsigned char *sk, const unsigned char *pk)
{
  group_ge p;
  unsigned char t[32];
  int i;

  for(i=0;i<32;i++) {
    t[i] = sk[i];
  }

  t[0] &= 248;
  t[31] &= 127;
  t[31] |= 64;

  if(group_ge_unpack(&p, pk)) return -1;

  signed char e[64];
  recode16(e, t);

  group_ge_cached table[8];
  group_ge_to_cached(&table[0], &p);
  group_ge q = p;
  for(i = 1; i < 8; i++){
    group_ge_add_cached(&q, &q, &table[0]);
    group_ge_to_cached(&table[i], &q);
  }

  group_ge r;
  group_ge_cached c;
  group_ge_setzero(&r);
  select_cached(&c, table, e[63]);
  group_ge_add_cached_p2(&r, &r, &c);
  for(i = 62; i >= 1; i--){
    group_ge_double_p2(&r, &r);
    group_ge_double_p2(&r, &r);
    group_ge_double_p2(&r, &r);
    group_ge_double(&r, &r);

    select_cached(&c, table, e[i]);
    group_ge_add_cached_p2(&r, &r, &c);
  }
  group_ge_double_p2(&r, &r);
  group_ge_double_p2(&r, &r);
  group_ge_double_p2(&r, &r);
  group_ge_double(&r, &r);

  select_cached(&c, table, e[0]);
  group_ge_add_cached(&r, &r, &c);

  group_ge_pack(ss, &r);
  return 0;
}

/* ---- Fixed base: crypto_scalarmult_base ---- */

static void select_special(group_ge_special *r, const group_ge_special table[8], signed char d){
  uint32_t neg = (uint32_t)d >> 31;
  uint32_t a = (d ^ -neg) + neg;

  group_ge_setzero_special(r);
  for(int i = 1; i <= 8; i++){
      uint32_t eq = ((a ^ i) - 1) >> 31;
      group_ge_cmov_special(r, &table[i-1], eq);
  }

  group_ge_special m;
  group_ge_neg_special(&m, r);
  group_ge_cmov_special(r, &m, neg);
}

int crypto_scalarmult_base(unsigned char *pk, const unsigned char *sk)
{
  unsigned char t[32];
  int i;

  for(i=0;i<32;i++) {
    t[i] = sk[i];
  }

  t[0] &= 248;
  t[31] &= 127;
  t[31] |= 64;

  signed char e[64];
  recode16(e, t);

  group_ge R;
  group_ge_setzero(&R);
  for(i = 0; i < 64; i++){
    group_ge_special Q;
    select_special(&Q, group_ge_base_table16[i], e[i]);

    group_ge_add_special(&R, &R, &Q);
  }

  group_ge_pack(pk, &R);
  return 0;
}

