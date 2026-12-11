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

#endif
