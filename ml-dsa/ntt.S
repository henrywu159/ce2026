@ ntt.S — 第 2 版：合併層（AHKS22 §4.1 的 3-3-2 切法），見 note/howto/steps/11、12
@
@   void ntt(int32_t a[256]);             正轉，跟 ntt_ref 逐係數一樣
@   void invntt_tomont(int32_t a[256]);   逆轉＋乘 2^32，跟 invntt_tomont_ref 同餘、|a| < q
@
@ 想法：一層一層做的話，每一層都要把 256 個係數 load 一次、store 一次（8 層共 2048 次 load）。
@ 改成「一次 load 8 個係數到 r4–r11，在暫存器裡連做 3 層，再 store 回去」，
@ 8 層只要 3 趟，load／store 少了大約 3/8。zeta 先用 vldm 搬到 s0–s7，要用時 vmov（1 cycle）。
@
@ 正轉：pass 1 = layer 1–3（len 128, 64, 32），pass 2 = layer 4–6（len 16, 8, 4），
@       pass 3 = layer 7–8（len 2, 1）
@ 逆轉：pass A = len 1, 2；pass B = len 4, 8, 16；pass C = len 32, 64, 128，最後的 ×f 併進 pass C
@
@ zeta 表由 tools/verify_math.py 產生（ntt_zetas.inc），順序就是下面讀的順序。

#include "config.h"

.syntax unified
.cpu cortex-m4
.thumb

#define Q        8380417            /* 0x007FE001 */
#define NEG_QINV 0xFC7FDFFF         /* −q⁻¹ mod 2^32 */

@ ---------------------------------------------------------------- 暫存器分配
@ r0      係數指標                       r1      現在用的 zeta
@ r2, r3  乘法的暫存（也拿來算迴圈終點） r4–r11  8 個係數 c0..c7
@ r12     q                              lr      −q⁻¹（push 過了，可以當一般暫存器）
@ s0–s7   這一趟要用的 zeta              s8      內層迴圈的終點
@ s9      a + 1024                       s10     zeta 表指標
@ s11     a 的開頭
@ 14 個整數暫存器全部用完，所以迴圈終點、表指標都放在 s 暫存器。
@ 只用 s0–s15（caller-saved），不用 vpush。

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

@ 從 s 暫存器拿 zeta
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

@ 正轉的 3 層（c0..c7 = r4..r11，zeta 在 s0..s6）
.macro ct3
    z 0                             @ 第 1 層：距離 4
    ct_bfly r4, r8
    ct_bfly r5, r9
    ct_bfly r6, r10
    ct_bfly r7, r11
    z 1                             @ 第 2 層：距離 2，兩組
    ct_bfly r4, r6
    ct_bfly r5, r7
    z 2
    ct_bfly r8, r10
    ct_bfly r9, r11
    z 3                             @ 第 3 層：距離 1，四組
    ct_bfly r4, r5
    z 4
    ct_bfly r6, r7
    z 5
    ct_bfly r8, r9
    z 6
    ct_bfly r10, r11
.endm

.macro ct2
    z 0                             @ layer 7（距離 2）
    ct_bfly r4, r6
    ct_bfly r5, r7
    z 1
    ct_bfly r8, r10
    ct_bfly r9, r11
    z 2                             @ layer 8（距離 1）
    ct_bfly r4, r5
    z 3
    ct_bfly r6, r7
    z 4
    ct_bfly r8, r9
    z 5
    ct_bfly r10, r11
.endm

@ 逆轉的「前 2 層」（距離 1、2），zeta 在 s0..s5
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
    z 6                             @ len 16：距離 4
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
    vmov  s11, r0                   @ a 的開頭
    add   t0_, r0, #1024
    vmov  s9, t0_                   @ a + 1024
.endm

@ ================================================================ 正轉
.global DILITHIUM_NAMESPACE(ntt)
.type DILITHIUM_NAMESPACE(ntt), %function
.align 2
DILITHIUM_NAMESPACE(ntt):
    setup ntt_zetas

    @ ---- pass 1：layer 1–3。c_k = a[i + 32k]（間距 128 bytes），i = 0..31，同一組 7 個 zeta
    loadz 6
    add   t0_, r0, #128
    vmov  s8, t0_
1:  load8 128
    ct3
    store8 128
    vmov  t0_, s8
    cmp   r0, t0_
    bne   1b

    @ ---- pass 2：layer 4–6。8 塊，每塊 32 個係數；c_k = a[32b + i + 4k]（間距 16 bytes），i = 0..3
    vmov  r0, s11
2:  loadz 6                         @ 每一塊換 7 個 zeta
    add   t0_, r0, #16
    vmov  s8, t0_
3:  load8 16
    ct3
    store8 16
    vmov  t0_, s8
    cmp   r0, t0_
    bne   3b
    add   r0, r0, #112              @ 這塊做完 r0 只前進了 16，跳到下一塊（+128）
    vmov  t0_, s9
    cmp   r0, t0_
    bne   2b

    @ ---- pass 3：layer 7–8。連續 8 個係數 = 兩組 4 個；每次 6 個 zeta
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

@ ================================================================ 逆轉
.global DILITHIUM_NAMESPACE(invntt_tomont)
.type DILITHIUM_NAMESPACE(invntt_tomont), %function
.align 2
DILITHIUM_NAMESPACE(invntt_tomont):
    setup invntt_zetas

    @ ---- pass A：len 1、2。連續 8 個係數，每次 6 個 zeta
1:  loadz 5
    ldm   r0, {r4-r11}
    gs2
    stm   r0!, {r4-r11}
    vmov  t0_, s9
    cmp   r0, t0_
    bne   1b

    @ ---- pass B：len 4、8、16。8 塊，c_k = a[32b + i + 4k]（間距 16），每塊 7 個 zeta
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

    @ ---- pass C：len 32、64、128，c_k = a[i + 32k]（間距 128），i = 0..31
    @ zeta：s0..s5；s6 = f' = mont(f · zeta_128)；s7 = f
    @ 最後一層：a = mont(f · (a + b))，b = mont(f' · (a − b))，等於「GS 之後每個係數再 × f」
    vmov  r0, s11
    loadz 7
    add   t0_, r0, #128
    vmov  s8, t0_
4:  load8 128
    gs3
    z 7                             @ f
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
