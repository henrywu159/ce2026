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

/* (Y-X, Y+X, 2Z, 2*d*T), entries of the window table. */
typedef struct
{
	fe25519 y_minus_x;
	fe25519 x_plus_y;
	fe25519 z;
	fe25519 t2d;
} group_ge_proj_niels;

/* (y-x, x+y, 2*d*x*y) with Z = 1, entries of the fixed-base table. */
typedef struct
{
	fe25519 y_minus_x;
	fe25519 x_plus_y;
	fe25519 t2d;
} group_ge_affine_niels;

/* ---- Constants and tables ---- */

extern const group_ge group_ge_base;
/* group_ge_base_table16[i][j] = (j+1) * 16^i * B */
extern const group_ge_affine_niels group_ge_base_table16[64][8];

/* ---- Encoding (Ristretto) ---- */

int  group_ge_unpack(group_ge *r, const unsigned char x[GROUP_GE_PACKEDBYTES]);
void group_ge_pack(unsigned char r[GROUP_GE_PACKEDBYTES], const group_ge *x);

/* ---- group_ge: extended (p3) and projective (p2) points ---- */

void group_ge_setzero(group_ge *r);
void group_ge_cmov(group_ge *r, const group_ge *x, unsigned char b);
void group_ge_cswap(group_ge *r, group_ge *x, unsigned char b);
void group_ge_double(group_ge *r, const group_ge *x);
/* r = 2x without r->t: r must not be passed to an add or to pack. */
void group_ge_double_p2(group_ge *r, const group_ge *x);

/* ---- group_ge_proj_niels: window table entries ---- */

void group_ge_to_proj_niels(group_ge_proj_niels *r, const group_ge *p);
void group_ge_add_proj_niels(group_ge *r, const group_ge *x, const group_ge_proj_niels *y);
/* r = x + y without r->t. */
void group_ge_add_proj_niels_p2(group_ge *r, const group_ge *x, const group_ge_proj_niels *y);

/* ---- group_ge_affine_niels: affine base-table entries ---- */

void group_ge_add_affine_niels(group_ge *r, const group_ge *x, const group_ge_affine_niels *y);

#endif
