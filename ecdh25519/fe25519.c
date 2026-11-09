#include <stdio.h>
#include "fe25519.h"

const fe25519 fe25519_zero = {{0}};
const fe25519 fe25519_one  = {{1}};
const fe25519 fe25519_two  = {{2}};

/* sqrt(-1) */
const fe25519 fe25519_sqrtm1 = {{0x4a0ea0b0, 0xc4ee1b27, 0xad2fe478, 0x2f431806, 0x3dfbd7a7, 0x2b4d0099, 0x4fc1df0b, 0x2b832480}};

/* -sqrt(-1) */
const fe25519 fe25519_msqrtm1 = {{0xb5f15f3d, 0x3b11e4d8, 0x52d01b87, 0xd0bce7f9, 0xc2042858, 0xd4b2ff66, 0xb03e20f4, 0x547cdb7f}};

/* -1 */
const fe25519 fe25519_m1 = {{0xffffffec, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0x7fffffff}};



static uint32_t equal(uint32_t a,uint32_t b) /* 16-bit inputs */
{
  uint64_t x = a ^ b; /* 0: yes; 1..65535: no */
  x -= 1; /* 4294967295: yes; 0..65534: no */
  x >>= 63; /* 1: yes; 0: no */
  return x;
}

static uint32_t ge(uint32_t a,uint32_t b) /* 16-bit inputs */
{
  uint64_t x = (uint64_t)a - (uint64_t)b;
  x >>= 63;
  return x ^ 1;
}

static uint32_t times19(uint32_t a)
{
  return (a << 4) + (a << 1) + a;
}

// static uint32_t times38(uint32_t a)
// {
//   return (a << 5) + (a << 2) + (a << 1);
// }

static void reduce(fe25519 *r)
{
  int i,rep;

  for(rep=0;rep<2;rep++)
  {
    uint32_t c = times19(r->v[REGISTERS-1] >> 31);
    r->v[REGISTERS-1] &= UINT32_C(0x7fffffff);

    for(i=0;i<REGISTERS;i++)
    {
      uint64_t t = (uint64_t)r->v[i] + c;
      r->v[i] = (uint32_t)t;
      c = t >> 32;
    }
  }
}

/* Canonicalize an input below 2^255 by conditionally subtracting p. */
void fe25519_freeze(fe25519 *r)
{
  int i;
  uint32_t m = equal(r->v[REGISTERS-1], UINT32_C(0x7fffffff));
  for(i = REGISTERS-2; i > 0; i--)
    m &= equal(r->v[i],UINT32_C(0xffffffff));
  m &= ge(r->v[0],UINT32_C(0xffffffed));

  m = -m;

  r->v[REGISTERS-1] -= m & UINT32_C(0x7fffffff);
  for(i = REGISTERS-2; i > 0; i--)
    r->v[i] -= m&UINT32_C(0xffffffff);
  r->v[0] -= m&(UINT32_C(0xffffffed));
}

void fe25519_unpack(fe25519 *r, const unsigned char x[32])
{
  for(int i = 0; i < REGISTERS; i++) {
    r->v[i] = (uint32_t)x[4*i]
            | ((uint32_t)x[4*i + 1] << 8)
            | ((uint32_t)x[4*i + 2] << 16)
            | ((uint32_t)x[4*i + 3] << 24);
  }
  /* Preserve the existing decoding rule: ignore input bit 255. */
  r->v[REGISTERS-1] &= UINT32_C(0x7fffffff);
}

/* Assumes input x being reduced below 2^255 */
void fe25519_pack(unsigned char r[32], const fe25519 *x)
{
  fe25519 y = *x;
  fe25519_freeze(&y);
  for(int i = 0; i < REGISTERS; i++) {
    for(int j = 0; j < 4; j++)
      r[4*i + j] = (unsigned char)(y.v[i] >> (8*j));
  }
}

int fe25519_iszero(const fe25519 *x)
{
  return fe25519_iseq(x, &fe25519_zero);
}

int fe25519_isone(const fe25519 *x)
{
  return fe25519_iseq(x, &fe25519_one);
}

// return true if x has LSB set
int fe25519_isnegative(const fe25519 *x)
{
  fe25519 t = *x;

  fe25519_freeze(&t);

  return t.v[0] & 1;
}

int fe25519_iseq(const fe25519 *x, const fe25519 *y)
{
  fe25519 t1,t2;
  int i,r=0;

  t1 = *x;
  t2 = *y;
  fe25519_freeze(&t1);
  fe25519_freeze(&t2);
  for(i=0;i<REGISTERS;i++)
    r |= (1-equal(t1.v[i],t2.v[i]));
  return 1-r;
}

void fe25519_cmov(fe25519 *r, const fe25519 *x, unsigned char b)
{
	uint32_t mask = (uint32_t)-b;
	for(int i = 0; i < REGISTERS; i++){
		r->v[i] = (mask & x->v[i]) | (~mask & r->v[i]);
	}
}

void fe25519_cswap(fe25519 *r, fe25519 *x, unsigned char b)
{
	uint32_t mask = (uint32_t)-b;
  
	for(int i = 0; i < REGISTERS; i++){
    	uint32_t t = (r->v[i] ^ x->v[i]) & mask;
		r->v[i] = r->v[i] ^ t;
    	x->v[i] = x->v[i] ^ t;
	}
}


void fe25519_neg(fe25519 *r, const fe25519 *x)
{
  fe25519 t = fe25519_zero;
  fe25519_sub(r, &t, x);
}

void fe25519_add(fe25519 *r, const fe25519 *x, const fe25519 *y)
{
  uint32_t d[REGISTERS];
  uint64_t carry = 0;
  for(int i = 0; i < REGISTERS; i++){
      uint64_t t = (uint64_t)x->v[i] + y->v[i] + carry;
      d[i] = (uint32_t)t;
      carry = t >> 32;
  }

  uint32_t correction = carry * 38;
  for(int i = 0; i < REGISTERS; i++){
      uint64_t t = (uint64_t)d[i] + correction;
      d[i] = (uint32_t)t;
      correction = t >> 32;
  }

  for(int i = 0; i < REGISTERS; i++){
    r->v[i] = d[i];
  }

  reduce(r);
}

void fe25519_double(fe25519 *r, const fe25519 *x)
{
  uint32_t d[REGISTERS];
  uint64_t carry = 0;
  for(int i = 0; i < REGISTERS; i++){
      uint64_t t = (uint64_t)x->v[i] * 2 + carry;
      d[i] = (uint32_t)t;
      carry = t >> 32;
  }

  uint32_t correction = carry * 38;
  for(int i = 0; i < REGISTERS; i++){
      uint64_t t = (uint64_t)d[i] + correction;
      d[i] = (uint32_t)t;
      correction = t >> 32;
  }

  for(int i = 0; i < REGISTERS; i++){
    r->v[i] = d[i];
  }

  reduce(r);
}

void fe25519_sub(fe25519 *r, const fe25519 *x, const fe25519 *y)
{
  uint32_t d[8];
  uint64_t borrow = 0;
  for(int i = 0; i < REGISTERS; i++){
      uint64_t t = (uint64_t)x->v[i] - y->v[i] - borrow;
      d[i] = (uint32_t)t;
      borrow = t >> 63;
  }

  uint32_t correction = borrow * 38;
  for(int i = 0; i < REGISTERS; i++){
      uint64_t t = (uint64_t)d[i] - correction;
      d[i] = (uint32_t)t;
      correction = t >> 63;
  }

  for(int i = 0; i < REGISTERS; i++){
    r->v[i] = d[i];
  }

  reduce(r);
}

void fe25519_mul(fe25519 *r, const fe25519 *x, const fe25519 *y)
{
  int i, j;
  uint32_t a[REGISTERS*2] = {0};

  for (i = 0; i < REGISTERS; i++) {
      uint64_t carry = 0;

      for (j = 0; j < REGISTERS; j++) {
          uint64_t t =
              (uint64_t)x->v[i] * y->v[j]
              + a[i + j]
              + carry;

          a[i + j] = (uint32_t)t;
          carry = t >> 32;
      }

      a[i + REGISTERS] = (uint32_t)carry;
  }

  uint32_t b[REGISTERS];
  uint64_t carry = 0;

  for (i = 0; i < REGISTERS; i++) {
      uint64_t u = (uint64_t)a[i] + 38 * (uint64_t)a[i + REGISTERS] + carry;

      b[i] = (uint32_t)u;
      carry = u >> 32;
  }

  for (int rep = 0; rep < 2; rep++) {
      uint64_t c = 38 * carry;

      for (i = 0; i < 8; i++) {
          uint64_t u = (uint64_t)b[i] + c;
          b[i] = (uint32_t)u;
          c = u >> 32;
      }

      carry = c;
  }

  for(i = 0; i < REGISTERS; i++){
    r->v[i] = b[i];
  }

  reduce(r);
}

void fe25519_square(fe25519 *r, const fe25519 *x)
{
  int i,j;
  uint32_t a[REGISTERS * 2] = {0};

  for (i = 0; i < REGISTERS-1; i++) {
      uint64_t carry = 0;

      for (j = i + 1; j < 8; j++) {
          uint64_t t =
              (uint64_t)x->v[i] * x->v[j] + a[i + j] + carry;

          a[i + j] = (uint32_t)t;
          carry = t >> 32;
      }

      a[i + REGISTERS] = (uint32_t)carry;
  }

  uint32_t bit = 0;

  for (i = 0; i < REGISTERS*2; i++) {
      uint32_t next = a[i] >> 31;
      a[i] = (a[i] << 1) | bit;
      bit = next;
  }

  uint64_t carry = 0;

  for (i = 0; i < REGISTERS; i++) {
      uint64_t p = (uint64_t)x->v[i] * x->v[i];

      uint64_t t = (uint64_t)a[2 * i] + (uint32_t)p + carry;

      a[2 * i] = (uint32_t)t;
      carry = t >> 32;

      t = (uint64_t)a[2 * i + 1] + (p >> 32) + carry;

      a[2 * i + 1] = (uint32_t)t;
      carry = t >> 32;
  }

  uint32_t b[REGISTERS];

  for (i = 0; i < REGISTERS; i++) {
      uint64_t u = (uint64_t)a[i] + 38 * (uint64_t)a[i + REGISTERS] + carry;

      b[i] = (uint32_t)u;
      carry = u >> 32;
  }

  for (int rep = 0; rep < 2; rep++) {
      uint64_t c = 38 * carry;

      for (i = 0; i < 8; i++) {
          uint64_t u = (uint64_t)b[i] + c;
          b[i] = (uint32_t)u;
          c = u >> 32;
      }

      carry = c;
  }

  for(i = 0; i < REGISTERS; i++){
    r->v[i] = b[i];
  }

  reduce(r);
}

void fe25519_pow2523(fe25519 *r, const fe25519 *x)
{
	fe25519 z2;
	fe25519 z9;
	fe25519 z11;
	fe25519 z2_5_0;
	fe25519 z2_10_0;
	fe25519 z2_20_0;
	fe25519 z2_50_0;
	fe25519 z2_100_0;
	fe25519 t;
	int i;

	/* 2 */ fe25519_square(&z2,x);
	/* 4 */ fe25519_square(&t,&z2);
	/* 8 */ fe25519_square(&t,&t);
	/* 9 */ fe25519_mul(&z9,&t,x);
	/* 11 */ fe25519_mul(&z11,&z9,&z2);
	/* 22 */ fe25519_square(&t,&z11);
	/* 2^5 - 2^0 = 31 */ fe25519_mul(&z2_5_0,&t,&z9);

	/* 2^6 - 2^1 */ fe25519_square(&t,&z2_5_0);
	/* 2^10 - 2^5 */ for (i = 1;i < 5;i++) { fe25519_square(&t,&t); }
	/* 2^10 - 2^0 */ fe25519_mul(&z2_10_0,&t,&z2_5_0);

	/* 2^11 - 2^1 */ fe25519_square(&t,&z2_10_0);
	/* 2^20 - 2^10 */ for (i = 1;i < 10;i++) { fe25519_square(&t,&t); }
	/* 2^20 - 2^0 */ fe25519_mul(&z2_20_0,&t,&z2_10_0);

	/* 2^21 - 2^1 */ fe25519_square(&t,&z2_20_0);
	/* 2^40 - 2^20 */ for (i = 1;i < 20;i++) { fe25519_square(&t,&t); }
	/* 2^40 - 2^0 */ fe25519_mul(&t,&t,&z2_20_0);

	/* 2^41 - 2^1 */ fe25519_square(&t,&t);
	/* 2^50 - 2^10 */ for (i = 1;i < 10;i++) { fe25519_square(&t,&t); }
	/* 2^50 - 2^0 */ fe25519_mul(&z2_50_0,&t,&z2_10_0);

	/* 2^51 - 2^1 */ fe25519_square(&t,&z2_50_0);
	/* 2^100 - 2^50 */ for (i = 1;i < 50;i++) { fe25519_square(&t,&t); }
	/* 2^100 - 2^0 */ fe25519_mul(&z2_100_0,&t,&z2_50_0);

	/* 2^101 - 2^1 */ fe25519_square(&t,&z2_100_0);
	/* 2^200 - 2^100 */ for (i = 1;i < 100;i++) { fe25519_square(&t,&t); }
	/* 2^200 - 2^0 */ fe25519_mul(&t,&t,&z2_100_0);

	/* 2^201 - 2^1 */ fe25519_square(&t,&t);
	/* 2^250 - 2^50 */ for (i = 1;i < 50;i++) { fe25519_square(&t,&t); }
	/* 2^250 - 2^0 */ fe25519_mul(&t,&t,&z2_50_0);

	/* 2^251 - 2^1 */ fe25519_square(&t,&t);
	/* 2^252 - 2^2 */ fe25519_square(&t,&t);
	/* 2^252 - 3 */ fe25519_mul(r,&t,x);
}

void fe25519_invsqrt(fe25519 *r, const fe25519 *x)
{
  fe25519 den2, den3, den4, den6, chk, t, t2;
  int b;

  fe25519_square(&den2, x);
  fe25519_mul(&den3, &den2, x);

  fe25519_square(&den4, &den2);
  fe25519_mul(&den6, &den2, &den4);
  fe25519_mul(&t, &den6, x); // r is now x^7

  fe25519_pow2523(&t, &t);
  fe25519_mul(&t, &t, &den3);

  fe25519_square(&chk, &t);
  fe25519_mul(&chk, &chk, x);

  fe25519_mul(&t2, &t, &fe25519_sqrtm1);
  b = 1 - fe25519_isone(&chk);

  fe25519_cmov(&t, &t2, b);

  *r = t;
}

void fe25519_invert(fe25519 *r, const fe25519 *x)
{
  fe25519 t, z2, z3;

  fe25519_square(&z2, x);
  fe25519_mul(&z3, &z2, x);

  fe25519_pow2523(&t, x);
  fe25519_square(&t, &t);
  fe25519_square(&t, &t);
  fe25519_square(&t, &t);

  fe25519_mul(&t, &t, &z3);

  *r = t;
}
