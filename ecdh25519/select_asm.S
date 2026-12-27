.syntax unified
.cpu cortex-m4
.thumb

.global select_affine_niels
.type   select_affine_niels, %function
.p2align 2
select_affine_niels:
    push  {r4-r11, lr}
    sub   sp, sp, #8
    str   r0, [sp]
    str   r0, [sp, #4]
    sxtb  r2, r2
    asr   r12, r2, #31
    vmov  s8, r12
    eor   r2, r2, r12
    sub   r2, r2, r12
    eor   r12, r2, #1
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s0, r12
    eor   r12, r2, #2
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s1, r12
    eor   r12, r2, #3
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s2, r12
    eor   r12, r2, #4
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s3, r12
    eor   r12, r2, #5
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s4, r12
    eor   r12, r2, #6
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s5, r12
    eor   r12, r2, #7
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s6, r12
    eor   r12, r2, #8
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s7, r12
    mov   r4, #1
    mov   r5, #0
    mov   r6, #0
    mov   r7, #0
    mov   r8, #0
    mov   r9, #0
    mov   r10, #0
    mov   r11, #0
    vmov  r2, s0
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s1
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s2
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s3
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s4
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s5
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s6
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s7
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    sub   r1, r1, #736
    ldr   r0, [sp]
    stm   r0!, {r4-r11}
    str   r0, [sp]
    mov   r4, #1
    mov   r5, #0
    mov   r6, #0
    mov   r7, #0
    mov   r8, #0
    mov   r9, #0
    mov   r10, #0
    mov   r11, #0
    vmov  r2, s0
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s1
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s2
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s3
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s4
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s5
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s6
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s7
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    sub   r1, r1, #736
    ldr   r0, [sp]
    stm   r0!, {r4-r11}
    str   r0, [sp]
    mov   r4, #0
    mov   r5, #0
    mov   r6, #0
    mov   r7, #0
    mov   r8, #0
    mov   r9, #0
    mov   r10, #0
    mov   r11, #0
    vmov  r2, s0
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s1
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s2
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s3
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s4
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s5
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s6
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    vmov  r2, s7
    uadd8 r2, r2, r2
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
    add   r1, r1, #80
    sub   r1, r1, #736
    ldr   r0, [sp]
    stm   r0!, {r4-r11}
    str   r0, [sp]
    vmov  r2, s8
    uadd8 r2, r2, r2
    ldr   r0, [sp, #4]
    add   r1, r0, #32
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
    ldr   r0, [sp, #4]
    add   r0, r0, #64
    ldm   r0, {r4-r11}
    vmov  r2, s8
    eor   r4, r4, r2
    eor   r5, r5, r2
    eor   r6, r6, r2
    eor   r7, r7, r2
    eor   r8, r8, r2
    eor   r9, r9, r2
    eor   r10, r10, r2
    eor   r11, r11, r2
    and   r3, r2, #37
    subs  r4, r4, r3
    sbcs  r5, r5, #0
    sbcs  r6, r6, #0
    sbcs  r7, r7, #0
    sbcs  r8, r8, #0
    sbcs  r9, r9, #0
    sbcs  r10, r10, #0
    sbcs  r11, r11, #0
    sbc   r3, r3, r3
    and   r3, r3, #38
    subs  r4, r4, r3
    sbcs  r5, r5, #0
    sbcs  r6, r6, #0
    sbcs  r7, r7, #0
    sbcs  r8, r8, #0
    sbcs  r9, r9, #0
    sbcs  r10, r10, #0
    sbcs  r11, r11, #0
    stm   r0, {r4-r11}
    add   sp, sp, #8
    pop   {r4-r11, pc}

.global select_proj_niels
.type   select_proj_niels, %function
.p2align 2
select_proj_niels:
    push  {r4-r11, lr}
    sub   sp, sp, #8
    str   r0, [sp]
    str   r0, [sp, #4]
    sxtb  r2, r2
    asr   r12, r2, #31
    vmov  s8, r12
    eor   r2, r2, r12
    sub   r2, r2, r12
    eor   r12, r2, #1
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s0, r12
    eor   r12, r2, #2
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s1, r12
    eor   r12, r2, #3
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s2, r12
    eor   r12, r2, #4
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s3, r12
    eor   r12, r2, #5
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s4, r12
    eor   r12, r2, #6
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s5, r12
    eor   r12, r2, #7
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s6, r12
    eor   r12, r2, #8
    sub   r12, r12, #1
    asr   r12, r12, #31
    vmov  s7, r12
    mov   r4, #1
    mov   r5, #0
    mov   r6, #0
    mov   r7, #0
    mov   r8, #0
    mov   r9, #0
    mov   r10, #0
    mov   r11, #0
    vmov  r2, s0
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s1
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s2
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s3
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s4
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s5
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s6
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s7
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    sub   r1, r1, #992
    ldr   r0, [sp]
    stm   r0!, {r4-r11}
    str   r0, [sp]
    mov   r4, #1
    mov   r5, #0
    mov   r6, #0
    mov   r7, #0
    mov   r8, #0
    mov   r9, #0
    mov   r10, #0
    mov   r11, #0
    vmov  r2, s0
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s1
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s2
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s3
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s4
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s5
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s6
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s7
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    sub   r1, r1, #992
    ldr   r0, [sp]
    stm   r0!, {r4-r11}
    str   r0, [sp]
    mov   r4, #2
    mov   r5, #0
    mov   r6, #0
    mov   r7, #0
    mov   r8, #0
    mov   r9, #0
    mov   r10, #0
    mov   r11, #0
    vmov  r2, s0
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s1
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s2
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s3
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s4
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s5
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s6
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s7
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    sub   r1, r1, #992
    ldr   r0, [sp]
    stm   r0!, {r4-r11}
    str   r0, [sp]
    mov   r4, #0
    mov   r5, #0
    mov   r6, #0
    mov   r7, #0
    mov   r8, #0
    mov   r9, #0
    mov   r10, #0
    mov   r11, #0
    vmov  r2, s0
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s1
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s2
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s3
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s4
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s5
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s6
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    vmov  r2, s7
    uadd8 r2, r2, r2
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
    add   r1, r1, #112
    sub   r1, r1, #992
    ldr   r0, [sp]
    stm   r0!, {r4-r11}
    str   r0, [sp]
    vmov  r2, s8
    uadd8 r2, r2, r2
    ldr   r0, [sp, #4]
    add   r1, r0, #32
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
    ldr   r0, [sp, #4]
    add   r0, r0, #96
    ldm   r0, {r4-r11}
    vmov  r2, s8
    eor   r4, r4, r2
    eor   r5, r5, r2
    eor   r6, r6, r2
    eor   r7, r7, r2
    eor   r8, r8, r2
    eor   r9, r9, r2
    eor   r10, r10, r2
    eor   r11, r11, r2
    and   r3, r2, #37
    subs  r4, r4, r3
    sbcs  r5, r5, #0
    sbcs  r6, r6, #0
    sbcs  r7, r7, #0
    sbcs  r8, r8, #0
    sbcs  r9, r9, #0
    sbcs  r10, r10, #0
    sbcs  r11, r11, #0
    sbc   r3, r3, r3
    and   r3, r3, #38
    subs  r4, r4, r3
    sbcs  r5, r5, #0
    sbcs  r6, r6, #0
    sbcs  r7, r7, #0
    sbcs  r8, r8, #0
    sbcs  r9, r9, #0
    sbcs  r10, r10, #0
    sbcs  r11, r11, #0
    stm   r0, {r4-r11}
    add   sp, sp, #8
    pop   {r4-r11, pc}
