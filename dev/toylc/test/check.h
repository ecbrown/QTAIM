/*
 * check.h -- the tests' bookkeeping: every check prints the number it judged.
 * SPDX-License-Identifier: MIT
 */
#ifndef TOYLC_CHECK_H
#define TOYLC_CHECK_H

#include <math.h>
#include <stdio.h>

static int check_failures = 0, check_count = 0;

/* passes when value <= limit (value is an error measure) */
static inline void check_le(const char *what, double value, double limit)
{
    ++check_count;
    int ok = value <= limit; /* a NaN fails */
    if (!ok) ++check_failures;
    printf("  %-4s %-70s %10.3e  (limit %.1e)\n", ok ? "ok" : "FAIL", what, value, limit);
}
static inline void check_true(const char *what, int ok)
{
    ++check_count;
    if (!ok) ++check_failures;
    printf("  %-4s %s\n", ok ? "ok" : "FAIL", what);
}
static inline int check_report(const char *name)
{
    printf("%s: %d checks, %d failures\n", name, check_count, check_failures);
    return check_failures ? 1 : 0;
}

#endif
