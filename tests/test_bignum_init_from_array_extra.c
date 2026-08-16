/* ------------------------------------------------------------------ */
/**
 * @file    test_bignum_init_from_array_extra.c
 * @brief   Расширенные и fuzz-style тесты bignum_init_from_array.
 */
/* ------------------------------------------------------------------ */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bignum_init_from_array.h"

typedef struct {
    uint64_t left;
    bignum_t value;
    uint64_t right;
} guarded_bignum_t;

static uint64_t next_value(uint64_t *state)
{
    *state ^= *state << 7;
    *state ^= *state >> 9;
    *state ^= *state << 8;
    return *state;
}

static void poison(bignum_t *b, uint8_t byte)
{
    memset(b, byte, sizeof(*b));
}

static size_t normalized_len(const uint64_t *src, size_t src_len)
{
    while (src_len > 0U && src[src_len - 1U] == UINT64_C(0)) {
        --src_len;
    }
    return src_len;
}

static void reference_init(bignum_t *b, const uint64_t *src, size_t src_len)
{
    memset(b, 0, sizeof(*b));
    if (src_len > 0U) {
        memcpy(b->words, src, src_len * sizeof(src[0]));
    }
    b->len = normalized_len(src, src_len);
}

static void test_guard_canaries_and_boundaries(void)
{
    guarded_bignum_t guarded;
    uint64_t full[BIGNUM_CAPACITY];

    guarded.left = UINT64_C(0x1122334455667788);
    guarded.right = UINT64_C(0x8877665544332211);
    for (size_t i = 0; i < BIGNUM_CAPACITY; ++i) {
        full[i] = (uint64_t)i + UINT64_C(1);
    }

    assert(bignum_init_from_array(&guarded.value, full, BIGNUM_CAPACITY) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(guarded.left == UINT64_C(0x1122334455667788));
    assert(guarded.right == UINT64_C(0x8877665544332211));
    assert(guarded.value.len == BIGNUM_CAPACITY);
    puts("test_guard_canaries_and_boundaries: PASSED");
}

static void test_error_preservation(void)
{
    bignum_t before;
    bignum_t after;
    uint64_t source[BIGNUM_CAPACITY + 1U] = { 0 };

    poison(&before, 0xCD);
    after = before;
    assert(bignum_init_from_array(&after, NULL, 0U) ==
           BIGNUM_INIT_FROM_ARRAY_ERROR_NULL_ARG);
    assert(memcmp(&before, &after, sizeof(after)) == 0);

    after = before;
    assert(bignum_init_from_array(&after, source, BIGNUM_CAPACITY + 1U) ==
           BIGNUM_INIT_FROM_ARRAY_ERROR_OVERFLOW);
    assert(memcmp(&before, &after, sizeof(after)) == 0);
    puts("test_error_preservation: PASSED");
}

static void test_state_transition_matrix(void)
{
    bignum_t b;
    const uint64_t one[] = { UINT64_C(1) };
    const uint64_t high[] = { UINT64_C(1), UINT64_C(2), UINT64_C(3), UINT64_C(4) };
    const uint64_t zeros[] = { 0, 0, 0, 0 };

    assert(bignum_init_from_array(&b, high, 4U) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(b.len == 4U);
    assert(bignum_init_from_array(&b, zeros, 4U) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(b.len == 0U);
    assert(bignum_init_from_array(&b, one, 1U) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(b.len == 1U && b.words[0] == UINT64_C(1));
    assert(bignum_init_from_array(&b, one, 0U) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(b.len == 0U);
    puts("test_state_transition_matrix: PASSED");
}

static void test_fuzz_reference_equivalence(void)
{
    uint64_t state = UINT64_C(0x9E3779B97F4A7C15);
    uint64_t source[BIGNUM_CAPACITY];
    bignum_t actual;
    bignum_t expected;

    for (size_t iteration = 0; iteration < 100000U; ++iteration) {
        size_t src_len = (size_t)(next_value(&state) % (BIGNUM_CAPACITY + 1U));
        for (size_t i = 0; i < src_len; ++i) {
            source[i] = next_value(&state);
        }
        if ((iteration % 5U) == 0U && src_len > 0U) {
            source[src_len - 1U] = UINT64_C(0);
        }

        poison(&actual, 0xA5);
        reference_init(&expected, source, src_len);
        assert(bignum_init_from_array(&actual, source, src_len) ==
               BIGNUM_INIT_FROM_ARRAY_SUCCESS);
        assert(memcmp(&actual, &expected, sizeof(actual)) == 0);
    }
    puts("test_fuzz_reference_equivalence: PASSED (100000 cases)");
}

static void test_adjacent_objects(void)
{
    struct {
        bignum_t first;
        bignum_t second;
    } objects;
    const uint64_t first_src[] = { UINT64_C(0x11), UINT64_C(0x22) };
    const uint64_t second_src[] = { UINT64_C(0x33), UINT64_C(0x44), UINT64_C(0x55) };

    poison(&objects.first, 0xCD);
    poison(&objects.second, 0xCD);
    assert(bignum_init_from_array(&objects.first, first_src, 2U) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(bignum_init_from_array(&objects.second, second_src, 3U) ==
           BIGNUM_INIT_FROM_ARRAY_SUCCESS);
    assert(objects.first.len == 2U);
    assert(objects.first.words[0] == UINT64_C(0x11));
    assert(objects.first.words[1] == UINT64_C(0x22));
    assert(objects.second.len == 3U);
    assert(objects.second.words[0] == UINT64_C(0x33));
    assert(objects.second.words[2] == UINT64_C(0x55));
    puts("test_adjacent_objects: PASSED");
}

int main(void)
{
    puts("--- Starting extended bignum_init_from_array tests ---");
    test_guard_canaries_and_boundaries();
    test_error_preservation();
    test_state_transition_matrix();
    test_fuzz_reference_equivalence();
    test_adjacent_objects();
    puts("--- All extended bignum_init_from_array tests passed ---");
    return 0;
}
