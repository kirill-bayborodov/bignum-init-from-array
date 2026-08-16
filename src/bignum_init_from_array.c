/* ------------------------------------------------------------------ */
/**
 * @file    bignum_init_from_array.c
 * @brief   Эталонная переносимая C-реализация bignum_init_from_array.
 */
/* ------------------------------------------------------------------ */
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "bignum_init_from_array.h"

bignum_init_from_array_status_t bignum_init_from_array(
    bignum_t *restrict dst,
    const uint64_t *restrict src,
    size_t src_len)
{
    if (dst == NULL || src == NULL) {
        return BIGNUM_INIT_FROM_ARRAY_ERROR_NULL_ARG;
    }
    if (src_len > BIGNUM_CAPACITY) {
        return BIGNUM_INIT_FROM_ARRAY_ERROR_OVERFLOW;
    }

    memset(dst->words, 0, sizeof(dst->words));
    dst->len = src_len;

    if (src_len > 0U) {
        memcpy(dst->words, src, src_len * sizeof(src[0]));
    }

    while (dst->len > 0U && dst->words[dst->len - 1U] == UINT64_C(0)) {
        --dst->len;
    }

    return BIGNUM_INIT_FROM_ARRAY_SUCCESS;
}
