/**
 * @file memory.c
 * @brief BCPL memory management implementation with atomic reference counting
 * @author BCPL Compiler Modernization Team
 * @date 2025
 *
 * This module provides thread-safe vector allocation with atomic reference
 * counting for safe concurrent access. It is the canonical implementation
 * of BCPL memory management functions.
 */

#include "bcpl_runtime.h"
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Allocate a BCPL vector with atomic reference counting
 * @param size Number of words to allocate
 * @return Pointer to allocated vector, or NULL on failure
 */
bcpl_vector_t *bcpl_getvec(bcpl_word_t size) {
  if (size <= 0) {
    // Zero or negative allocations are unsupported
    return NULL;
  }

  if (size > BCPL_MAX_VECTOR_SIZE) {
    // Prevent unreasonably large allocations
    return NULL;
  }

  // Allocate memory for the complete bcpl_vector_t structure + data
  size_t total_size = sizeof(bcpl_vector_t) + (size * sizeof(bcpl_word_t));
  bcpl_vector_t *vec = malloc(total_size);
  if (!vec) {
    return NULL;
  }

  // Initialize the vector metadata
  vec->magic = BCPL_VECTOR_MAGIC;
  vec->size = size;
  atomic_init(&vec->refcount, 1);

  // Initialize data to zero for safety
  memset(vec->data, 0, size * sizeof(bcpl_word_t));

  return vec;
}

/**
 * @brief Increase reference count of a vector (thread-safe)
 * @param vec Vector to add reference to
 * @return The same vector pointer for chaining
 */
bcpl_vector_t *bcpl_addref(bcpl_vector_t *vec) {
  if (vec && vec->magic == BCPL_VECTOR_MAGIC) {
    atomic_fetch_add(&vec->refcount, 1);
  }
  return vec;
}

/**
 * @brief Free a BCPL vector (thread-safe reference counting)
 * @param vec Vector to free
 *
 * Uses atomic decrement to safely handle concurrent freevec calls.
 * The vector is only freed when the reference count reaches zero.
 */
void bcpl_freevec(bcpl_vector_t *vec) {
  if (!vec) {
    return;
  }

  // Validate magic number for safety
  if (vec->magic != BCPL_VECTOR_MAGIC) {
    // Legacy vector format - handle the old way for backward compatibility
    bcpl_word_t *raw_vec = (bcpl_word_t *)vec;
    free(&raw_vec[-1]);
    return;
  }

  // Atomically decrement reference count and check if we were the last reference
  if (atomic_fetch_sub(&vec->refcount, 1) == 1) {
    // We held the last reference - safe to free
    vec->magic = 0; // Invalidate magic number
    free(vec);
  }
}

/**
 * @brief Copy memory (BCPL movmem equivalent)
 * @param dest Destination pointer
 * @param src Source pointer
 * @param count Number of words to copy
 */
void bcpl_movmem(bcpl_word_t *dest, const bcpl_word_t *src, bcpl_word_t count) {
  if (!dest || !src || count <= 0) {
    return;
  }

  memmove(dest, src, count * sizeof(bcpl_word_t));
}
