.syntax unified
.cpu cortex-m4
.thumb

@ void select_proj_niels  (group_ge_proj_niels *r,   const group_ge_proj_niels table[8],   signed char d)
@ void select_affine_niels(group_ge_affine_niels *r, const group_ge_affine_niels table[8], signed char d)
@
@ r = table[|d|-1]，d < 0 時取負，d == 0 時是單位元。constant time：8 項全部都讀，沒有分支。
@
@ r0, r3, r12, lr : 從表讀進來的 4 個 word     r1 : 表的指標     r2 : 目前的 mask
@ r4-r11          : 累加器（一個座標，8 個 word）
@ s0-s7           : 第 1-8 項的 mask（|d| == j 時全 1，否則 0）    s8 : d 的正負（負的全 1，否則 0）
@ [sp]            : 下一個座標要寫到哪裡       [sp, #4] : r

@ s 暫存器裡的 mask -> GE flag。全 1：GE = 1111，sel 拿第一個；0：GE = 0000，sel 拿第二個。
@ r2 會被改掉，原本的 mask 還在 s 暫存器。
.macro SET_GE mask
    vmov  r2, \mask
    uadd8 r2, r2, r2
.endm

@ s(j-1) = (|d| == j) ? 全 1 : 0，r2 = |d|
.macro ENTRY_MASK s, j
    eor   r12, r2, #\j
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  \s, r12
.endm

@ 處理表裡的一項：GE 有設就把累加器換成這一項的這個座標。r1 前進到下一項的同一個座標。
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

@ 一個座標：累加器先放單位元的值（init, 0, ..., 0），掃完 8 項才寫回一次。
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

@ d < 0 時對調 r[0..3] 和 r[8..11]（y-x 和 x+y 的一半），r0、r1 各前進 16。要先 SET_GE s8。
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

@ r4-r11 減掉 r3
.macro SUB_R3
    subs  r4, r4, r3
    .irp r, r5, r6, r7, r8, r9, r10, r11
    sbcs  \r, \r, #0
    .endr
.endm

@ d < 0 時 x = -x mod p：~x - 37 = 2^256 - 38 - x，有借位再減 38。d >= 0 時 r2 = 0，等於沒做。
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
    sbc   r3, r3, r3                    @ 有借位：全 1
    and   r3, r3, #38
    SUB_R3
    stm   r0, {r4-r11}
.endm

@ size = 一項的 bytes，後面接單位元每個座標的最低 word。最後一個座標是 T，要變號。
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
select_affine_niels:                    @ (y-x, x+y, 2dxy)，單位元 (1, 1, 0)
    SELECT 96, 1, 1, 0

.global select_proj_niels
.type   select_proj_niels, %function
.p2align 2
select_proj_niels:                      @ (Y-X, Y+X, 2Z, 2dT)，單位元 (1, 1, 2, 0)
    SELECT 128, 1, 1, 2, 0
