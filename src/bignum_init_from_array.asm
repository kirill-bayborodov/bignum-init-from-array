; -----------------------------------------------------------------------------
; @file    bignum_init_from_array.asm
; @brief   Инициализация bignum_t из массива uint64_t на x86-64 YASM.
; @details System V ABI: rdi = dst, rsi = src, rdx = src_len.
; -----------------------------------------------------------------------------
; SPDX-License-Identifier: MIT
; -----------------------------------------------------------------------------

default rel
section .text
    align 16
    global bignum_init_from_array

BIGNUM_CAPACITY                         equ 32
BIGNUM_WORD_SIZE                        equ 8
BIGNUM_OFFSET_WORDS                     equ 0
BIGNUM_OFFSET_LEN                       equ BIGNUM_CAPACITY * BIGNUM_WORD_SIZE
BUF_QWORDS                              equ BIGNUM_CAPACITY + 1
BIGNUM_INIT_FROM_ARRAY_SUCCESS          equ 0
BIGNUM_INIT_FROM_ARRAY_ERROR_NULL_ARG   equ -1
BIGNUM_INIT_FROM_ARRAY_ERROR_OVERFLOW   equ -2

; bignum_init_from_array_status_t bignum_init_from_array(
;     bignum_t *dst, const uint64_t *src, size_t src_len)
bignum_init_from_array:
    ; Validate both pointers before any memory access.
    mov     eax, BIGNUM_INIT_FROM_ARRAY_ERROR_NULL_ARG
    test    rdi, rdi
    jz      .ret
    test    rsi, rsi
    jz      .ret

    ; Reject lengths that cannot fit in bignum_t.
    mov     eax, BIGNUM_INIT_FROM_ARRAY_ERROR_OVERFLOW
    cmp     rdx, BIGNUM_CAPACITY
    ja      .ret

    ; Keep the original destination for writing len after rep movsq.
    mov     r8, rdi

    ; Find the normalized number of significant words in src.
    mov     rcx, rdx
    test    rcx, rcx
    jz      .prepare_copy

.scan_loop:
    cmp     qword [rsi + rcx * BIGNUM_WORD_SIZE - BIGNUM_WORD_SIZE], 0
    jne     .prepare_copy
    dec     rcx
    jnz     .scan_loop

.prepare_copy:
    ; Store the normalized length before copying. The following rep stosq
    ; clears all words not copied and the length field itself.
    mov     [r8 + BIGNUM_OFFSET_LEN], rcx
    mov     r9, rcx

    cld
    rep     movsq

    ; rdi now points at dst->words[r9]. Clear the remaining words and len.
    mov     rcx, BUF_QWORDS
    sub     rcx, r9
    xor     eax, eax
    rep     stosq

    ; rep stosq also cleared the length slot; restore normalized len.
    mov     [r8 + BIGNUM_OFFSET_LEN], r9
    xor     eax, eax
    ret

.ret:
    ret
