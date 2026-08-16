/* ------------------------------------------------------------------ */
/**
 * @file    test_bignum_init_from_array_mt.c
 * @brief   Multithreaded correctness tests for bignum_init_from_array.
 */
/* ------------------------------------------------------------------ */
#include <assert.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>

#include "bignum_init_from_array.h"

typedef struct {
    size_t id;
    int failed;
} worker_data_t;

static void *worker(void *arg)
{
    worker_data_t *data = arg;
    bignum_t value;
    const uint64_t source[] = {
        UINT64_C(0x1000), UINT64_C(0x2000), UINT64_C(0x3000)
    };

    for (size_t iteration = 0; iteration < 10000U; ++iteration) {
        uint64_t local[3];
        local[0] = source[0] + (uint64_t)data->id;
        local[1] = source[1] + (uint64_t)iteration;
        local[2] = source[2];

        if (bignum_init_from_array(&value, local, 3U) !=
            BIGNUM_INIT_FROM_ARRAY_SUCCESS ||
            value.len != 3U ||
            value.words[0] != local[0] ||
            value.words[1] != local[1] ||
            value.words[2] != local[2]) {
            data->failed = 1;
            return NULL;
        }
    }
    return NULL;
}

int main(void)
{
    enum { THREAD_COUNT = 8 };
    pthread_t threads[THREAD_COUNT];
    worker_data_t data[THREAD_COUNT];

    for (size_t i = 0; i < THREAD_COUNT; ++i) {
        data[i].id = i;
        data[i].failed = 0;
        assert(pthread_create(&threads[i], NULL, worker, &data[i]) == 0);
    }
    for (size_t i = 0; i < THREAD_COUNT; ++i) {
        assert(pthread_join(threads[i], NULL) == 0);
        assert(data[i].failed == 0);
    }

    puts("--- Multithreaded bignum_init_from_array test passed ---");
    return 0;
}
