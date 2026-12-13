/*
 * qtaim_test_threads.h - thread counts for the threaded contexts of the tests.
 *
 * CMake sets QTAIM_TEST_THREAD_COUNT to the processor count, so every threaded test uses the whole machine:
 * oversubscription is acceptable, idle cores are not. QTAIM_TEST_THREAD_COUNT_ALT is a second, different count
 * of at least two threads, for checks that results do not depend on the thread count.
 */
#ifndef QTAIM_TEST_THREADS_H
#define QTAIM_TEST_THREADS_H

#ifndef QTAIM_TEST_THREAD_COUNT
#define QTAIM_TEST_THREAD_COUNT 4
#endif

#define QTAIM_TEST_THREAD_COUNT_ALT (QTAIM_TEST_THREAD_COUNT > 2 ? QTAIM_TEST_THREAD_COUNT - 1 : QTAIM_TEST_THREAD_COUNT + 1)

/* A callback that counts its calls runs on several threads at once, so it counts with an atomic increment of a long. */
#if defined(_MSC_VER) && !defined(__clang__)
#include <intrin.h>
#define QTAIM_TEST_COUNT(counter) ((void)_InterlockedIncrement((volatile long *)&(counter)))
#elif defined(__TINYC__)
#include <stdatomic.h>
#define QTAIM_TEST_COUNT(counter) ((void)__atomic_fetch_add(&(counter), 1L, __ATOMIC_RELAXED))
#else
#define QTAIM_TEST_COUNT(counter) ((void)__atomic_fetch_add(&(counter), 1L, __ATOMIC_RELAXED))
#endif

#endif
