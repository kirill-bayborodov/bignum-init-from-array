/* ------------------------------------------------------------------ */
/**
 * @file    test_bignum_init_from_array.c
 * @brief   Детерминированные тесты bignum_init_from_array.
 */
/* ------------------------------------------------------------------ */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bignum_init_from_array.h"

static void assert_zero_tail(const bignum_t *b, size_t from)
{
    for (size_t i = from; i < BIGNUM_CAPACITY; ++i) {
        assert(b->words[i] == UINT64_C(0));
    }
}

static void test_normal_array(void)
{
    bignum_t b;
    const uint64_t src[] = { UINT64_C(0xAA), UINT64_C(0xBB), UINT64_C(0xCC) };

    assert(bignum_init_from_array(&b, src, 3U) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(b.len == 3U);
    assert(b.words[0] == UINT64_C(0xAA));
    assert(b.words[1] == UINT64_C(0xBB));
    assert(b.words[2] == UINT64_C(0xCC));
    assert_zero_tail(&b, 3U);
    puts("test_normal_array: PASSED");
}

static void test_trailing_zero_normalization(void)
{
    bignum_t b;
    const uint64_t src[] = { UINT64_C(0xAA), UINT64_C(0), UINT64_C(0) };

    assert(bignum_init_from_array(&b, src, 3U) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(b.len == 1U);
    assert(b.words[0] == UINT64_C(0xAA));
    assert_zero_tail(&b, 1U);
    puts("test_trailing_zero_normalization: PASSED");
}

static void test_all_zero_array(void)
{
    bignum_t b;
    const uint64_t zeros[5] = { 0 };

    assert(bignum_init_from_array(&b, zeros, 5U) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(b.len == 0U);
    assert_zero_tail(&b, 0U);
    puts("test_all_zero_array: PASSED");
}

static void test_empty_array(void)
{
    bignum_t b;
    const uint64_t dummy = UINT64_C(0x1234);

    memset(&b, 0xCD, sizeof(b));
    assert(bignum_init_from_array(&b, &dummy, 0U) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(b.len == 0U);
    assert_zero_tail(&b, 0U);
    puts("test_empty_array: PASSED");
}

static void test_null_arguments_preserve_destination(void)
{
    bignum_t before;
    bignum_t after;
    const uint64_t src[] = { UINT64_C(1), UINT64_C(2), UINT64_C(3) };

    memset(&before, 0xCD, sizeof(before));
    after = before;

    assert(bignum_init_from_array(NULL, src, 3U) ==
           BIGNUM_INIT_FROM_ARRAY_ERROR_NULL_ARG);
    assert(bignum_init_from_array(&after, NULL, 0U) ==
           BIGNUM_INIT_FROM_ARRAY_ERROR_NULL_ARG);
    assert(bignum_init_from_array(&after, NULL, 3U) ==
           BIGNUM_INIT_FROM_ARRAY_ERROR_NULL_ARG);
    assert(memcmp(&after, &before, sizeof(after)) == 0);
    puts("test_null_arguments_preserve_destination: PASSED");
}

static void test_overflow_preserves_destination(void)
{
    bignum_t before;
    bignum_t after;
    uint64_t *large = calloc(BIGNUM_CAPACITY + 1U, sizeof(*large));

    assert(large != NULL);
    memset(&before, 0xA5, sizeof(before));
    after = before;

    assert(bignum_init_from_array(&after, large, BIGNUM_CAPACITY + 1U) ==
           BIGNUM_INIT_FROM_ARRAY_ERROR_OVERFLOW);
    assert(memcmp(&after, &before, sizeof(after)) == 0);

    free(large);
    puts("test_overflow_preserves_destination: PASSED");
}

static void test_capacity_boundary(void)
{
    bignum_t b;
    uint64_t full[BIGNUM_CAPACITY];

    for (size_t i = 0; i < BIGNUM_CAPACITY; ++i) {
        full[i] = (uint64_t)i + UINT64_C(1);
    }

    assert(bignum_init_from_array(&b, full, BIGNUM_CAPACITY) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(b.len == BIGNUM_CAPACITY);
    for (size_t i = 0; i < BIGNUM_CAPACITY; ++i) {
        assert(b.words[i] == (uint64_t)i + UINT64_C(1));
    }
    puts("test_capacity_boundary: PASSED");
}

static void test_repeated_initialization(void)
{
    bignum_t b;
    const uint64_t first[] = { UINT64_C(1), UINT64_C(2), UINT64_C(3) };
    const uint64_t second[] = { UINT64_C(7) };

    assert(bignum_init_from_array(&b, first, 3U) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(bignum_init_from_array(&b, second, 1U) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(b.len == 1U && b.words[0] == UINT64_C(7));
    assert_zero_tail(&b, 1U);
    puts("test_repeated_initialization: PASSED");
}

int main(void)
{
    puts("--- Starting deterministic bignum_init_from_array tests ---");
    test_normal_array();
    test_trailing_zero_normalization();
    test_all_zero_array();
    test_empty_array();
    test_null_arguments_preserve_destination();
    test_overflow_preserves_destination();
    test_capacity_boundary();
    test_repeated_initialization();
    puts("--- All deterministic bignum_init_from_array tests passed ---");
    return 0;
}
