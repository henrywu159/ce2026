#include "group.h"
#include "smult.h"
#include "fe25519.h"

void ge_dbl4_asm(group_ge *r, const group_ge *p);
static const fe25519 ge25519_invd = {{0xcdc9f843, 0x25e0f276, 0x4279542e, 0x0b5dd698, 0xcdb9cf66, 0x2b162114, 0x14d5ce43, 0x40907ed2}};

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

/* select_asm.S: r = table[|d|-1] (negated if d < 0), neutral if d == 0; constant time. */
void select_proj_niels(group_ge_proj_niels *r, const group_ge_proj_niels table[8], signed char d);
_Static_assert(sizeof(group_ge_proj_niels) == 128 && sizeof(group_ge_affine_niels) == 96,
               "select_asm.S hard-codes the entry sizes");

int crypto_scalarmult(unsigned char *ss, const unsigned char *sk, const unsigned char *pk)
{
  group_ge p, p2, p3, p4, q;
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
  group_ge_double(&p2, &p);
  group_ge_double(&p4, &p2);
  group_ge_to_proj_niels(&table[0], &p);
  group_ge_to_proj_niels(&table[1], &p2);
  group_ge_add_proj_niels(&p3, &p2, &table[0]);
  group_ge_to_proj_niels(&table[2], &p3);
  group_ge_to_proj_niels(&table[3], &p4);
  group_ge_add_proj_niels(&q, &p4, &table[0]);
  group_ge_to_proj_niels(&table[4], &q);
  group_ge_add_proj_niels(&q, &p4, &table[1]);
  group_ge_to_proj_niels(&table[5], &q);
  group_ge_add_proj_niels(&q, &p4, &table[2]);
  group_ge_to_proj_niels(&table[6], &q);
  group_ge_add_proj_niels(&q, &p4, &table[3]);
  group_ge_to_proj_niels(&table[7], &q);

  group_ge r;
  group_ge_proj_niels c;
  select_proj_niels(&c, table, e[63]);
  fe25519_sub(&r.x, &c.x_plus_y, &c.y_minus_x);
  fe25519_add(&r.y, &c.x_plus_y, &c.y_minus_x);
  r.z = c.z;
  for(i = 62; i >= 1; i--){
    ge_dbl4_asm(&r, &r);

    select_proj_niels(&c, table, e[i]);
    group_ge_add_proj_niels_p2(&r, &r, &c);
  }
  ge_dbl4_asm(&r, &r);

  select_proj_niels(&c, table, e[0]);
  group_ge_add_proj_niels(&r, &r, &c);

  group_ge_pack(ss, &r);
  return 0;
}

/* ---- Fixed base: crypto_scalarmult_base ---- */

/* select_asm.S */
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
  group_ge_affine_niels Q;
  select_affine_niels(&Q, group_ge_base_table16[0], e[0]);
  fe25519_sub(&R.x, &Q.x_plus_y, &Q.y_minus_x);
  fe25519_add(&R.y, &Q.x_plus_y, &Q.y_minus_x);
  R.z = fe25519_two;
  fe25519_mul(&R.t, &Q.t2d, &ge25519_invd);
  for(i = 1; i < 64; i++){
    select_affine_niels(&Q, group_ge_base_table16[i], e[i]);

    group_ge_add_affine_niels(&R, &R, &Q);
  }

  group_ge_pack(pk, &R);
  return 0;
}

