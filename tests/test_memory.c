/**
 * @file test_memory.c
 * @brief Unit tests for BCPL vector memory management.
 *
 * These tests validate the behaviour of the modern BCPL runtime's
 * vector allocation and atomic reference counting primitives. A vector is
 * expected to carry metadata describing its size, an atomic magic number for
 * verification and a thread-safe reference counter governing its lifetime.
 *
 * @ingroup testing
 */

#include "bcpl_runtime.h"
#include <stdatomic.h>
#include <stdio.h>

#ifdef __linux__
#include <pthread.h>
#define HAS_PTHREADS 1
#else
#define HAS_PTHREADS 0
#endif

#define TEST_ASSERT(cond, msg)                                             \
    do {                                                                   \
        if (!(cond)) {                                                     \
            printf("FAIL: %s\n", msg);                                     \
            return 1;                                                      \
        } else {                                                           \
            printf("PASS: %s\n", msg);                                     \
        }                                                                  \
    } while (0)

/**
 * @brief Verify that bcpl_getvec initializes vector metadata.
 *
 * This test adapts to both the legacy header-based implementation and the
 * modern reference-counted runtime. When the magic number matches the
 * expected constant, additional metadata checks are performed; otherwise the
 * test falls back to inspecting the raw size header.
 */
static int test_initial_allocation(void) {
    bcpl_vector_t *vec = bcpl_getvec(4);
    TEST_ASSERT(vec != NULL, "allocation returned non-null pointer");

    // Use atomic_load for magic field (now atomic for thread safety)
    bcpl_word_t magic = atomic_load(&vec->magic);
    if (magic == BCPL_VECTOR_MAGIC) {
        TEST_ASSERT(vec->size == 4, "vector size stored correctly");
        TEST_ASSERT(atomic_load(&vec->refcount) == 1, "initial refcount is one");
    } else {
        bcpl_word_t *raw = (bcpl_word_t *)vec;
        TEST_ASSERT(raw[-1] == 4, "size stored correctly");
    }

    bcpl_freevec(vec);
    return 0;
}

/**
 * @brief Exercise atomic reference counting.
 */
static int test_reference_counting(void) {
    bcpl_vector_t *vec = bcpl_getvec(2);
    TEST_ASSERT(vec != NULL, "allocation succeeded");

    // Use atomic_load for magic field (now atomic for thread safety)
    bcpl_word_t magic = atomic_load(&vec->magic);
    if (magic != BCPL_VECTOR_MAGIC) {
        printf("SKIP: reference counting not available\n");
        bcpl_freevec(vec);
        return 0;
    }

    // Use bcpl_addref to atomically increment the reference count
    bcpl_addref(vec);
    TEST_ASSERT(atomic_load(&vec->refcount) == 2, "refcount incremented via bcpl_addref");

    // First free decrements but does not release.
    bcpl_freevec(vec);
    TEST_ASSERT(atomic_load(&vec->refcount) == 1, "first free decremented refcount");

    // Final free releases the vector; pointer must not be dereferenced
    // afterwards.
    bcpl_freevec(vec);
    return 0;
}

/**
 * @brief Ensure bcpl_freevec tolerates NULL inputs.
 */
static int test_free_null(void) {
    bcpl_freevec(NULL);
    TEST_ASSERT(1, "bcpl_freevec(NULL) is a no-op");
    return 0;
}

/**
 * @brief Test that allocating a zero-sized vector returns NULL.
 */
static int test_zero_allocation(void) {
    bcpl_vector_t *vec = bcpl_getvec(0);
    TEST_ASSERT(vec == NULL, "Zero-sized allocation returns NULL");
    return 0;
}

#if HAS_PTHREADS
/**
 * @brief Shared state for concurrent test
 */
static bcpl_vector_t *shared_vec = NULL;
static atomic_int concurrent_errors = 0;

#define CONCURRENT_ITERATIONS 1000
#define NUM_THREADS 4

/**
 * @brief Thread function that repeatedly adds and releases references
 */
static void *concurrent_addref_freevec(void *arg) {
    (void)arg;
    for (int i = 0; i < CONCURRENT_ITERATIONS; i++) {
        bcpl_addref(shared_vec);
        bcpl_freevec(shared_vec);
    }
    return NULL;
}

/**
 * @brief Test concurrent reference counting operations
 *
 * This test spawns multiple threads that simultaneously increment and
 * decrement the reference count. With proper atomic operations on both
 * magic and refcount fields, this should complete without data races.
 */
static int test_concurrent_refcount(void) {
    // Allocate a vector and add extra references so we don't free mid-test
    shared_vec = bcpl_getvec(4);
    TEST_ASSERT(shared_vec != NULL, "concurrent test allocation succeeded");

    bcpl_word_t magic = atomic_load(&shared_vec->magic);
    if (magic != BCPL_VECTOR_MAGIC) {
        printf("SKIP: concurrent test requires modern vector format\n");
        bcpl_freevec(shared_vec);
        return 0;
    }

    // Add extra references: NUM_THREADS threads each do ITERATIONS add/free pairs
    // We need 1 base reference to keep it alive
    bcpl_word_t initial_refcount = atomic_load(&shared_vec->refcount);
    TEST_ASSERT(initial_refcount == 1, "initial refcount is 1");

    // Create threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, concurrent_addref_freevec, NULL) != 0) {
            printf("FAIL: could not create thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // After all threads complete, refcount should still be 1
    // (each thread did balanced addref/freevec pairs)
    bcpl_word_t final_refcount = atomic_load(&shared_vec->refcount);
    TEST_ASSERT(final_refcount == 1, "refcount stable after concurrent operations");

    // Verify magic is still valid
    magic = atomic_load(&shared_vec->magic);
    TEST_ASSERT(magic == BCPL_VECTOR_MAGIC, "magic still valid after concurrent ops");

    // Clean up
    bcpl_freevec(shared_vec);
    shared_vec = NULL;

    return 0;
}
#endif /* HAS_PTHREADS */

/**
 * @brief Main test harness that runs all memory management tests.
 * @return 0 on success, or 1 if any test fails.
 */
int run_test_memory(void) {
    printf("Memory Management Tests\n");
    printf("======================\n");

    int result = 0;
    result |= test_initial_allocation();
    result |= test_reference_counting();
    result |= test_free_null();
    result |= test_zero_allocation();

#if HAS_PTHREADS
    result |= test_concurrent_refcount();
#else
    printf("SKIP: concurrent test requires pthreads\n");
#endif

    if (result == 0) {
        printf("All memory tests PASSED\n");
    } else {
        printf("Some memory tests FAILED\n");
    }
    return result;
}