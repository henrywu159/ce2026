@ MUL_FPU／SQR_FPU：Emil Lenngren 的 X25519-Cortex-M4（curve25519-m4f 版）的
@ field 乘法和平方（指令序列照抄，只改成 macro），原檔的授權如下：
@
@ Curve25519 scalar multiplication
@ Copyright (c) 2017, Emil Lenngren
@
@ All rights reserved.
@
@ Redistribution and use in source and binary forms, with or without modification,
@ are permitted provided that the following conditions are met:
@
@ 1. Redistributions of source code must retain the above copyright notice, this
@    list of conditions and the following disclaimer.
@
@ 2. Redistributions in binary form, except as embedded into a Nordic
@    Semiconductor ASA or Dialog Semiconductor PLC integrated circuit in a product
@    or a software update for such product, must reproduce the above copyright
@    notice, this list of conditions and the following disclaimer in the
@    documentation and/or other materials provided with the distribution.
@
@ THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
@ ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
@ WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
@ DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR
@ ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
@ (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
@ LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
@ ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
@ (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
@ SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

.macro MUL_FPU
    vmov s4,r2
    vldm r1,{s8-s15}
    ldm r2,{r2,r3,r4,r5}
    vmov r0,r10,s8,s9
    umull r6,r1,r2,r0
    umull r7,r12,r3,r0
    umaal r7,r1,r2,r10
    vmov s0,s1,r6,r7
    umull r8,r6,r4,r0
    umaal r8,r1,r3,r10
    umull r9,r7,r5,r0
    umaal r9,r1,r4,r10
    umaal r1,r7,r5,r10
    vmov lr,r0,s10,s11
    umaal r8,r12,r2,lr
    umaal r9,r12,r3,lr
    umaal r1,r12,r4,lr
    umaal r12,r7,r5,lr
    umaal r9,r6,r2,r0
    umaal r1,r6,r3,r0
    umaal r12,r6,r4,r0
    umaal r6,r7,r5,r0
    vmov s2,s3,r8,r9
    vmov r10,lr,s12,s13
    mov r9,#0
    umaal r1,r9,r2,r10
    umaal r12,r9,r3,r10
    umaal r6,r9,r4,r10
    umaal r7,r9,r5,r10
    mov r10,#0
    umaal r12,r10,r2,lr
    umaal r6,r10,r3,lr
    umaal r7,r10,r4,lr
    umaal r9,r10,r5,lr
    vmov r8,s14
    mov lr,#0
    umaal lr,r6,r2,r8
    umaal r7,r6,r3,r8
    umaal r9,r6,r4,r8
    umaal r10,r6,r5,r8
    @ _ _ _ _ _ 6 10 9| 7 | lr 12 1 _ _ _ _
    vmov r8,s15
    mov r11,#0
    umaal r7,r11,r2,r8
    umaal r9,r11,r3,r8
    umaal r10,r11,r4,r8
    umaal r6,r11,r5,r8
    @ _ _ _ _ 11 6 10 9| 7 | lr 12 1 _ _ _ _
    vmov r2,s4
    adds r2,r2,#16
    ldm r2,{r2,r3,r4,r5}
    vmov r8,s8
    movs r0,#0
    umaal r1,r0,r2,r8
    vmov s4,r1
    umaal r12,r0,r3,r8
    umaal lr,r0,r4,r8
    umaal r0,r7,r5,r8
    @ _ _ _ _ 11 6 10 9+7| 0 | lr 12 _ _ _ _ _
    vmov r8,s9
    movs r1,#0
    umaal r12,r1,r2,r8
    vmov s5,r12
    umaal lr,r1,r3,r8
    umaal r0,r1,r4,r8
    umaal r1,r7,r5,r8
    @ _ _ _ _ 11 6 10+7 9+1| 0 | lr _ _ _ _ _ _
    vmov r8,s10
    mov r12,#0
    umaal lr,r12,r2,r8
    vmov s6,lr
    umaal r0,r12,r3,r8
    umaal r1,r12,r4,r8
    umaal r10,r12,r5,r8
    @ _ _ _ _ 11 6+12 10+7 9+1| 0 | _ _ _ _ _ _ _
    vmov r8,s11
    mov lr,#0
    umaal r0,lr,r2,r8
    vmov s7,r0
    umaal r1,lr,r3,r8
    umaal r10,lr,r4,r8
    umaal r6,lr,r5,r8
    @ _ _ _ _ 11+lr 6+12 10+7 9+1| _ | _ _ _ _ _ _ _
    vmov r0,r8,s12,s13
    umaal r1,r9,r2,r0
    vmov s8,r1
    umaal r9,r10,r3,r0
    umaal r10,r6,r4,r0
    umaal r11,r6,r5,r0
    @ _ _ _ 6 11+lr 10+12 9+7 _ | _ | _ _ _ _ _ _ _
    umaal r9,r7,r2,r8
    umaal r10,r7,r3,r8
    umaal r11,r7,r4,r8
    umaal r6,r7,r5,r8
    vmov r0,r8,s14,s15
    umaal r10,r12,r2,r0
    umaal r11,r12,r3,r0
    umaal r6,r12,r4,r0
    umaal r7,r12,r5,r0
    umaal r11,lr,r2,r8
    umaal r6,lr,r3,r8
    umaal lr,r7,r4,r8
    umaal r7,r12,r5,r8
    @ 12 7 lr 6 11 10 9 fpu*9
    @ now reduce
    vmov r4,r5,s7,s8
    movs r3,#38
    mov r8,#0
    umaal r4,r8,r3,r12
    lsl r8,r8,#1
    orr r8,r8,r4, lsr #31
    and r12,r4,#0x7fffffff
    movs r4,#19
    mul r8,r8,r4
    vmov r0,r1,s0,s1
    vmov r2,s2
    umaal r0,r8,r3,r5
    umaal r1,r8,r3,r9
    umaal r2,r8,r3,r10
    mov r9,#38
    vmov r3,r4,s3,s4
    umaal r3,r8,r9,r11
    umaal r4,r8,r9,r6
    vmov r5,r6,s5,s6
    umaal r5,r8,r9,lr
    umaal r6,r8,r9,r7
    add r7,r8,r12
.endm

.macro SQR_FPU
    @ mul 01, 00
    umull r9,r10,r0,r0
    umull r11,r12,r0,r1
    adds r11,r11,r11
    mov lr,#0
    umaal r10,r11,lr,lr
    @ r9 r10 done
    @ r12 carry for 3rd before col
    @ r11+C carry for 3rd final col
    vmov s0,s1,r9,r10
    @ mul 02, 11
    mov r8,#0
    umaal r8,r12,r0,r2
    adcs r8,r8,r8
    umaal r8,r11,r1,r1
    @ r8 done (3rd col)
    @ r12 carry for 4th before col
    @ r11+C carry for 4th final col
    @ mul 03, 12
    umull r9,r10,r0,r3
    umaal r9,r12,r1,r2
    adcs r9,r9,r9
    umaal r9,r11,lr,lr
    @ r9 done (4th col)
    @ r10+r12 carry for 5th before col
    @ r11+C carry for 5th final col
    vmov s2,s3,r8,r9
    @ mul 04, 13, 22
    mov r9,#0
    umaal r9,r10,r0,r4
    umaal r9,r12,r1,r3
    adcs r9,r9,r9
    umaal r9,r11,r2,r2
    @ r9 done (5th col)
    @ r10+r12 carry for 6th before col
    @ r11+C carry for 6th final col
    vmov s4,r9
    @ mul 05, 14, 23
    umull r9,r8,r0,r5
    umaal r9,r10,r1,r4
    umaal r9,r12,r2,r3
    adcs r9,r9,r9
    umaal r9,r11,lr,lr
    @ r9 done (6th col)
    @ r10+r12+r8 carry for 7th before col
    @ r11+C carry for 7th final col
    vmov s5,r9
    @ mul 06, 15, 24, 33
    mov r9,#0
    umaal r9,r8,r1,r5
    umaal r9,r12,r2,r4
    umaal r9,r10,r0,r6
    adcs r9,r9,r9
    umaal r9,r11,r3,r3
    @ r9 done (7th col)
    @ r8+r10+r12 carry for 8th before col
    @ r11+C carry for 8th final col
    vmov s6,r9
    @ mul 07, 16, 25, 34
    umull r0,r9,r0,r7
    umaal r0,r10,r1,r6
    umaal r0,r12,r2,r5
    umaal r0,r8,r3,r4
    adcs r0,r0,r0
    umaal r0,r11,lr,lr
    @ r0 done (8th col)
    @ r9+r8+r10+r12 carry for 9th before col
    @ r11+C carry for 9th final col
    @ mul 17, 26, 35, 44
    umaal r9,r8,r1,r7
    umaal r9,r10,r2,r6
    umaal r12,r9,r3,r5
    adcs r12,r12,r12
    umaal r11,r12,r4,r4
    @ r11 done (9th col)
    @ r8+r10+r9 carry for 10th before col
    @ r12+C carry for 10th final col
    @ mul 27, 36, 45
    umaal r9,r8,r2,r7
    umaal r10,r9,r3,r6
    movs r2,#0
    umaal r10,r2,r4,r5
    adcs r10,r10,r10
    umaal r12,r10,lr,lr
    @ r12 done (10th col)
    @ r8+r9+r2 carry for 11th before col
    @ r10+C carry for 11th final col
    @ mul 37, 46, 55
    umaal r2,r8,r3,r7
    umaal r9,r2,r4,r6
    adcs r9,r9,r9
    umaal r10,r9,r5,r5
    @ r10 done (11th col)
    @ r8+r2 carry for 12th before col
    @ r9+C carry for 12th final col
    @ mul 47, 56
    movs r3,#0
    umaal r3,r8,r4,r7
    umaal r3,r2,r5,r6
    adcs r3,r3,r3
    umaal r9,r3,lr,lr
    @ r9 done (12th col)
    @ r8+r2 carry for 13th before col
    @ r3+C carry for 13th final col
    @ mul 57, 66
    umaal r8,r2,r5,r7
    adcs r8,r8,r8
    umaal r3,r8,r6,r6
    @ r3 done (13th col)
    @ r2 carry for 14th before col
    @ r8+C carry for 14th final col
    @ mul 67
    umull r4,r5,lr,lr
    umaal r4,r2,r6,r7
    adcs r4,r4,r4
    umaal r4,r8,lr,lr
    @ r4 done (14th col)
    @ r2 carry for 15th before col
    @ r8+C carry for 15th final col
    @ mul 77
    adcs r2,r2,r2
    umaal r8,r2,r7,r7
    adcs r2,r2,lr
    @ r8 done (15th col)
    @ r2 done (16th col)
    @ msb -> lsb: r2 r8 r4 r3 r9 r10 r12 r11 r0 s6 s5 s4 s3 s2 s1 s0
    @ lr: 0
    @ now do reduction
    movs r6,#38
    umaal r0,lr,r6,r2
    lsl lr,lr,#1
    orr lr,lr,r0, lsr #31
    and r7,r0,#0x7fffffff
    movs r5,#19
    mul lr,lr,r5
    vmov r0,r1,s0,s1
    umaal r0,lr,r6,r11
    umaal r1,lr,r6,r12
    mov r11,r3
    mov r12,r4
    vmov r2,r3,s2,s3
    vmov r4,r5,s4,s5
    umaal r2,lr,r6,r10
    umaal r3,lr,r6,r9
    umaal r4,lr,r6,r11
    umaal r5,lr,r6,r12
    vmov r6,s6
    mov r12,#38
    umaal r6,lr,r12,r8
    add r7,r7,lr
.endm

@ ADD_R／SUB_R：同樣來自 Lenngren（add 用 19 只折一次；sub 借位就 −38）。
.macro ADD_R
    ldr r0,[r8,#28]
    ldr r4,[r9,#28]
    adds r0,r0,r4
    mov r11,#0
    adc r11,r11,r11
    lsl r11,r11,#1
    add r11,r11,r0, lsr #31
    movs r7,#19
    mul r11,r11,r7
    bic r7,r0,#0x80000000
    ldm r8!,{r0-r3}
    ldm r9!,{r4-r6,r10}
    mov r12,#1
    umaal r0,r11,r12,r4
    umaal r1,r11,r12,r5
    umaal r2,r11,r12,r6
    umaal r3,r11,r12,r10
    ldm r9,{r4-r6}
    ldm r8,{r8-r10}
    umaal r4,r11,r12,r8
    umaal r5,r11,r12,r9
    umaal r6,r11,r12,r10
    add r7,r7,r11
.endm

.macro SUB_R
    ldm r8,{r0-r7}
    ldm r9!,{r8,r10-r12}
    subs r0,r8
    sbcs r1,r10
    sbcs r2,r11
    sbcs r3,r12
    ldm r9,{r8-r11}
    sbcs r4,r8
    sbcs r5,r9
    sbcs r6,r10
    sbcs r7,r11
    @ if subtraction goes below 0, set r8 to -1 and r9 to -38, else set both to 0
    sbc r8,r8
    and r9,r8,#-38
    adds r0,r9
    adcs r1,r8
    adcs r2,r8
    adcs r3,r8
    adcs r4,r8
    adcs r5,r8
    adcs r6,r8
    adcs r7,r8
    @ if the subtraction did not go below 0, we are done and (r8,r9) are set to 0
    @ if the subtraction went below 0 and the addition overflowed, we are done, so set (r8,r9) to 0
    @ if the subtraction went below 0 and the addition did not overflow, we need to add once more
    @ (r8,r9) will be correctly set to (-1,-38) only when r8 was -1 and we don't have a carry,
    @ note that the carry will always be 0 in case (r8,r9) was (0,0) since then there was no real addition
    @ also note that it is extremely unlikely we will need an extra addition:
    @ that can only happen if input1 was slightly >= 0 and input2 was > 2^256-38 (really input2-input1 > 2^256-38)
    @ in that case we currently have 2^256-38 < (r0...r7) < 2^256, so adding -38 will only affect r0
    adcs r8,#0
    and r9,r8,#-38
    adds r0,r9
.endm
