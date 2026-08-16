/* ------------------------------------------------------------------ */
/**
 * @file    bignum_init_from_array.h
 * @brief   Инициализация bignum_t из массива uint64_t.
 */
/* ------------------------------------------------------------------ */
#pragma once
#ifndef BIGNUM_INIT_FROM_ARRAY_H
#define BIGNUM_INIT_FROM_ARRAY_H

#include <stddef.h>
#include <stdint.h>

#include "bignum.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Результаты выполнения bignum_init_from_array. */
typedef enum {
    BIGNUM_INIT_FROM_ARRAY_SUCCESS        = 0,
    BIGNUM_INIT_FROM_ARRAY_ERROR_NULL_ARG = -1,
    BIGNUM_INIT_FROM_ARRAY_ERROR_OVERFLOW = -2
} bignum_init_from_array_status_t;

/**
 * @brief Инициализирует bignum_t из массива uint64_t.
 *
 * Массив хранится в little-endian порядке слов: src[0] является младшим
 * словом числа. При успешном вызове destination полностью очищается, затем
 * копируются src_len слов и удаляются старшие нулевые слова из len.
 *
 * При NULL-аргументе или при src_len > BIGNUM_CAPACITY функция немедленно
 * возвращает ошибку и не изменяет dst. При src_len == 0 ненулевой src
 * считается допустимым пустым массивом и инициализирует ноль.
 *
 * Области src и dst не должны перекрываться; поведение при перекрытии не
 * определено. Требование соответствует использованию memcpy/rep movsq.
 *
 * @param[out] dst     Destination bignum_t.
 * @param[in]  src     Массив uint64_t, младшее слово находится в src[0].
 * @param[in]  src_len Количество слов в src.
 * @return Статус операции.
 */
bignum_init_from_array_status_t bignum_init_from_array(
    bignum_t *restrict dst,
    const uint64_t *restrict src,
    size_t src_len);

#ifdef __cplusplus
}
#endif

#endif /* BIGNUM_INIT_FROM_ARRAY_H */

/* SPDX-License-Identifier: MIT */
