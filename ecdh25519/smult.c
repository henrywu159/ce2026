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

/* smult_asm.S: r = table[|d|-1] (negated if d < 0), neutral if d == 0; constant time. */
void select_proj_niels(group_ge_proj_niels *r, const group_ge_proj_niels table[8], signed char d);
_Static_assert(sizeof(group_ge_proj_niels) == 128 && sizeof(group_ge_affine_niels) == 96,
               "smult_asm.S hard-codes the entry sizes");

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

  group_ge_proj_niels table[8];
  group_ge_to_proj_niels(&table[0], &p);
  group_ge q = p;
  for(i = 1; i < 8; i++){
    group_ge_add_proj_niels(&q, &q, &table[0]);
    group_ge_to_proj_niels(&table[i], &q);
  }

  group_ge r;
  group_ge_proj_niels c;
  group_ge_setzero(&r);
  select_proj_niels(&c, table, e[63]);
  group_ge_add_proj_niels_p2(&r, &r, &c);
  for(i = 62; i >= 1; i--){
    group_ge_double_p2(&r, &r);
    group_ge_double_p2(&r, &r);
    group_ge_double_p2(&r, &r);
    group_ge_double(&r, &r);

    select_proj_niels(&c, table, e[i]);
    group_ge_add_proj_niels_p2(&r, &r, &c);
  }
  group_ge_double_p2(&r, &r);
  group_ge_double_p2(&r, &r);
  group_ge_double_p2(&r, &r);
  group_ge_double(&r, &r);

  select_proj_niels(&c, table, e[0]);
  group_ge_add_proj_niels(&r, &r, &c);

  group_ge_pack(ss, &r);
  return 0;
}

/* ---- Fixed base: crypto_scalarmult_base ---- */

/* smult_asm.S */
void select_affine_niels(group_ge_affine_niels *r, const group_ge_affine_niels table[8], signed char d);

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
    group_ge_affine_niels Q;
    select_affine_niels(&Q, group_ge_base_table16[i], e[i]);

    group_ge_add_affine_niels(&R, &R, &Q);
  }

  group_ge_pack(pk, &R);
  return 0;
}

