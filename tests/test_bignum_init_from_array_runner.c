/* ------------------------------------------------------------------ */
/**
 * @file    test_bignum_init_from_array_runner.c
 * @brief   Интеграционный runner для bignum_init_from_array.
 */
/* ------------------------------------------------------------------ */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "bignum_init_from_array.h"

int main(void)
{
    bignum_t value;
    const uint64_t source[] = { UINT64_C(0x11), UINT64_C(0x22), UINT64_C(0) };
    const uint64_t one[] = { UINT64_C(1) };

    printf("Running test: test_bignum_init_from_array_runner... ");

    assert(bignum_init_from_array(&value, source, 3U) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(value.len == 2U);
    assert(value.words[0] == UINT64_C(0x11));
    assert(value.words[1] == UINT64_C(0x22));

    assert(bignum_init_from_array(&value, one, 0U) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(value.len == 0U);

    assert(bignum_init_from_array(&value, NULL, 0U) ==
           BIGNUM_INIT_FROM_ARRAY_ERROR_NULL_ARG);
    assert(bignum_init_from_array(NULL, one, 1U) ==
           BIGNUM_INIT_FROM_ARRAY_ERROR_NULL_ARG);

    puts("PASSED");
    return 0;
}
