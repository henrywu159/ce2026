#ifndef GROUP_GE_H 
#define GROUP_GE_H

#include "fe25519.h"

#define GROUP_GE_PACKEDBYTES 32

typedef struct
{	
	fe25519 x;
	fe25519 y;
	fe25519 z;
	fe25519 t;
} group_ge;

/* Affine cached point; neutral is (1, 1, 0). */
typedef struct
{
	fe25519 y_minus_x;
	fe25519 x_plus_y;
	fe25519 t2d; /* 2*d*x*y, with affine x and y (Z=1). */
} group_ge_special;

/* Projective cached point (Y-X, Y+X, Z, 2*d*T), used for the
 * variable-base window table. Same field names as group_ge_special,
 * plus z. Neutral is (1, 1, 1, 0). */
typedef struct
{
	fe25519 y_minus_x;
	fe25519 x_plus_y;
	fe25519 z;
	fe25519 t2d;
} group_ge_cached;

extern const group_ge group_ge_base;
extern const group_ge_special group_ge_base_table[255];

int  group_ge_unpack(group_ge *r, const unsigned char x[GROUP_GE_PACKEDBYTES]);
void group_ge_pack(unsigned char r[GROUP_GE_PACKEDBYTES], const group_ge *x);

void group_ge_add(group_ge *r, const group_ge *x, const group_ge *y);
void group_ge_add_special(group_ge *r, const group_ge *x, const group_ge_special *y);
void group_ge_double(group_ge *r, const group_ge *x);

/* Window (variable-base) helpers. */
void group_ge_to_cached(group_ge_cached *r, const group_ge *p);
/* r = x + y, output p3 (all four coordinates valid). */
void group_ge_add_cached(group_ge *r, const group_ge *x, const group_ge_cached *y);
void group_ge_add_cached_p2(group_ge *r, const group_ge *x, const group_ge_cached *y);
/* r = 2x, output p2: ONLY r->x, r->y, r->z are written. r->t is stale,
 * so r must not be passed to an add or to pack. Use group_ge_double for
 * the last doubling before an add. */
void group_ge_double_p2(group_ge *r, const group_ge *x);
void group_ge_neg_cached(group_ge_cached *r, const group_ge_cached *x);

void group_ge_cswap(group_ge *r, group_ge *x, unsigned char b);

void group_ge_cmov(group_ge *r, const group_ge *x, unsigned char b);

void group_ge_cmov_special(group_ge_special *r, const group_ge_special *x, unsigned char b);
void group_ge_cmov_cached(group_ge_cached *r, const group_ge_cached *x, unsigned char b);

void group_ge_setzero(group_ge *r);
void group_ge_setzero_special(group_ge_special *r);
void group_ge_setzero_cached(group_ge_cached *r);

#endif
