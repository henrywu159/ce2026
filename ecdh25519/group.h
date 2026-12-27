#ifndef GROUP_GE_H
#define GROUP_GE_H

#include "fe25519.h"

#define GROUP_GE_PACKEDBYTES 32

/* ---- Point types ---- */

typedef struct
{
	fe25519 x;
	fe25519 y;
	fe25519 z;
	fe25519 t;
} group_ge;

/* Projective Niels point (Y-X, Y+X, 2Z, 2*d*T), used for the
 * variable-base window table. Same field names as group_ge_affine_niels,
 * plus z (stores 2Z). Neutral is (1, 1, 2, 0). 128 bytes (select_asm.S). */
typedef struct
{
	fe25519 y_minus_x;
	fe25519 x_plus_y;
	fe25519 z;
	fe25519 t2d;
} group_ge_proj_niels;

/* Affine Niels point (y-x, x+y, 2*d*x*y), Z = 1, used for the fixed-base
 * table; neutral is (1, 1, 0). 96 bytes (select_asm.S). */
typedef struct
{
	fe25519 y_minus_x;
	fe25519 x_plus_y;
	fe25519 t2d; /* 2*d*x*y, with affine x and y (Z=1). */
} group_ge_affine_niels;

/* ---- 1. Constants and tables ---- */

extern const group_ge group_ge_base;
/* group_ge_base_table16[i][j] = (j+1) * 16^i * B (tools/gen_table16.py --signed). */
extern const group_ge_affine_niels group_ge_base_table16[64][8];

/* ---- 3. Encoding (Ristretto) ---- */

int  group_ge_unpack(group_ge *r, const unsigned char x[GROUP_GE_PACKEDBYTES]);
void group_ge_pack(unsigned char r[GROUP_GE_PACKEDBYTES], const group_ge *x);

/* ---- 4. group_ge: extended (p3) and projective (p2) points ---- */

void group_ge_setzero(group_ge *r);
void group_ge_cmov(group_ge *r, const group_ge *x, unsigned char b);
void group_ge_cswap(group_ge *r, group_ge *x, unsigned char b);
// void group_ge_add(group_ge *r, const group_ge *x, const group_ge *y);
void group_ge_double(group_ge *r, const group_ge *x);
/* r = 2x, output p2: ONLY r->x, r->y, r->z are written. r->t is stale,
 * so r must not be passed to an add or to pack. Use group_ge_double for
 * the last doubling before an add. */
void group_ge_double_p2(group_ge *r, const group_ge *x);

/* ---- 5. group_ge_proj_niels: window table entries ---- */

void group_ge_to_proj_niels(group_ge_proj_niels *r, const group_ge *p);
/* r = x + y, output p3 (all four coordinates valid). */
void group_ge_add_proj_niels(group_ge *r, const group_ge *x, const group_ge_proj_niels *y);
void group_ge_add_proj_niels_p2(group_ge *r, const group_ge *x, const group_ge_proj_niels *y);

/* ---- 6. group_ge_affine_niels: affine base-table entries ---- */

void group_ge_add_affine_niels(group_ge *r, const group_ge *x, const group_ge_affine_niels *y);

#endif
