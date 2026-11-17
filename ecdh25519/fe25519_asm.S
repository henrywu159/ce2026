.syntax unified
.cpu cortex-m4
.thumb

.global fe25519_add
.global fe25519_double
.global fe25519_sub
.global fe25519_mul
.global fe25519_square

.type   fe25519_add, %function
.type   fe25519_double, %function
.type   fe25519_sub, %function
.type   fe25519_mul, %function
.type   fe25519_square, %function
.align 2

fe25519_add:
    push  {r4-r11, lr}
    ldm   r1, {r3-r10}

    ldr   r11, [r2, #0]
    adds  r3, r3, r11
    ldr   r11, [r2, #4]
    adcs  r4, r4, r11
    ldr   r11, [r2, #8]
    adcs  r5, r5, r11
    ldr   r11, [r2, #12]
    adcs  r6, r6, r11
    ldr   r11, [r2, #16]
    adcs  r7, r7, r11
    ldr   r11, [r2, #20]
    adcs  r8, r8, r11
    ldr   r11, [r2, #24]
    adcs  r9, r9, r11
    ldr   r11, [r2, #28]
    adcs  r10, r10, r11

    mov   r12, #0
    adcs  r12, r12, #0
    rsb   r12, r12, #0
    and   r12, r12, #38

    adds  r3, r3, r12
    adcs  r4, r4, #0
    adcs  r5, r5, #0
    adcs  r6, r6, #0
    adcs  r7, r7, #0
    adcs  r8, r8, #0
    adcs  r9, r9, #0
    adcs  r10, r10, #0

    mov   r12, #0
    adcs  r12, r12, #0
    rsb   r12, r12, #0
    and   r12, r12, #38
    adds  r3, r3, r12

    stm   r0, {r3-r10}
    pop   {r4-r11, pc}

fe25519_double:
    push  {r4-r10, lr}
    ldm   r1, {r3-r10}

    adds  r3, r3, r3
    adcs  r4, r4, r4
    adcs  r5, r5, r5
    adcs  r6, r6, r6
    adcs  r7, r7, r7
    adcs  r8, r8, r8
    adcs  r9, r9, r9
    adcs  r10, r10, r10

    mov   r12, #0
    adcs  r12, r12, #0
    rsb   r12, r12, #0
    and   r12, r12, #38

    adds  r3, r3, r12
    adcs  r4, r4, #0
    adcs  r5, r5, #0
    adcs  r6, r6, #0
    adcs  r7, r7, #0
    adcs  r8, r8, #0
    adcs  r9, r9, #0
    adcs  r10, r10, #0

    mov   r12, #0
    adcs  r12, r12, #0
    rsb   r12, r12, #0
    and   r12, r12, #38
    adds  r3, r3, r12

    stm   r0, {r3-r10}
    pop   {r4-r10, pc}

fe25519_sub:
    push  {r4-r11, lr}
    ldm   r1, {r3-r10}

    ldr   r11, [r2, #0]
    subs  r3, r3, r11
    ldr   r11, [r2, #4]
    sbcs  r4, r4, r11
    ldr   r11, [r2, #8]
    sbcs  r5, r5, r11
    ldr   r11, [r2, #12]
    sbcs  r6, r6, r11
    ldr   r11, [r2, #16]
    sbcs  r7, r7, r11
    ldr   r11, [r2, #20]
    sbcs  r8, r8, r11
    ldr   r11, [r2, #24]
    sbcs  r9, r9, r11
    ldr   r11, [r2, #28]
    sbcs  r10, r10, r11

    sbc   r12, r12, r12
    and   r12, r12, #38

    subs  r3, r3, r12
    sbcs  r4, r4, #0
    sbcs  r5, r5, #0
    sbcs  r6, r6, #0
    sbcs  r7, r7, #0
    sbcs  r8, r8, #0
    sbcs  r9, r9, #0
    sbcs  r10, r10, #0

    sbc   r12, r12, r12
    and   r12, r12, #38
    sub   r3, r3, r12

    stm   r0, {r3-r10}
    pop   {r4-r11, pc}

.macro ROW i
    ldr   r12, [r1, #4*\i]
    mov   lr, #0
    ldr   r3, [sp, #4*(\i+0)]
    umaal r3, lr, r12, r4
    str   r3, [sp, #4*(\i+0)]
    ldr   r3, [sp, #4*(\i+1)]
    umaal r3, lr, r12, r5
    str   r3, [sp, #4*(\i+1)]
    ldr   r3, [sp, #4*(\i+2)]
    umaal r3, lr, r12, r6
    str   r3, [sp, #4*(\i+2)]
    ldr   r3, [sp, #4*(\i+3)]
    umaal r3, lr, r12, r7
    str   r3, [sp, #4*(\i+3)]
    ldr   r3, [sp, #4*(\i+4)]
    umaal r3, lr, r12, r8
    str   r3, [sp, #4*(\i+4)]
    ldr   r3, [sp, #4*(\i+5)]
    umaal r3, lr, r12, r9
    str   r3, [sp, #4*(\i+5)]
    ldr   r3, [sp, #4*(\i+6)]
    umaal r3, lr, r12, r10
    str   r3, [sp, #4*(\i+6)]
    ldr   r3, [sp, #4*(\i+7)]
    umaal r3, lr, r12, r11
    str   r3, [sp, #4*(\i+7)]
    str   lr, [sp, #4*(\i+8)]
.endm

.macro REDUCTION
    mov   r12, #38
    mov   lr, #0
    ldr   r4, [sp, #0]
    ldr   r3, [sp, #32]
    umaal r4, lr, r3, r12
    ldr   r5, [sp, #4]
    ldr   r3, [sp, #36]
    umaal r5, lr, r3, r12
    ldr   r6, [sp, #8]
    ldr   r3, [sp, #40]
    umaal r6, lr, r3, r12
    ldr   r7, [sp, #12]
    ldr   r3, [sp, #44]
    umaal r7, lr, r3, r12
    ldr   r8, [sp, #16]
    ldr   r3, [sp, #48]
    umaal r8, lr, r3, r12
    ldr   r9, [sp, #20]
    ldr   r3, [sp, #52]
    umaal r9, lr, r3, r12
    ldr   r10, [sp, #24]
    ldr   r3, [sp, #56]
    umaal r10, lr, r3, r12
    ldr   r11, [sp, #28]
    ldr   r3, [sp, #60]
    umaal r11, lr, r3, r12

    mul   lr, lr, r12
    adds  r4, r4, lr
    adcs  r5, r5, #0
    adcs  r6, r6, #0
    adcs  r7, r7, #0
    adcs  r8, r8, #0
    adcs  r9, r9, #0
    adcs  r10, r10, #0
    adcs  r11, r11, #0

    mov   lr, #0
    adc   lr, lr, #0
    mul   lr, lr, r12
    adds  r4, r4, lr
.endm

fe25519_mul: 
    push  {r4-r11, lr}
    ldm   r2, {r4-r11}
    sub   sp, sp, #64

    ldr   r12, [r1, #0]
    mov   r3, #0
    mov   lr, #0
    umaal r3, lr, r12, r4
    str   r3, [sp, #0]
    mov   r3, #0
    umaal r3, lr, r12, r5
    str   r3, [sp, #4]
    mov   r3, #0
    umaal r3, lr, r12, r6
    str   r3, [sp, #8]
    mov   r3, #0
    umaal r3, lr, r12, r7
    str   r3, [sp, #12]
    mov   r3, #0
    umaal r3, lr, r12, r8
    str   r3, [sp, #16]
    mov   r3, #0
    umaal r3, lr, r12, r9
    str   r3, [sp, #20]
    mov   r3, #0
    umaal r3, lr, r12, r10
    str   r3, [sp, #24]
    mov   r3, #0
    umaal r3, lr, r12, r11
    str   r3, [sp, #28]
    str   lr, [sp, #32]

    ROW 1
    ROW 2
    ROW 3
    ROW 4
    ROW 5
    ROW 6
    ROW 7

    REDUCTION

    stm   r0, {r4-r11}
    add   sp, sp, #64
    pop   {r4-r11, pc}

fe25519_square:
    push  {r4-r11, lr}
    ldm   r1, {r4-r11}
    sub   sp, sp, #64

    @ 交叉項：第 j 列 = x_j * x_0..x_{j-1}，加到 t[j..2j-1]，進位寫到 t[2j]
    @ t[2j-1] 是這列才第一次用到的位置，所以用 mov r3, #0 而不是 ldr
    mov   lr, #0
    mov   r3, #0
    umaal r3, lr, r5, r4
    str   r3, [sp, #4]
    str   lr, [sp, #8]

    mov   lr, #0
    ldr   r3, [sp, #8]
    umaal r3, lr, r6, r4
    str   r3, [sp, #8]
    mov   r3, #0
    umaal r3, lr, r6, r5
    str   r3, [sp, #12]
    str   lr, [sp, #16]

    mov   lr, #0
    ldr   r3, [sp, #12]
    umaal r3, lr, r7, r4
    str   r3, [sp, #12]
    ldr   r3, [sp, #16]
    umaal r3, lr, r7, r5
    str   r3, [sp, #16]
    mov   r3, #0
    umaal r3, lr, r7, r6
    str   r3, [sp, #20]
    str   lr, [sp, #24]

    mov   lr, #0
    ldr   r3, [sp, #16]
    umaal r3, lr, r8, r4
    str   r3, [sp, #16]
    ldr   r3, [sp, #20]
    umaal r3, lr, r8, r5
    str   r3, [sp, #20]
    ldr   r3, [sp, #24]
    umaal r3, lr, r8, r6
    str   r3, [sp, #24]
    mov   r3, #0
    umaal r3, lr, r8, r7
    str   r3, [sp, #28]
    str   lr, [sp, #32]

    mov   lr, #0
    ldr   r3, [sp, #20]
    umaal r3, lr, r9, r4
    str   r3, [sp, #20]
    ldr   r3, [sp, #24]
    umaal r3, lr, r9, r5
    str   r3, [sp, #24]
    ldr   r3, [sp, #28]
    umaal r3, lr, r9, r6
    str   r3, [sp, #28]
    ldr   r3, [sp, #32]
    umaal r3, lr, r9, r7
    str   r3, [sp, #32]
    mov   r3, #0
    umaal r3, lr, r9, r8
    str   r3, [sp, #36]
    str   lr, [sp, #40]

    mov   lr, #0
    ldr   r3, [sp, #24]
    umaal r3, lr, r10, r4
    str   r3, [sp, #24]
    ldr   r3, [sp, #28]
    umaal r3, lr, r10, r5
    str   r3, [sp, #28]
    ldr   r3, [sp, #32]
    umaal r3, lr, r10, r6
    str   r3, [sp, #32]
    ldr   r3, [sp, #36]
    umaal r3, lr, r10, r7
    str   r3, [sp, #36]
    ldr   r3, [sp, #40]
    umaal r3, lr, r10, r8
    str   r3, [sp, #40]
    mov   r3, #0
    umaal r3, lr, r10, r9
    str   r3, [sp, #44]
    str   lr, [sp, #48]

    mov   lr, #0
    ldr   r3, [sp, #28]
    umaal r3, lr, r11, r4
    str   r3, [sp, #28]
    ldr   r3, [sp, #32]
    umaal r3, lr, r11, r5
    str   r3, [sp, #32]
    ldr   r3, [sp, #36]
    umaal r3, lr, r11, r6
    str   r3, [sp, #36]
    ldr   r3, [sp, #40]
    umaal r3, lr, r11, r7
    str   r3, [sp, #40]
    ldr   r3, [sp, #44]
    umaal r3, lr, r11, r8
    str   r3, [sp, #44]
    ldr   r3, [sp, #48]
    umaal r3, lr, r11, r9
    str   r3, [sp, #48]
    mov   r3, #0
    umaal r3, lr, r11, r10
    str   r3, [sp, #52]
    str   lr, [sp, #56]

    @ 交叉項乘 2：t[1..14] 左移 1 bit，t[15] = 進位（t[0] 視為 0，下面直接用）
    ldr   r3, [sp, #4]
    adds  r3, r3, r3
    str   r3, [sp, #4]
    ldr   r3, [sp, #8]
    adcs  r3, r3, r3
    str   r3, [sp, #8]
    ldr   r3, [sp, #12]
    adcs  r3, r3, r3
    str   r3, [sp, #12]
    ldr   r3, [sp, #16]
    adcs  r3, r3, r3
    str   r3, [sp, #16]
    ldr   r3, [sp, #20]
    adcs  r3, r3, r3
    str   r3, [sp, #20]
    ldr   r3, [sp, #24]
    adcs  r3, r3, r3
    str   r3, [sp, #24]
    ldr   r3, [sp, #28]
    adcs  r3, r3, r3
    str   r3, [sp, #28]
    ldr   r3, [sp, #32]
    adcs  r3, r3, r3
    str   r3, [sp, #32]
    ldr   r3, [sp, #36]
    adcs  r3, r3, r3
    str   r3, [sp, #36]
    ldr   r3, [sp, #40]
    adcs  r3, r3, r3
    str   r3, [sp, #40]
    ldr   r3, [sp, #44]
    adcs  r3, r3, r3
    str   r3, [sp, #44]
    ldr   r3, [sp, #48]
    adcs  r3, r3, r3
    str   r3, [sp, #48]
    ldr   r3, [sp, #52]
    adcs  r3, r3, r3
    str   r3, [sp, #52]
    ldr   r3, [sp, #56]
    adcs  r3, r3, r3
    str   r3, [sp, #56]
    mov   r3, #0
    adc   r3, r3, #0
    str   r3, [sp, #60]

    @ 對角項：t[2i], t[2i+1] += x_i^2，lr 當作 i 之間的進位
    mov   lr, #0
    mov   r3, #0
    umaal r3, lr, r4, r4
    str   r3, [sp, #0]
    ldr   r3, [sp, #4]
    adds  r3, r3, lr
    str   r3, [sp, #4]
    mov   lr, #0
    adc   lr, lr, #0
    ldr   r3, [sp, #8]
    umaal r3, lr, r5, r5
    str   r3, [sp, #8]
    ldr   r3, [sp, #12]
    adds  r3, r3, lr
    str   r3, [sp, #12]
    mov   lr, #0
    adc   lr, lr, #0
    ldr   r3, [sp, #16]
    umaal r3, lr, r6, r6
    str   r3, [sp, #16]
    ldr   r3, [sp, #20]
    adds  r3, r3, lr
    str   r3, [sp, #20]
    mov   lr, #0
    adc   lr, lr, #0
    ldr   r3, [sp, #24]
    umaal r3, lr, r7, r7
    str   r3, [sp, #24]
    ldr   r3, [sp, #28]
    adds  r3, r3, lr
    str   r3, [sp, #28]
    mov   lr, #0
    adc   lr, lr, #0
    ldr   r3, [sp, #32]
    umaal r3, lr, r8, r8
    str   r3, [sp, #32]
    ldr   r3, [sp, #36]
    adds  r3, r3, lr
    str   r3, [sp, #36]
    mov   lr, #0
    adc   lr, lr, #0
    ldr   r3, [sp, #40]
    umaal r3, lr, r9, r9
    str   r3, [sp, #40]
    ldr   r3, [sp, #44]
    adds  r3, r3, lr
    str   r3, [sp, #44]
    mov   lr, #0
    adc   lr, lr, #0
    ldr   r3, [sp, #48]
    umaal r3, lr, r10, r10
    str   r3, [sp, #48]
    ldr   r3, [sp, #52]
    adds  r3, r3, lr
    str   r3, [sp, #52]
    mov   lr, #0
    adc   lr, lr, #0
    ldr   r3, [sp, #56]
    umaal r3, lr, r11, r11
    str   r3, [sp, #56]
    ldr   r3, [sp, #60]
    adds  r3, r3, lr
    str   r3, [sp, #60]
    @ i = 7 的進位一定是 0（x^2 < 2^512），不用處理

    REDUCTION

    stm   r0, {r4-r11}
    add   sp, sp, #64
    pop   {r4-r11, pc}
