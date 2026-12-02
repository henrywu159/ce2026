#include "config.h"

.syntax unified
.cpu cortex-m4
.thumb

#define Q 8380417
#define Qinv 4236238847

.global DILITHIUM_NAMESPACE(polyvecl_pointwise_acc_montgomery)
.type DILITHIUM_NAMESPACE(polyvecl_pointwise_acc_montgomery), %function
.align 2
DILITHIUM_NAMESPACE(polyvecl_pointwise_acc_montgomery):
    push  {r4-r11, lr}
    movw  r3, #:lower16:Q
    movt  r3, #:upper16:Q
    movw  r4, #:lower16:Qinv
    movt  r4, #:upper16:Qinv

.rept 256
    ldr   r7, [r1], #4
    ldr   r8, [r2], #4
    ldr   r9, [r1, #1020]
    ldr   r10, [r2, #1020]
    ldr   r11, [r1, #2044]
    ldr   r12, [r2, #2044]
    smull r5, r6, r7, r8
    smlal r5, r6, r9, r10
    smlal r5, r6, r11, r12
    ldr   r7, [r1, #3068]
    ldr   r8, [r2, #3068]
    ldr   r9, [r1, #4092]
    ldr   r10, [r2, #4092]
    smlal r5, r6, r7, r8
    smlal r5, r6, r9, r10
    mul   r7, r5, r4
    smlal r5, r6, r7, r3
    str   r6, [r0], #4
.endr

    pop   {r4-r11, pc}
.size DILITHIUM_NAMESPACE(polyvecl_pointwise_acc_montgomery), .-DILITHIUM_NAMESPACE(polyvecl_pointwise_acc_montgomery)
