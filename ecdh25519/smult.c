#include "group.h"
#include "smult.h"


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

  group_ge R0;
  group_ge_setzero(&R0);

  group_ge R1 = p;
  for(i = BITS-1; i >= 0; i--){
    unsigned char b = (t[i / 8] >> (i % 8)) & 1;
    group_ge_cswap(&R0, &R1, b);
    group_ge A, D;
    group_ge_add(&A, &R0, &R1);
    group_ge_double(&D, &R0);
    R0 = D;
    R1 = A;
    group_ge_cswap(&R0, &R1, b);
  }

  group_ge_pack(ss, &R0);
  return 0;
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

  group_ge R;
  group_ge_setzero(&R);
  for(i = 0; i < BITS; i++){
    group_ge_special Q;
    group_ge_setzero_special(&Q);

    unsigned char b = (t[i / 8] >> (i % 8)) & 1;
    group_ge_cmov_special(&Q, &group_ge_base_table[i], b);

    group_ge_add_special(&R, &R, &Q);
  }

  group_ge_pack(pk, &R);
  return 0;
}


