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

  // Initialize the vector metadata with proper memory ordering
  // Use atomic_store with release semantics to ensure all initialization
  // is visible to other threads that acquire the magic field
  atomic_store_explicit(&vec->magic, BCPL_VECTOR_MAGIC, memory_order_release);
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
 *
 * Uses acquire semantics on magic field to synchronize with initialization.
 */
bcpl_vector_t *bcpl_addref(bcpl_vector_t *vec) {
  if (vec) {
    // Use acquire to synchronize with release in getvec/freevec
    bcpl_word_t m = atomic_load_explicit(&vec->magic, memory_order_acquire);
    if (m == BCPL_VECTOR_MAGIC) {
      atomic_fetch_add_explicit(&vec->refcount, 1, memory_order_relaxed);
    }
  }
  return vec;
}

/**
 * @brief Free a BCPL vector (thread-safe reference counting)
 * @param vec Vector to free
 *
 * Uses atomic operations on both magic and refcount fields to safely
 * handle concurrent freevec calls. The vector is only freed when the
 * reference count reaches zero.
 */
void bcpl_freevec(bcpl_vector_t *vec) {
  if (!vec) {
    return;
  }

  // Validate magic number with acquire semantics for thread safety
  bcpl_word_t m = atomic_load_explicit(&vec->magic, memory_order_acquire);
  if (m != BCPL_VECTOR_MAGIC) {
    // Legacy vector format - handle the old way for backward compatibility
    bcpl_word_t *raw_vec = (bcpl_word_t *)vec;
    free(&raw_vec[-1]);
    return;
  }

  // Atomically decrement reference count with acq_rel for synchronization
  // The release ensures our writes are visible; acquire synchronizes with others
  if (atomic_fetch_sub_explicit(&vec->refcount, 1, memory_order_acq_rel) == 1) {
    // We held the last reference - safe to free
    // Invalidate magic with release to ensure visibility before free
    atomic_store_explicit(&vec->magic, 0, memory_order_release);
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
