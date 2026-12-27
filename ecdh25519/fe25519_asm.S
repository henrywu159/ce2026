.syntax unified
.cpu cortex-m4
.thumb
#include "fe_macros.inc"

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

@ FPU-assisted multiplication and squaring: s0-s15 hold temporaries instead of
@ the stack (technique and instruction sequence from E. Lenngren,
@ X25519-Cortex-M4, curve25519-m4f variant, BSD-2-Clause, (c) Emil Lenngren).
@ MUL_FPU: in r1 = &x, r2 = &y; out r0-r7.  SQR_FPU: in/out r0-r7.
@ Both clobber r8-r12, lr (MUL_FPU also r1-r7) and s0-s15 (caller-saved).


.p2align 2
fe25519_mul:
    push  {r0, r4-r11, lr}
    MUL_FPU
    ldr   r8, [sp]
    stm   r8, {r0-r7}
    pop   {r0, r4-r11, pc}


@ Squaring: SQR_FPU（Lenngren，見 fe_macros.inc）。

.global fe25519_square
.type   fe25519_square, %function
.p2align 2
fe25519_square:
    push  {r0, r4-r11, lr}
    ldm   r1, {r0-r7}
    SQR_FPU
    ldr   r8, [sp]
    stm   r8, {r0-r7}
    pop   {r0, r4-r11, pc}

@ r = x^(2^n), n >= 1 (n is public)
.global fe25519_sqr_many
.type   fe25519_sqr_many, %function
.p2align 4
.skip 2
fe25519_sqr_many:
    push  {r0, r2, r3, r4-r11, lr}
    ldm   r1, {r0-r7}
1:
    SQR_FPU
    ldr   r8, [sp, #4]
    subs  r8, r8, #1
    str   r8, [sp, #4]
    bne   1b
    ldr   r8, [sp]
    stm   r8, {r0-r7}
    pop   {r0, r2, r3, r4-r11, pc}

.global fe_mulR
.type   fe_mulR, %function
.p2align 4
fe_mulR:
    push  {lr}
    MUL_FPU
    pop   {pc}

.global fe_sqrR
.type   fe_sqrR, %function
.p2align 4
.skip 2
fe_sqrR:
    push  {lr}
    SQR_FPU
    pop   {pc}

.global fe_addR
.type   fe_addR, %function
.p2align 4
fe_addR:
    ADD_R
    bx    lr

.global fe_subR
.type   fe_subR, %function
.p2align 4
fe_subR:
    SUB_R
    bx    lr
