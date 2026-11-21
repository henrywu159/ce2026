#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "group.h"
#include "smult.h"
#include "hal.h"


unsigned char sk0[32] = {0xb1, 0x7a, 0xa0, 0x76, 0x93, 0xd7, 0x8d, 0x70, 0xfb, 0x44, 0x3a, 0x5b, 0xf1, 0xc6, 0x90, 0xe2,
                         0xc3, 0x79, 0x39, 0x6f, 0x56, 0xac, 0xc5, 0x5f, 0xb5, 0xfc, 0x1c, 0xc5, 0x58, 0xa2, 0xd9, 0x85};

unsigned char sk1[32] = {0xba, 0xdb, 0xc5, 0x8f, 0xc7, 0x97, 0x18, 0xc4, 0x78, 0x32, 0x13, 0x0a, 0x94, 0x2c, 0x80, 0xdb,
                         0x77, 0x84, 0x34, 0xdc, 0x04, 0xce, 0x19, 0x16, 0xda, 0xe4, 0x16, 0x36, 0x06, 0xca, 0xdd, 0x30};


unsigned char cmppk0[32] = {0x54, 0xba, 0x6e, 0xf0, 0x36, 0xa4, 0x11, 0xc9, 0xa5, 0x29, 0x4d, 0xb9, 0xbe, 0x38, 0x9f, 0xbc,
                            0x2c, 0xe1, 0x90, 0xa1, 0xf2, 0x20, 0x09, 0xd1, 0xd7, 0x8f, 0x9b, 0x56, 0xc0, 0xa2, 0x14, 0x62};

unsigned char cmppk1[32] = {0x82, 0xe3, 0x9b, 0x97, 0xd6, 0x73, 0xb7, 0x72, 0xdf, 0x34, 0x79, 0xbf, 0xed, 0x94, 0x31, 0x7f,
                            0x59, 0x83, 0x48, 0xd1, 0xa5, 0x29, 0x14, 0xfd, 0xf7, 0x67, 0x7c, 0x17, 0x46, 0xd0, 0x59, 0x6a};

unsigned char cmpss[32]  = {0xfe, 0xb3, 0xdd, 0x58, 0x73, 0x4b, 0x42, 0xc8, 0x86, 0x0d, 0x2b, 0xb7, 0x08, 0xc0, 0xae, 0x14,
                            0x7a, 0x21, 0xdf, 0x42, 0xf8, 0xc9, 0xaf, 0x4e, 0x3c, 0xc4, 0xbe, 0x8c, 0x56, 0xfc, 0x88, 0x3d};


static int run_tests(void)
{
  int i;
  unsigned char pk0[GROUP_GE_PACKEDBYTES];
  unsigned char pk1[GROUP_GE_PACKEDBYTES];
  unsigned char ss0[GROUP_GE_PACKEDBYTES];
  unsigned char ss1[GROUP_GE_PACKEDBYTES];

  hal_send_str("\n=== Test 1: ECDH25519 Test Vector ===\n");

  crypto_scalarmult_base(pk0, sk0);
  crypto_scalarmult_base(pk1, sk1);

  crypto_scalarmult(ss0, sk0, pk1);
  crypto_scalarmult(ss1, sk1, pk0);

  for(i=0;i<32;i++)
  {
    if(ss0[i] != ss1[i])
    {
      hal_send_str("ECDH25519 test vector failed: shared secrets don't match\n");
      return 1;
    }

    if(pk0[i] != cmppk0[i])
    {
      hal_send_str("ECDH25519 test vector failed: pk0 mismatch\n");
      return 1;
    }
    if(pk1[i] != cmppk1[i])
    {
      hal_send_str("ECDH25519 test vector failed: pk1 mismatch\n");
      return 1;
    }
    if(ss0[i] != cmpss[i])
    {
      hal_send_str("ECDH25519 test vector failed: shared secret mismatch\n");
      return 1;
    }
  }

  hal_send_str("✓ ECDH25519 test vector PASSED\n");
  return 0;
}

/* ------------------------------------------------------------------------
 * Field tests (step 1.2).  Build with: make PLATFORM=qemu TEST=FIELD_TEST
 * Add HAVE_MUL512 to TEST once an asm fe25519_mul512 exists.
 * Usage: note/done.md
 * ---------------------------------------------------------------------- */
#ifdef FIELD_TEST
#include "fe25519.h"

#define FF 0xffffffffu

#ifdef HAVE_MUL512
void fe25519_mul512(uint32_t t[16], const fe25519 *x, const fe25519 *y);
#endif

static int ft_fails;

/* Boundary values, words in order {v[0], ..., v[7]}. */
#define NB 13
static const fe25519 ft_bound[NB] = {
  {{0, 0, 0, 0, 0, 0, 0, 0}},                              /* 0 */
  {{1, 0, 0, 0, 0, 0, 0, 0}},                              /* 1 */
  {{19, 0, 0, 0, 0, 0, 0, 0}},                             /* 19 */
  {{38, 0, 0, 0, 0, 0, 0, 0}},                             /* 38 */
  {{0xffffffec, FF, FF, FF, FF, FF, FF, 0x7fffffff}},      /* p-1 */
  {{0xffffffed, FF, FF, FF, FF, FF, FF, 0x7fffffff}},      /* p */
  {{0xffffffee, FF, FF, FF, FF, FF, FF, 0x7fffffff}},      /* p+1 */
  {{FF, FF, FF, FF, FF, FF, FF, 0x7fffffff}},              /* 2^255-1 = p+18 */
  {{0, 0, 0, 0, 0, 0, 0, 0x80000000}},                     /* 2^255 = p+19 */
  {{0xffffffd9, FF, FF, FF, FF, FF, FF, FF}},              /* 2^256-39 = 2p-1 */
  {{0xffffffda, FF, FF, FF, FF, FF, FF, FF}},              /* 2^256-38 = 2p */
  {{FF, FF, FF, FF, FF, FF, FF, FF}},                      /* 2^256-1 = max */
  {{FF, FF, FF, FF, FF, FF, FF, 0}},                       /* 2^224-1 = chain */
};
enum { B_ZERO, B_ONE, B_N19, B_N38, B_PM1, B_P, B_PP1, B_T255M1, B_T255,
       B_2PM1, B_2P, B_MAX, B_CHAIN };

static void ft_print(const char *label, const fe25519 *x)
{
  char buf[128];
  int i, n = sprintf(buf, "  %-5s ", label);
  for (i = 7; i >= 0; i--)
    n += sprintf(buf + n, "%08lx%s", (unsigned long)x->v[i], i ? " " : "");
  hal_send_str(buf);
}

static fe25519 ft_small(uint32_t a)
{
  fe25519 r = {{a, 0, 0, 0, 0, 0, 0, 0}};
  return r;
}

/* Same field element?  Compare after freeze (74 and 74+p are both fine). */
static int ft_same(const fe25519 *a, const fe25519 *b)
{
  fe25519 s = *a, t = *b;
  int i;
  fe25519_freeze(&s);
  fe25519_freeze(&t);
  for (i = 0; i < 8; i++)
    if (s.v[i] != t.v[i]) return 0;
  return 1;
}

/* Bit-identical words (for freeze output and in-place vs out-of-place). */
static int ft_exact(const fe25519 *a, const fe25519 *b)
{
  return memcmp(a->v, b->v, sizeof a->v) == 0;
}

static void ft_fail(const char *name, const fe25519 *got, const fe25519 *want,
                    const fe25519 *x, const fe25519 *y)
{
  char buf[96];
  ft_fails++;
  if (ft_fails > 20) return;          /* keep the log readable */
  sprintf(buf, "FAIL %s", name);
  hal_send_str(buf);
  if (x) ft_print("x", x);
  if (y) ft_print("y", y);
  ft_print("got", got);
  ft_print("want", want);
}

static void ft_check(const char *name, const fe25519 *got, const fe25519 *want,
                     const fe25519 *x, const fe25519 *y)
{
  if (!ft_same(got, want)) ft_fail(name, got, want, x, y);
}

static void ft_check_exact(const char *name, const fe25519 *got, const fe25519 *want,
                           const fe25519 *x, const fe25519 *y)
{
  if (!ft_exact(got, want)) ft_fail(name, got, want, x, y);
}

static void ft_check_int(const char *name, int got, int want)
{
  char buf[96];
  if (got == want) return;
  ft_fails++;
  if (ft_fails > 20) return;
  sprintf(buf, "FAIL %s: got %d, want %d", name, got, want);
  hal_send_str(buf);
}

/* Deterministic PRNG so every run (QEMU or board) sees the same inputs. */
#define FT_SEED 0x2545f491u
static uint32_t ft_state = FT_SEED;

static uint32_t ft_rand32(void)
{
  uint32_t s = ft_state;          /* xorshift32 */
  s ^= s << 13;
  s ^= s >> 17;
  s ^= s << 5;
  return ft_state = s;
}

/* Full 256-bit random value (bit 255 NOT masked).  Every other call makes a
 * "structured" value whose words are often 0 or 0xffffffff, to exercise
 * long carry / borrow chains. */
static void ft_rand_fe(fe25519 *r)
{
  static unsigned k;
  int i;
  for (i = 0; i < 8; i++) {
    uint32_t w = ft_rand32();
    if (k & 1) {
      uint32_t sel = ft_rand32() & 3;
      if (sel == 0) w = 0;
      else if (sel == 1) w = FF;
    }
    r->v[i] = w;
  }
  k++;
}

/* Independent C reference: plain 8x8 schoolbook, then fold with 2^256 = 38. */
static void ref_mul512(uint32_t t[16], const fe25519 *x, const fe25519 *y)
{
  int i, j;
  for (i = 0; i < 16; i++) t[i] = 0;
  for (i = 0; i < 8; i++) {
    uint64_t c = 0;
    for (j = 0; j < 8; j++) {
      uint64_t u = (uint64_t)x->v[i] * y->v[j] + t[i + j] + c;
      t[i + j] = (uint32_t)u;
      c = u >> 32;
    }
    t[i + 8] = (uint32_t)c;
  }
}

static void ref_mul(fe25519 *r, const fe25519 *x, const fe25519 *y)
{
  uint32_t t[16];
  uint64_t c = 0;
  int i;
  ref_mul512(t, x, y);
  for (i = 0; i < 8; i++) {
    c += (uint64_t)t[i] + (uint64_t)38 * t[i + 8];
    r->v[i] = (uint32_t)c;
    c >>= 32;
  }
  c *= 38;                           /* c <= 38 */
  for (i = 0; i < 8; i++) {
    c += r->v[i];
    r->v[i] = (uint32_t)c;
    c >>= 32;
  }
  r->v[0] += (uint32_t)(38 * c);     /* value is tiny here, no carry */
}

/* 4.1 Known answers (all checked in Python). */
static void ft_known(void)
{
  const fe25519 *b = ft_bound;
  fe25519 r, t, want;
  int i;
  /* p-37 = 2^255-56 and 2^224 */
  const fe25519 p_m37 = {{0xffffffc8, FF, FF, FF, FF, FF, FF, 0x7fffffff}};
  const fe25519 t224  = {{0, 0, 0, 0, 0, 0, 0, 1}};

  hal_send_str("-- 4.1 known answers");

  want = ft_small(74);
  fe25519_add(&r, &b[B_MAX], &b[B_MAX]);    ft_check("add(max,max)=74", &r, &want, 0, 0);
  fe25519_double(&r, &b[B_MAX]);            ft_check("double(max)=74", &r, &want, 0, 0);
  fe25519_add(&r, &b[B_CHAIN], &b[B_ONE]);  ft_check("add(chain,1)=2^224", &r, &t224, 0, 0);

  fe25519_sub(&r, &b[B_ZERO], &b[B_MAX]);   ft_check("sub(0,max)=p-37", &r, &p_m37, 0, 0);
  fe25519_sub(&r, &b[B_ZERO], &b[B_ONE]);   ft_check("sub(0,1)=p-1", &r, &b[B_PM1], 0, 0);
  fe25519_sub(&r, &b[B_N38], &b[B_N38]);    ft_check("sub(38,38)=0", &r, &b[B_ZERO], 0, 0);
  fe25519_neg(&r, &b[B_ONE]);               ft_check("neg(1)=p-1", &r, &b[B_PM1], 0, 0);

  /* freeze must give the unique word representation */
  r = b[B_P];      fe25519_freeze(&r); want = ft_small(0);  ft_check_exact("freeze(p)=0", &r, &want, 0, 0);
  r = b[B_T255M1]; fe25519_freeze(&r); want = ft_small(18); ft_check_exact("freeze(p+18)=18", &r, &want, 0, 0);
  r = b[B_T255];   fe25519_freeze(&r); want = ft_small(19); ft_check_exact("freeze(2^255)=19", &r, &want, 0, 0);
  r = b[B_MAX];    fe25519_freeze(&r); want = ft_small(37); ft_check_exact("freeze(max)=37", &r, &want, 0, 0);
  r = b[B_2P];     fe25519_freeze(&r); want = ft_small(0);  ft_check_exact("freeze(2p)=0", &r, &want, 0, 0);
  r = b[B_PM1];    fe25519_freeze(&r);                      ft_check_exact("freeze(p-1)=p-1", &r, &b[B_PM1], 0, 0);

  want = ft_small(1369);
  fe25519_mul(&r, &b[B_MAX], &b[B_MAX]);    ft_check("mul(max,max)=1369", &r, &want, 0, 0);
  fe25519_square(&r, &b[B_MAX]);            ft_check("square(max)=1369", &r, &want, 0, 0);
  fe25519_mul(&r, &b[B_PM1], &b[B_PM1]);    ft_check("mul(p-1,p-1)=1", &r, &b[B_ONE], 0, 0);
  want = ft_small(722);
  fe25519_mul(&r, &b[B_T255], &b[B_N38]);   ft_check("mul(2^255,38)=722", &r, &want, 0, 0);
  for (i = 0; i < NB; i++) {
    fe25519_mul(&r, &b[B_2P], &b[i]);       ft_check("mul(2p,x)=0", &r, &b[B_ZERO], &b[i], 0);
  }
  fe25519_square(&r, &fe25519_sqrtm1);      ft_check("square(sqrtm1)=p-1", &r, &fe25519_m1, 0, 0);
  t = fe25519_sqrtm1;
  fe25519_mul(&r, &t, &fe25519_sqrtm1);     ft_check("mul(sqrtm1,sqrtm1)=p-1", &r, &fe25519_m1, 0, 0);

  ft_check_int("isnegative(1)=1",   fe25519_isnegative(&b[B_ONE]), 1);
  ft_check_int("isnegative(p+1)=1", fe25519_isnegative(&b[B_PP1]), 1);
  ft_check_int("isnegative(0)=0",   fe25519_isnegative(&b[B_ZERO]), 0);
  ft_check_int("isnegative(p)=0",   fe25519_isnegative(&b[B_P]), 0);
  ft_check_int("iseq(2^255,19)",    fe25519_iseq(&b[B_T255], &b[B_N19]), 1);
}

/* 4.2 Algebraic properties + differential check against ref_mul. */
static void ft_props(const fe25519 *x, const fe25519 *y, const fe25519 *z)
{
  fe25519 a, b, c, d;

  fe25519_add(&a, x, y); fe25519_sub(&b, &a, y);      ft_check("(x+y)-y=x", &b, x, x, y);
  fe25519_sub(&a, x, y); fe25519_add(&b, &a, y);      ft_check("(x-y)+y=x", &b, x, x, y);
  fe25519_add(&a, x, y); fe25519_add(&b, y, x);       ft_check("x+y=y+x", &a, &b, x, y);
  fe25519_double(&a, x); fe25519_add(&b, x, x);       ft_check("double(x)=x+x", &a, &b, x, 0);
  fe25519_neg(&a, x);    fe25519_add(&b, x, &a);      ft_check("x+(-x)=0", &b, &fe25519_zero, x, 0);

  fe25519_mul(&a, x, y); fe25519_mul(&b, y, x);       ft_check("xy=yx", &a, &b, x, y);
  ref_mul(&b, x, y);                                  ft_check("mul=ref_mul", &a, &b, x, y);
  fe25519_mul(&a, x, &fe25519_one);                   ft_check("x*1=x", &a, x, x, 0);
  fe25519_square(&a, x); fe25519_mul(&b, x, x);       ft_check("square(x)=mul(x,x)", &a, &b, x, 0);
  ref_mul(&b, x, x);                                  ft_check("square=ref_mul", &a, &b, x, 0);

  fe25519_add(&a, y, z); fe25519_mul(&b, x, &a);      /* x(y+z) */
  fe25519_mul(&c, x, y); fe25519_mul(&d, x, z);
  fe25519_add(&a, &c, &d);                            ft_check("x(y+z)=xy+xz", &b, &a, x, y);
  fe25519_sub(&a, y, z); fe25519_mul(&b, x, &a);      /* x(y-z) */
  fe25519_sub(&a, &c, &d);                            ft_check("x(y-z)=xy-xz", &b, &a, x, y);
}

/* 4.3 In-place: r aliasing an input must give bit-identical words. */
static void ft_inplace(const fe25519 *x, const fe25519 *y)
{
  fe25519 a, want;

  fe25519_mul(&want, x, y);
  a = *x; fe25519_mul(&a, &a, y);    ft_check_exact("mul(a=x,a,y)", &a, &want, x, y);
  a = *y; fe25519_mul(&a, x, &a);    ft_check_exact("mul(a=y,x,a)", &a, &want, x, y);
  fe25519_mul(&want, x, x);
  a = *x; fe25519_mul(&a, &a, &a);   ft_check_exact("mul(a,a,a)", &a, &want, x, 0);
  fe25519_square(&want, x);
  a = *x; fe25519_square(&a, &a);    ft_check_exact("square(a,a)", &a, &want, x, 0);

  fe25519_add(&want, x, y);
  a = *x; fe25519_add(&a, &a, y);    ft_check_exact("add(a=x,a,y)", &a, &want, x, y);
  a = *y; fe25519_add(&a, x, &a);    ft_check_exact("add(a=y,x,a)", &a, &want, x, y);
  fe25519_add(&want, x, x);
  a = *x; fe25519_add(&a, &a, &a);   ft_check_exact("add(a,a,a)", &a, &want, x, 0);
  fe25519_double(&want, x);
  a = *x; fe25519_double(&a, &a);    ft_check_exact("double(a,a)", &a, &want, x, 0);

  fe25519_sub(&want, x, y);
  a = *x; fe25519_sub(&a, &a, y);    ft_check_exact("sub(a=x,a,y)", &a, &want, x, y);
  a = *y; fe25519_sub(&a, x, &a);    ft_check_exact("sub(a=y,x,a)", &a, &want, x, y);
  a = *x; fe25519_sub(&a, &a, &a);   ft_check("sub(a,a,a)=0", &a, &fe25519_zero, x, 0);

  fe25519_neg(&want, x);
  a = *x; fe25519_neg(&a, &a);       ft_check_exact("neg(a,a)", &a, &want, x, 0);
}

#ifdef HAVE_MUL512
/* Multiplication only, 16-word output, compared word by word with ref_mul512. */
static void ft_mul512_one(const fe25519 *x, const fe25519 *y)
{
  uint32_t got[16], want[16];
  char buf[96];
  int i;
  fe25519_mul512(got, x, y);
  ref_mul512(want, x, y);
  for (i = 0; i < 16; i++) {
    if (got[i] != want[i]) {
      ft_fails++;
      if (ft_fails > 20) return;
      sprintf(buf, "FAIL mul512 word t[%d]: got %08lx want %08lx", i,
              (unsigned long)got[i], (unsigned long)want[i]);
      hal_send_str(buf);
      ft_print("x", x);
      ft_print("y", y);
      return;
    }
  }
}

static void ft_mul512(void)
{
  const fe25519 three = {{3}}, five = {{5}}, w0 = {{FF}};
  const fe25519 e32 = {{0, 1}}, e224 = {{0, 0, 0, 0, 0, 0, 0, 1}};
  fe25519 x, y;
  int i, j;

  hal_send_str("-- mul512 (no reduction)");
  ft_mul512_one(&three, &five);
  ft_mul512_one(&w0, &w0);
  ft_mul512_one(&e32, &e32);
  ft_mul512_one(&e224, &e224);
  ft_mul512_one(&e224, &fe25519_one);
  ft_mul512_one(&fe25519_one, &e224);
  ft_mul512_one(&ft_bound[B_MAX], &ft_bound[B_MAX]);
  for (i = 0; i < NB; i++)
    for (j = 0; j < NB; j++)
      ft_mul512_one(&ft_bound[i], &ft_bound[j]);
  for (i = 0; i < 1000; i++) {
    ft_rand_fe(&x);
    ft_rand_fe(&y);
    ft_mul512_one(&x, &y);
  }
}
#endif

static int run_field_tests(void)
{
  fe25519 x, y, z;
  char buf[96];
  int i, j, k;

  ft_fails = 0;
  ft_state = FT_SEED;
  sprintf(buf, "\n=== Field tests (seed 0x%08lx) ===", (unsigned long)FT_SEED);
  hal_send_str(buf);

  ft_known();

  hal_send_str("-- 4.2 properties: boundary triples");
  for (i = 0; i < NB; i++)
    for (j = 0; j < NB; j++)
      for (k = 0; k < NB; k++)
        ft_props(&ft_bound[i], &ft_bound[j], &ft_bound[k]);

  hal_send_str("-- 4.2 properties: 1000 random");
  for (i = 0; i < 1000; i++) {
    ft_rand_fe(&x);
    ft_rand_fe(&y);
    ft_rand_fe(&z);
    ft_props(&x, &y, &z);
  }

  hal_send_str("-- 4.3 in-place");
  for (i = 0; i < NB; i++)
    for (j = 0; j < NB; j++)
      ft_inplace(&ft_bound[i], &ft_bound[j]);
  for (i = 0; i < 1000; i++) {
    ft_rand_fe(&x);
    ft_rand_fe(&y);
    ft_inplace(&x, &y);
  }

#ifdef HAVE_MUL512
  ft_mul512();
#endif

  if (ft_fails > 20) hal_send_str("(only the first 20 failures were printed)");
  sprintf(buf, "field tests: %d failures", ft_fails);
  hal_send_str(buf);
  return ft_fails;
}
#endif /* FIELD_TEST */

/* ------------------------------------------------------------------------
 * Golden output (step 1.1).  Build with: make PLATFORM=qemu TEST=GOLDEN
 * Save the lines between BEGIN/END and diff them against
 * note/data/golden_851d687.txt after every change.
 * ---------------------------------------------------------------------- */
#ifdef GOLDEN
static void golden_line(const char *tag, int idx, int ret, const unsigned char b[32])
{
  char buf[128];
  int i, n = sprintf(buf, "G%02d %s %d ", idx, tag, ret);
  for (i = 0; i < 32; i++)
    n += sprintf(buf + n, "%02x", b[i]);
  hal_send_str(buf);
}

static void run_golden(void)
{
  unsigned char sk[32], pk[32], ss[32], bad[32];
  char buf[64];
  int i, j, ret;

  hal_send_str("\n=== GOLDEN BEGIN ===");
  for (i = 0; i < 20; i++) {
    for (j = 0; j < 32; j++)
      sk[j] = (unsigned char)(i * 7 + j * 13 + 1);
    ret = crypto_scalarmult_base(pk, sk);
    golden_line("base", i, ret, pk);
    ret = crypto_scalarmult(ss, sk, cmppk0);
    golden_line("smult", i, ret, ss);
  }

  /* invalid public keys: must return -1 */
  memset(bad, 0xff, sizeof bad);                 /* s >= p */
  ret = crypto_scalarmult(ss, sk0, bad);
  sprintf(buf, "invalid pk (all ff): %d", ret);
  hal_send_str(buf);
  memset(bad, 0, sizeof bad);
  bad[0] = 1;                                    /* s = 1 is negative */
  ret = crypto_scalarmult(ss, sk0, bad);
  sprintf(buf, "invalid pk (s=1): %d", ret);
  hal_send_str(buf);
  hal_send_str("=== GOLDEN END ===");
}
#endif /* GOLDEN */

static void run_speed(void)
{
  unsigned char pk[32], ss[32];
  uint64_t cycles;
  char cycles_str[64];

  hal_send_str("\n=== Benchmarks ===\n");

  cycles = hal_get_time();
  crypto_scalarmult_base(pk, sk0);
  cycles = hal_get_time() - cycles;
  hal_send_str("cycles for crypto_scalarmult_base: ");
#ifdef MPS2_AN386
  (void)cycles;
  sprintf(cycles_str, "[cycle counts not meaningful in qemu emulation]\n");
#else
  sprintf(cycles_str, "%llu\n", cycles);
#endif
  hal_send_str(cycles_str);

  cycles = hal_get_time();
  crypto_scalarmult(ss, sk0, pk);
  cycles = hal_get_time() - cycles;
  hal_send_str("cycles for crypto_scalarmult: ");
#ifdef MPS2_AN386
  (void)cycles;
  sprintf(cycles_str, "[cycle counts not meaningful in qemu emulation]\n");
#else
  sprintf(cycles_str, "%llu\n", cycles);
#endif
  hal_send_str(cycles_str);

  hal_send_str("Benchmarks completed!\n");
}

static void run_stack(void)
{
  unsigned char pk[32], ss[32];
  size_t stack_usage;
  char outstr[128];

  hal_send_str("\n=== Stack Usage Measurements ===\n");

  // Measure stack usage for crypto_scalarmult_base (public key generation)
  hal_send_str("Measuring crypto_scalarmult_base stack usage...\n");
  hal_spraystack();
  crypto_scalarmult_base(pk, sk0);
  stack_usage = hal_checkstack();
  sprintf(outstr, "stack usage for crypto_scalarmult_base: %lu bytes", (unsigned long)stack_usage);
  hal_send_str(outstr);

  // Measure stack usage for crypto_scalarmult (shared secret computation)
  hal_send_str("Measuring crypto_scalarmult stack usage...\n");
  hal_spraystack();
  crypto_scalarmult(ss, sk0, pk);
  stack_usage = hal_checkstack();
  sprintf(outstr, "stack usage for crypto_scalarmult: %lu bytes", (unsigned long)stack_usage);
  hal_send_str(outstr);

  hal_send_str("Stack measurements completed!\n");
}

int main(void)
{
  hal_setup(CLOCK_BENCHMARK);

  // First test: verify ECDH25519 test vector
  int test_result = run_tests();

#ifdef FIELD_TEST
  if (run_field_tests() != 0) test_result = 1;
#endif
#ifdef GOLDEN
  run_golden();
#endif

  run_speed();
  run_stack();

  if(test_result != 0) {
    hal_send_str("\n*** TEST FAILED ***\n");
    return -1;
  }

  hal_send_str("\n*** ALL GOOD ***\n");
  return 0;
}

