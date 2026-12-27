#include "config.h"

.syntax unified
.cpu cortex-m4
.thumb

#define Q        8380417            /* 0x007FE001 */
#define NEG_QINV 0xFC7FDFFF         /* −q⁻¹ mod 2^32 */

@ r0      係數指標             r1      現在用的 zeta
@ r2, r3  暫存                 r4–r11  8 個係數 c0..c7
@ r12     q                    lr      −q⁻¹
@ s0–s7   這一趟要用的 zeta    s8      內層迴圈的終點
@ s9      a + 1024             s10     zeta 表指標
@ s11     a 的開頭

zp_    .req r1
t0_    .req r2
t1_    .req r3
q      .req r12
qinv   .req lr

.macro ct_bfly a, b
    smull t0_, t1_, \b, zp_         @ t1:t0 = b · zeta
    mul   \b, t0_, qinv             @ m = t0 · (−q⁻¹)
    smlal t0_, t1_, \b, q           @ t1 = mont(b · zeta)
    sub   \b, \a, t1_
    add   \a, \a, t1_
.endm

.macro gs_bfly a, b
    sub   t0_, \a, \b
    add   \a, \a, \b
    smull t0_, \b, t0_, zp_         @ b:t0 = (a − b) · zeta
    mul   t1_, t0_, qinv
    smlal t0_, \b, t1_, q           @ b = mont((a − b) · zeta)
.endm

.macro z n
    vmov  zp_, s\n
.endm

@ 載入／存回 8 個係數，間距 st bytes：c_k = a[r0 + k·st]。存完 r0 += 4。
.macro load8 st
    ldr   r4,  [r0]
    ldr   r5,  [r0, #1*\st]
    ldr   r6,  [r0, #2*\st]
    ldr   r7,  [r0, #3*\st]
    ldr   r8,  [r0, #4*\st]
    ldr   r9,  [r0, #5*\st]
    ldr   r10, [r0, #6*\st]
    ldr   r11, [r0, #7*\st]
.endm

.macro store8 st
    str   r5,  [r0, #1*\st]
    str   r6,  [r0, #2*\st]
    str   r7,  [r0, #3*\st]
    str   r8,  [r0, #4*\st]
    str   r9,  [r0, #5*\st]
    str   r10, [r0, #6*\st]
    str   r11, [r0, #7*\st]
    str   r4,  [r0], #4
.endm

.macro ct3
    z 0
    ct_bfly r4, r8
    ct_bfly r5, r9
    ct_bfly r6, r10
    ct_bfly r7, r11
    z 1
    ct_bfly r4, r6
    ct_bfly r5, r7
    z 2
    ct_bfly r8, r10
    ct_bfly r9, r11
    z 3
    ct_bfly r4, r5
    z 4
    ct_bfly r6, r7
    z 5
    ct_bfly r8, r9
    z 6
    ct_bfly r10, r11
.endm

.macro ct2
    z 0
    ct_bfly r4, r6
    ct_bfly r5, r7
    z 1
    ct_bfly r8, r10
    ct_bfly r9, r11
    z 2
    ct_bfly r4, r5
    z 3
    ct_bfly r6, r7
    z 4
    ct_bfly r8, r9
    z 5
    ct_bfly r10, r11
.endm

.macro gs2
    z 0
    gs_bfly r4, r5
    z 1
    gs_bfly r6, r7
    z 2
    gs_bfly r8, r9
    z 3
    gs_bfly r10, r11
    z 4
    gs_bfly r4, r6
    gs_bfly r5, r7
    z 5
    gs_bfly r8, r10
    gs_bfly r9, r11
.endm

.macro gs3
    z 0
    gs_bfly r4, r5
    z 1
    gs_bfly r6, r7
    z 2
    gs_bfly r8, r9
    z 3
    gs_bfly r10, r11
    z 4
    gs_bfly r4, r6
    gs_bfly r5, r7
    z 5
    gs_bfly r8, r10
    gs_bfly r9, r11
    z 6
    gs_bfly r4, r8
    gs_bfly r5, r9
    gs_bfly r6, r10
    gs_bfly r7, r11
.endm

@ 從 s10 指的表讀 n 個 zeta 到 s0..s(n−1)，表指標往前移
.macro loadz last
    vmov  t0_, s10
    vldm  t0_!, {s0-s\last}
    vmov  s10, t0_
.endm

.macro setup table
    push  {r4-r11, lr}
    movw  q, #:lower16:Q
    movt  q, #:upper16:Q
    movw  qinv, #:lower16:NEG_QINV
    movt  qinv, #:upper16:NEG_QINV
    ldr   t0_, =\table
    vmov  s10, t0_
    vmov  s11, r0
    add   t0_, r0, #1024
    vmov  s9, t0_
.endm

.global DILITHIUM_NAMESPACE(ntt)
.type DILITHIUM_NAMESPACE(ntt), %function
.align 2
DILITHIUM_NAMESPACE(ntt):
    setup ntt_zetas

    @ layer 1–3：c_k = a[i + 32k]，7 個 zeta
    loadz 6
    add   t0_, r0, #128
    vmov  s8, t0_
1:  load8 128
    ct3
    store8 128
    vmov  t0_, s8
    cmp   r0, t0_
    bne   1b

    @ layer 4–6：8 塊，c_k = a[32b + i + 4k]，每塊 7 個 zeta
    vmov  r0, s11
2:  loadz 6
    add   t0_, r0, #16
    vmov  s8, t0_
3:  load8 16
    ct3
    store8 16
    vmov  t0_, s8
    cmp   r0, t0_
    bne   3b
    add   r0, r0, #112              @ 下一塊
    vmov  t0_, s9
    cmp   r0, t0_
    bne   2b

    @ layer 7–8：連續 8 個係數，每次 6 個 zeta
    vmov  r0, s11
4:  loadz 5
    ldm   r0, {r4-r11}
    ct2
    stm   r0!, {r4-r11}
    vmov  t0_, s9
    cmp   r0, t0_
    bne   4b

    pop   {r4-r11, pc}
.size DILITHIUM_NAMESPACE(ntt), .-DILITHIUM_NAMESPACE(ntt)

.global DILITHIUM_NAMESPACE(invntt_tomont)
.type DILITHIUM_NAMESPACE(invntt_tomont), %function
.align 2
DILITHIUM_NAMESPACE(invntt_tomont):
    setup invntt_zetas

    @ len 1、2：連續 8 個係數，每次 6 個 zeta
1:  loadz 5
    ldm   r0, {r4-r11}
    gs2
    stm   r0!, {r4-r11}
    vmov  t0_, s9
    cmp   r0, t0_
    bne   1b

    @ len 4、8、16：8 塊，c_k = a[32b + i + 4k]，每塊 7 個 zeta
    vmov  r0, s11
2:  loadz 6
    add   t0_, r0, #16
    vmov  s8, t0_
3:  load8 16
    gs3
    store8 16
    vmov  t0_, s8
    cmp   r0, t0_
    bne   3b
    add   r0, r0, #112
    vmov  t0_, s9
    cmp   r0, t0_
    bne   2b

    @ len 32、64、128：c_k = a[i + 32k]
    @ 最後一層順便乘 f：a = mont(f · (a + b))，b = mont(f' · (a − b))；s6 = f' = mont(f · zeta_128)，s7 = f
    vmov  r0, s11
    loadz 7
    add   t0_, r0, #128
    vmov  s8, t0_
4:  load8 128
    gs3
    z 7
.irp c, r4, r5, r6, r7
    smull t0_, \c, \c, zp_          @ c:t0 = c · f
    mul   t1_, t0_, qinv
    smlal t0_, \c, t1_, q           @ c = mont(c · f)
.endr
    store8 128
    vmov  t0_, s8
    cmp   r0, t0_
    bne   4b

    pop   {r4-r11, pc}
.size DILITHIUM_NAMESPACE(invntt_tomont), .-DILITHIUM_NAMESPACE(invntt_tomont)

.ltorg

#include "ntt_zetas.inc"
