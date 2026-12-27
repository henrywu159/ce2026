.syntax unified
.cpu cortex-m4
.thumb

@ select(r, table, d)：r = table[|d|-1]，d < 0 時取負，d == 0 時是單位元。
@ constant time：8 項全部都讀，沒有分支。
@
@ r1 : 表的指標     r4-r11 : 目前的座標     [sp] : 下一個座標寫到哪裡     [sp, #4] : r
@ s0-s7 : 第 1-8 項的 mask（|d| == j 時全 1，否則 0）     s8 : d < 0 時全 1，否則 0

@ mask 全 1：sel 拿第一個；0：sel 拿第二個。
.macro SET_GE mask
    vmov  r2, \mask
    uadd8 r2, r2, r2
.endm

@ s = (r2 == j) ? 全 1 : 0
.macro ENTRY_MASK s, j
    eor   r12, r2, #\j
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  \s, r12
.endm

.macro SCAN_ENTRY mask, size
    SET_GE \mask
    ldm   r1!, {r0, r3, r12, lr}
    sel   r4, r0, r4
    sel   r5, r3, r5
    sel   r6, r12, r6
    sel   r7, lr, r7
    ldm   r1, {r0, r3, r12, lr}
    sel   r8, r0, r8
    sel   r9, r3, r9
    sel   r10, r12, r10
    sel   r11, lr, r11
    add   r1, r1, #(\size - 16)
.endm

@ 一個座標：從單位元的值（init, 0, ..., 0）開始，掃完 8 項才寫回。
.macro SELECT_COORD init, size
    mov   r4, #\init
    .irp r, r5, r6, r7, r8, r9, r10, r11
    mov   \r, #0
    .endr

    .irp mask, s0, s1, s2, s3, s4, s5, s6, s7
    SCAN_ENTRY \mask, \size
    .endr

    sub   r1, r1, #(8*\size - 32)       @ 回到第 1 項的下一個座標
    ldr   r0, [sp]
    stm   r0!, {r4-r11}
    str   r0, [sp]
.endm

@ d < 0 時對調 y-x 和 x+y（一次一半）。要先 SET_GE s8。
.macro COND_SWAP4
    ldm   r0, {r4-r7}
    ldm   r1, {r8-r11}
    sel   r2, r8, r4
    sel   r3, r9, r5
    sel   r12, r10, r6
    sel   lr, r11, r7
    sel   r8, r4, r8
    sel   r9, r5, r9
    sel   r10, r6, r10
    sel   r11, r7, r11
    stm   r0!, {r2, r3, r12, lr}
    stm   r1!, {r8-r11}
.endm

.macro SUB_R3
    subs  r4, r4, r3
    .irp r, r5, r6, r7, r8, r9, r10, r11
    sbcs  \r, \r, #0
    .endr
.endm

@ d < 0 時 x = -x mod p：~x - 37 = 2^256 - 38 - x，有借位再減 38。
.macro COND_NEG off
    ldr   r0, [sp, #4]
    add   r0, r0, #\off
    ldm   r0, {r4-r11}
    vmov  r2, s8
    .irp r, r4, r5, r6, r7, r8, r9, r10, r11
    eor   \r, \r, r2
    .endr
    and   r3, r2, #37
    SUB_R3
    sbc   r3, r3, r3
    and   r3, r3, #38
    SUB_R3
    stm   r0, {r4-r11}
.endm

@ size：一項的 bytes；init：單位元每個座標的最低 word
.macro SELECT size, init:vararg
    push  {r4-r11, lr}
    sub   sp, sp, #8
    str   r0, [sp]
    str   r0, [sp, #4]

    sxtb  r2, r2
    asr   r12, r2, #31
    vmov  s8, r12
    eor   r2, r2, r12                   @ r2 = |d|
    sub   r2, r2, r12
    ENTRY_MASK s0, 1
    ENTRY_MASK s1, 2
    ENTRY_MASK s2, 3
    ENTRY_MASK s3, 4
    ENTRY_MASK s4, 5
    ENTRY_MASK s5, 6
    ENTRY_MASK s6, 7
    ENTRY_MASK s7, 8

    .irp i, \init
    SELECT_COORD \i, \size
    .endr

    SET_GE s8
    ldr   r0, [sp, #4]
    add   r1, r0, #32
    COND_SWAP4
    COND_SWAP4
    COND_NEG (\size - 32)

    add   sp, sp, #8
    pop   {r4-r11, pc}
.endm

.global select_affine_niels
.type   select_affine_niels, %function
.p2align 2
select_affine_niels:                    @ (y-x, x+y, 2dxy)
    SELECT 96, 1, 1, 0

.global select_proj_niels
.type   select_proj_niels, %function
.p2align 2
select_proj_niels:                      @ (Y-X, Y+X, 2Z, 2dT)
    SELECT 128, 1, 1, 2, 0
