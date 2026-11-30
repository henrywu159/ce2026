#include "config.h"

.syntax unified
.cpu cortex-m4
.thumb

#define Q 8380417
#define Qinv 4236238847

.macro SHIFT a
    lsl \a, \a, #13
.endm

@ void poly_shiftl(poly *a)：a[i] <<= 13
@ 名字要跟 poly.h 的 #define 一樣：pqcrystals_dilithium3_ref_poly_shiftl
.global DILITHIUM_NAMESPACE(poly_shiftl)
.type DILITHIUM_NAMESPACE(poly_shiftl), %function
.align 2
DILITHIUM_NAMESPACE(poly_shiftl):
    push  {r4-r11, lr}
    add   r1, r0, #1024

1:
    ldm   r0, {r4-r11}
    SHIFT r4
    SHIFT r5
    SHIFT r6
    SHIFT r7
    SHIFT r8
    SHIFT r9
    SHIFT r10
    SHIFT r11
    stm   r0!, {r4-r11}
    cmp   r0, r1
    bne   1b

    pop   {r4-r11, pc}
.size DILITHIUM_NAMESPACE(poly_shiftl), .-DILITHIUM_NAMESPACE(poly_shiftl)


.macro CADDQ a
    and   r3, r2, \a, asr #31
    add   \a, \a, r3
.endm

.global DILITHIUM_NAMESPACE(poly_caddq)
.type DILITHIUM_NAMESPACE(poly_caddq), %function
.align 2
DILITHIUM_NAMESPACE(poly_caddq):
    push  {r4-r11, lr}
    add   r1, r0, #1024
    movw  r2, #:lower16:Q
    movt  r2, #:upper16:Q

1:
    ldm   r0, {r4-r11}
    CADDQ r4
    CADDQ r5
    CADDQ r6
    CADDQ r7
    CADDQ r8
    CADDQ r9
    CADDQ r10
    CADDQ r11
    stm   r0!, {r4-r11}
    cmp   r0, r1
    bne   1b

    pop   {r4-r11, pc}
.size DILITHIUM_NAMESPACE(poly_caddq), .-DILITHIUM_NAMESPACE(poly_caddq)


.macro REDUCE32 a, t, q
    add   \t, \a, #0x400000
    asr   \t, \t, #23
    mls   \a, \t, \q, \a
.endm

.global DILITHIUM_NAMESPACE(poly_reduce)
.type DILITHIUM_NAMESPACE(poly_reduce), %function
.align 2
DILITHIUM_NAMESPACE(poly_reduce):
    push  {r4-r11, lr}
    add   r1, r0, #1024
    movw  r2, #:lower16:Q
    movt  r2, #:upper16:Q

1:
    ldm   r0, {r4-r11}
    REDUCE32 r4, r3, r2
    REDUCE32 r5, r3, r2
    REDUCE32 r6, r3, r2
    REDUCE32 r7, r3, r2
    REDUCE32 r8, r3, r2
    REDUCE32 r9, r3, r2
    REDUCE32 r10, r3, r2
    REDUCE32 r11, r3, r2
    stm   r0!, {r4-r11}
    cmp   r0, r1
    bne   1b

    pop   {r4-r11, pc}
.size DILITHIUM_NAMESPACE(poly_reduce), .-DILITHIUM_NAMESPACE(poly_reduce)


.macro ADDSUB4 op
    ldm   r1!, {r3-r6}
    ldm   r2!, {r7-r10}
    \op   r3, r3, r7
    \op   r4, r4, r8
    \op   r5, r5, r9
    \op   r6, r6, r10
    stm   r0!, {r3-r6}
.endm

.macro ADDSUB op
    push  {r4-r10, lr}

.rept 64
    ADDSUB4 \op
.endr

    pop   {r4-r10, pc}
.endm

.global DILITHIUM_NAMESPACE(poly_add)
.type DILITHIUM_NAMESPACE(poly_add), %function
.align 2
DILITHIUM_NAMESPACE(poly_add):
    ADDSUB add

.size DILITHIUM_NAMESPACE(poly_add), .-DILITHIUM_NAMESPACE(poly_add)

.global DILITHIUM_NAMESPACE(poly_sub)
.type DILITHIUM_NAMESPACE(poly_sub), %function
.align 2
DILITHIUM_NAMESPACE(poly_sub):
    ADDSUB sub

.size DILITHIUM_NAMESPACE(poly_sub), .-DILITHIUM_NAMESPACE(poly_sub)


.macro MONT_REDUCE a, b, tmp, q, qinv
    smull \tmp, \a, \a, \b
    mul   \b, \tmp, \qinv
    smlal \tmp, \a, \b, \q
.endm

.global DILITHIUM_NAMESPACE(poly_pointwise_montgomery)
.type DILITHIUM_NAMESPACE(poly_pointwise_montgomery), %function
.align 2
DILITHIUM_NAMESPACE(poly_pointwise_montgomery):
    push  {r4-r11, lr}

    movw  r12, #:lower16:Qinv
    movt  r12, #:upper16:Qinv
    movw  lr,  #:lower16:Q
    movt  lr,  #:upper16:Q

.rept 64
    ldm   r1!, {r3-r6}
    ldm   r2!, {r7-r10}
    MONT_REDUCE r3, r7, r11, lr, r12
    MONT_REDUCE r4, r8, r11, lr, r12
    MONT_REDUCE r5, r9, r11, lr, r12
    MONT_REDUCE r6, r10, r11, lr, r12
    stm   r0!, {r3-r6}
.endr

    pop   {r4-r11, pc}
.size DILITHIUM_NAMESPACE(poly_pointwise_montgomery), .-DILITHIUM_NAMESPACE(poly_pointwise_montgomery)