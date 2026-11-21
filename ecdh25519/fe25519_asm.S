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

.macro MROW2 i, a0, a1, a2, a3, a4, a5, a6, a7, c1, slo, shi
    ldr   r12, [r1, #4*\i]
    ldr   r2,  [r1, #4*\i+4]
    mov   \c1, #0
    vmov  lr, s0
    umaal \a0, \c1, r12, lr
    vmov  \slo, \a0
    mov   \a0, #0
    umaal \a1, \a0, r2, lr
    vmov  lr, s1
    umaal \a1, \c1, r12, lr
    umaal \a2, \a0, r2, lr
    vmov  lr, s2
    umaal \a2, \c1, r12, lr
    umaal \a3, \a0, r2, lr
    vmov  lr, s3
    umaal \a3, \c1, r12, lr
    umaal \a4, \a0, r2, lr
    vmov  lr, s4
    umaal \a4, \c1, r12, lr
    umaal \a5, \a0, r2, lr
    vmov  lr, s5
    umaal \a5, \c1, r12, lr
    umaal \a6, \a0, r2, lr
    vmov  lr, s6
    umaal \a6, \c1, r12, lr
    umaal \a7, \a0, r2, lr
    vmov  lr, s7
    umaal \a7, \c1, r12, lr         @ 第 i 列先做完，c1 = t[i+8]
    umaal \c1, \a0, r2, lr          @ 第 i+1 列加進 t[i+8]，a0 = t[i+9]
    vmov  \shi, \a1
.endm

.macro REDUCTION
    mov   r12, #38
    mov   lr, #0
    vmov  r4, s8
    umaal r4, lr, r5, r12
    vmov  r5, s9
    umaal r5, lr, r6, r12
    vmov  r6, s10
    umaal r6, lr, r7, r12
    vmov  r7, s11
    umaal r7, lr, r8, r12
    vmov  r8, s12
    umaal r8, lr, r9, r12
    vmov  r9, s13
    umaal r9, lr, r10, r12
    vmov  r10, s14
    umaal r10, lr, r11, r12
    vmov  r11, s15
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
    vldm  r2, {s0-s7}

    mov   r3, #0
    mov   r4, #0
    mov   r5, #0
    mov   r6, #0
    mov   r7, #0
    mov   r8, #0
    mov   r9, #0
    mov   r10, #0
    mov   r11, #0

    MROW2 0, r6, r7, r8, r9, r10, r11, r3, r4, r5, s8, s9
    MROW2 2, r8, r9, r10, r11, r3, r4, r5, r6, r7, s10, s11
    MROW2 4, r10, r11, r3, r4, r5, r6, r7, r8, r9, s12, s13
    MROW2 6, r3, r4, r5, r6, r7, r8, r9, r10, r11, s14, s15

    @ r5-r11, r3 = t[8-15]
    @ s8-s15 = t[0-7]
    REDUCTION

    stm   r0, {r4-r11}
    pop   {r4-r11, pc}

fe25519_square:
    push  {r4-r11, lr}
    vldm   r1, {s0-s7}

    mov   r3, #0
    mov   r4, #0
    mov   r5, #0
    mov   r6, #0
    mov   r7, #0
    mov   r8, #0
    mov   r9, #0
    mov   r10, #0
    mov   r11, #0

    vmov  r12, s0
    mov   r5, #0
    vmov  lr, s1
    umaal r7, r5, r12, lr
    vmov  lr, s2
    umaal r8, r5, r12, lr
    vmov  lr, s3
    umaal r9, r5, r12, lr
    vmov  lr, s4
    umaal r10, r5, r12, lr
    vmov  lr, s5
    umaal r11, r5, r12, lr
    vmov  lr, s6
    umaal r3, r5, r12, lr
    vmov  lr, s7
    umaal r4, r5, r12, lr
    vmov  s8, r6

    vmov  r12, s1
    mov   r6, #0
    vmov  lr, s2
    umaal r9, r6, r12, lr
    vmov  lr, s3
    umaal r10, r6, r12, lr
    vmov  lr, s4
    umaal r11, r6, r12, lr
    vmov  lr, s5
    umaal r3, r6, r12, lr
    vmov  lr, s6
    umaal r4, r6, r12, lr
    vmov  lr, s7
    umaal r5, r6, r12, lr
    vmov  s9, r7

    vmov  r12, s2
    mov   r7, #0
    vmov  lr, s3
    umaal r11, r7, r12, lr
    vmov  lr, s4
    umaal r3, r7, r12, lr
    vmov  lr, s5
    umaal r4, r7, r12, lr
    vmov  lr, s6
    umaal r5, r7, r12, lr
    vmov  lr, s7
    umaal r6, r7, r12, lr
    vmov  s10, r8

    vmov  r12, s3
    mov   r8, #0
    vmov  lr, s4
    umaal r4, r8, r12, lr
    vmov  lr, s5
    umaal r5, r8, r12, lr
    vmov  lr, s6
    umaal r6, r8, r12, lr
    vmov  lr, s7
    umaal r7, r8, r12, lr
    vmov  s11, r9

    vmov  r12, s4
    mov   r9, #0
    vmov  lr, s5
    umaal r6, r9, r12, lr
    vmov  lr, s6
    umaal r7, r9, r12, lr
    vmov  lr, s7
    umaal r8, r9, r12, lr
    vmov  s12, r10

    vmov  r12, s5
    mov   r10, #0
    vmov  lr, s6
    umaal r8, r10, r12, lr
    vmov  lr, s7
    umaal r9, r10, r12, lr
    vmov  s13, r11

    vmov  r12, s6
    mov   r11, #0
    vmov  lr, s7
    umaal r10, r11, r12, lr
    vmov  s14, r3

    mov   r3, #0
    vmov  s15, r4

    mov   r2, #0
    mov   lr, #0
    vmov  r4, s8
    vmov  r1, s9
    adds  r1, r1, r1
    vmov  r12, s0
    umaal r4, lr, r12, r12
    umaal r1, lr, r2, r2
    vmov  s8, r4
    vmov  s9, r1

    vmov  r4, s10
    vmov  r1, s11
    adcs  r4, r4, r4
    adcs  r1, r1, r1
    vmov  r12, s1
    umaal r4, lr, r12, r12
    umaal r1, lr, r2, r2
    vmov  s10, r4
    vmov  s11, r1

    vmov  r4, s12
    vmov  r1, s13
    adcs  r4, r4, r4
    adcs  r1, r1, r1
    vmov  r12, s2
    umaal r4, lr, r12, r12
    umaal r1, lr, r2, r2
    vmov  s12, r4
    vmov  s13, r1

    vmov  r4, s14
    vmov  r1, s15
    adcs  r4, r4, r4
    adcs  r1, r1, r1
    vmov  r12, s3
    umaal r4, lr, r12, r12
    umaal r1, lr, r2, r2
    vmov  s14, r4
    vmov  s15, r1

    adcs  r5, r5, r5
    adcs  r6, r6, r6
    vmov  r12, s4
    umaal r5, lr, r12, r12
    umaal r6, lr, r2, r2

    adcs  r7, r7, r7
    adcs  r8, r8, r8
    vmov  r12, s5
    umaal r7, lr, r12, r12
    umaal r8, lr, r2, r2

    adcs  r9, r9, r9
    adcs  r10, r10, r10
    vmov  r12, s6
    umaal r9, lr, r12, r12
    umaal r10, lr, r2, r2

    adcs  r11, r11, r11
    adcs  r3, r3, r3
    vmov  r12, s7
    umaal r11, lr, r12, r12
    umaal r3, lr, r2, r2

    @ r5-r11, r3 = t[8-15]
    @ s8-s15 = t[0-7]
    REDUCTION

    stm   r0, {r4-r11}
    pop   {r4-r11, pc}
