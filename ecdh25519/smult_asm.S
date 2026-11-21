.syntax unified
.cpu cortex-m4
.thumb
.text

.global select_proj_niels
.global select_affine_niels
.type   select_proj_niels, %function
.type   select_affine_niels, %function

.macro CMOV dst, src, mask
    eor   lr, \dst, \src
    and   lr, lr, \mask
    eor   \dst, \dst, lr
.endm

.macro CSWAP x, y, mask
    eor   lr, \x, \y
    and   lr, lr, \mask
    eor   \x, \x, lr
    eor   \y, \y, lr
.endm

.macro CHUNK size, c
    .if (\c == 0) || (\c == 2)
    mov   r4, #1
    .elseif (\c == 4) && (\size == 128)
    mov   r4, #2
    .else
    mov   r4, #0
    .endif
    mov   r5, #0
    mov   r6, #0
    mov   r7, #0

    .irp j, 1, 2, 3, 4, 5, 6, 7, 8
    eor   r12, r2, #\j  @ r2 = |d|
    sub   r12, r12, #1
    asr   r12, r12, #31
    ldrd  r8,  r9,  [r1, #((\j-1)*\size + 16*\c)]
    ldrd  r10, r11, [r1, #((\j-1)*\size + 16*\c + 8)]
    CMOV  r4, r8, r12
    CMOV  r5, r9, r12
    CMOV  r6, r10, r12
    CMOV  r7, r11, r12
    .endr

    strd  r4, r5, [r0, #(16*\c)]
    strd  r6, r7, [r0, #(16*\c + 8)]
.endm

.macro SWAP4 k
    ldrd  r4,  r5,  [r0, #(4*\k)]
    ldrd  r6,  r7,  [r0, #(4*\k + 8)]
    ldrd  r8,  r9,  [r0, #(32 + 4*\k)]
    ldrd  r10, r11, [r0, #(32 + 4*\k + 8)]
    CSWAP r4, r8, r3   @ r3 = -1(負) or 0(正)
    CSWAP r5, r9, r3
    CSWAP r6, r10, r3
    CSWAP r7, r11, r3
    strd  r4,  r5,  [r0, #(4*\k)]
    strd  r6,  r7,  [r0, #(4*\k + 8)]
    strd  r8,  r9,  [r0, #(32 + 4*\k)]
    strd  r10, r11, [r0, #(32 + 4*\k + 8)]
.endm

.macro CNEG off
    add   r12, r0, #\off
    ldm   r12, {r4-r11}
    eor   r4,  r4,  r3
    eor   r5,  r5,  r3
    eor   r6,  r6,  r3
    eor   r7,  r7,  r3
    eor   r8,  r8,  r3
    eor   r9,  r9,  r3
    eor   r10, r10, r3
    eor   r11, r11, r3
    and   lr, r3, #37
    subs  r4,  r4,  lr
    sbcs  r5,  r5,  #0
    sbcs  r6,  r6,  #0
    sbcs  r7,  r7,  #0
    sbcs  r8,  r8,  #0
    sbcs  r9,  r9,  #0
    sbcs  r10, r10, #0
    sbcs  r11, r11, #0
    sbc   lr, lr, lr
    and   lr, lr, #38
    sub   r4, r4, lr
    stm   r12, {r4-r11}
.endm

.macro SELECT size
    push  {r4-r11, lr}

    sxtb  r2, r2
    asr   r3, r2, #31
    eor   r2, r2, r3
    sub   r2, r2, r3

    .irp c, 0, 1, 2, 3, 4, 5, 6, 7
    .if (16*\c) < \size
    CHUNK \size, \c
    .endif
    .endr

    SWAP4 0
    SWAP4 4
    CNEG  (\size - 32)

    pop   {r4-r11, pc}
.endm

.align 2
select_proj_niels:
    SELECT 128
.size select_proj_niels, .-select_proj_niels

.align 2
select_affine_niels:
    SELECT 96
.size select_affine_niels, .-select_affine_niels
