@ ntt_v1.S — 第 1 版：一次做一層，一個 butterfly 一個 macro（教學用，見 note/howto/steps/10、12）
@
@   void ntt_v1(int32_t a[256]);              跟 ntt_ref 逐係數一樣
@   void invntt_tomont_v1(int32_t a[256]);    跟 invntt_tomont_ref 逐係數一樣
@
@ 每個 butterfly 的算術跟 C 完全相同，只是把 montgomery_reduce 的函式呼叫換成 3 條指令。
@ 唯一的例外：乘積的低 32 bit 剛好是 0x80000000 時，結果會差 q（同餘，界限不變），
@ 見 note/howto/learn_montgomery.md §5。

#include "config.h"

.syntax unified
.cpu cortex-m4
.thumb

@ ---------------------------------------------------------------- 常數、暫存器名字
#define Q        8380417            /* 0x007FE001 */
#define NEG_QINV 0xFC7FDFFF         /* −q⁻¹ mod 2^32 */

q     .req r8
qinv  .req r9

@ montgomery：hi:lo = 64-bit 乘積 → hi = 乘積 · 2^−32 mod q，在 (−q, q)
@   m = lo · (−q⁻¹) mod 2^32
@   hi:lo += m · q        → lo 變成 0，hi 就是答案
@ 用 −q⁻¹ 是為了能用 smlal（乘加）；用 q⁻¹ 的話要「減」，M4 沒有 smlsl 這種 64-bit 乘減。

@ Cooley–Tukey butterfly（正轉）：
@   t = mont(zeta · b);  b = a − t;  a = a + t
.macro ct_bfly a, b, zeta, tl, th
    smull \tl, \th, \b, \zeta       @ th:tl = b · zeta（signed 64-bit）
    mul   \b, \tl, qinv             @ m = tl · (−q⁻¹)，只要低 32 bit；b 已經用完，直接拿來放 m
    smlal \tl, \th, \b, q           @ th:tl += m · q  → th = t
    sub   \b, \a, \th               @ b = a − t
    add   \a, \a, \th               @ a = a + t
.endm

@ Gentleman–Sande butterfly（逆轉）：
@   t = a − b;  a = a + b;  b = mont(zeta · t)
.macro gs_bfly a, b, zeta, tl, th
    sub   \tl, \a, \b               @ tl = a − b
    add   \a, \a, \b                @ a = a + b
    smull \tl, \b, \tl, \zeta       @ b:tl = (a − b) · zeta    （RdHi = b；Rn 可以跟 RdLo 相同）
    mul   \th, \tl, qinv            @ m
    smlal \tl, \b, \th, q           @ b:tl += m · q  → b = 答案，不用再 mov
.endm

@ ---------------------------------------------------------------- 正轉
@ r0 = 現在的係數指標 j（每次 +4）      r1 = zeta 表指標      r2 = zeta
@ r3 = 這一組下半部的結束位址          r4 = a[j]           r5 = a[j+len]
@ r6, r7 = 乘法的暫存                  r8 = q              r9 = −q⁻¹
@ r10 = len·4（a[j] 到 a[j+len] 的 byte 距離）            r11 = a 的結尾（a + 1024）
@ r12 = a 的開頭
@ 迴圈次數只跟 len 有關（公開），所以 bne 沒有洩漏任何秘密。

.global DILITHIUM_NAMESPACE(ntt)
.type DILITHIUM_NAMESPACE(ntt), %function
.align 2
DILITHIUM_NAMESPACE(ntt):
    push  {r4-r11, lr}
    movw  q, #:lower16:Q
    movt  q, #:upper16:Q
    movw  qinv, #:lower16:NEG_QINV
    movt  qinv, #:upper16:NEG_QINV
    ldr   r1, =ntt_zetas_v1
    mov   r12, r0
    add   r11, r0, #1024
    mov   r10, #512                 @ len = 128 → 距離 512 bytes

1:  @ ---- 一層（len = 128, 64, …, 1）
    mov   r0, r12                   @ j 從 0 開始
2:  @ ---- 一組（start = 0, 2len, 4len, …），同一組用同一個 zeta
    ldr   r2, [r1], #4              @ zeta = *zp++
    add   r3, r0, r10               @ 這組的上界：start + len
3:  @ ---- 一個 butterfly
    ldr   r4, [r0]                  @ a[j]
    ldr   r5, [r0, r10]             @ a[j+len]
    ct_bfly r4, r5, r2, r6, r7
    str   r5, [r0, r10]
    str   r4, [r0], #4              @ 存 a[j]，然後 j++
    cmp   r0, r3
    bne   3b
    add   r0, r0, r10               @ 跳過下半部（a[j+len] 那一半已經做完）
    cmp   r0, r11
    bne   2b
    lsr   r10, r10, #1              @ len /= 2
    cmp   r10, #2                   @ len = 1 做完之後 r10 會變 2
    bne   1b

    pop   {r4-r11, pc}
.size DILITHIUM_NAMESPACE(ntt), .-DILITHIUM_NAMESPACE(ntt)

@ ---------------------------------------------------------------- 逆轉
@ 暫存器跟正轉一樣；len 從 1 往上（r10 = 4, 8, …, 512）。最後再做一次「每個係數 × f」。

#define F        41978              /* 2^64 / 256 mod q */

.global DILITHIUM_NAMESPACE(invntt_tomont)
.type DILITHIUM_NAMESPACE(invntt_tomont), %function
.align 2
DILITHIUM_NAMESPACE(invntt_tomont):
    push  {r4-r11, lr}
    movw  q, #:lower16:Q
    movt  q, #:upper16:Q
    movw  qinv, #:lower16:NEG_QINV
    movt  qinv, #:upper16:NEG_QINV
    ldr   r1, =invntt_zetas_v1
    mov   r12, r0
    add   r11, r0, #1024
    mov   r10, #4                   @ len = 1

1:  mov   r0, r12
2:  ldr   r2, [r1], #4              @ zeta（表裡已經是 −zetas[k]）
    add   r3, r0, r10
3:  ldr   r4, [r0]
    ldr   r5, [r0, r10]
    gs_bfly r4, r5, r2, r6, r7
    str   r5, [r0, r10]
    str   r4, [r0], #4
    cmp   r0, r3
    bne   3b
    add   r0, r0, r10
    cmp   r0, r11
    bne   2b
    lsl   r10, r10, #1              @ len *= 2
    cmp   r10, #1024                @ len = 128 做完之後 r10 會變 1024
    bne   1b

    @ ---- a[j] = mont(f · a[j])，j = 0..255
    movw  r2, #F
    mov   r0, r12
4:  ldr   r4, [r0]
    smull r6, r4, r4, r2            @ r4:r6 = a · f
    mul   r7, r6, qinv
    smlal r6, r4, r7, q             @ r4 = mont(a · f)
    str   r4, [r0], #4
    cmp   r0, r11
    bne   4b

    pop   {r4-r11, pc}
.size DILITHIUM_NAMESPACE(invntt_tomont), .-DILITHIUM_NAMESPACE(invntt_tomont)

.ltorg

#include "ntt_zetas_v1.inc"
