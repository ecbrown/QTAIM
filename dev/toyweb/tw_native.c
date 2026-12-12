/*
 * tw_native.c -- runs the agreement check's cases in a native build and writes their values as the script file the
 * page loads. Option "times": prints how long each case takes instead.
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#ifdef __GLIBC__
#include <gnu/libc-version.h>
#endif

#include "tw.h"

static void number(double v)
{
    if (isnan(v)) fputs("NaN", stdout);
    else if (isinf(v)) fputs(v > 0 ? "Infinity" : "-Infinity", stdout);
    else printf("%.17g", v);
}

int main(int argc, char **argv)
{
    static double buf[TW_BUFFER];
    int times = argc > 1 && strcmp(argv[1], "times") == 0;
    const char *libc = "unknown libc";
#ifdef __GLIBC__
    static char glibc[64];
    snprintf(glibc, sizeof glibc, "glibc %s", gnu_get_libc_version());
    libc = glibc;
#endif
    if (!times) {
        printf("/* The agreement check's values from a native build of source made public on 2026-12-11 by the "
               "maintainer's decision. Do not edit. */\n");
        printf("window.TOYLC_NATIVE = {\n info: \"%s; %s\",\n cases: [\n", tw_build_info(), libc);
    }
    for (int i = 0; i < tw_check_count(); ++i) {
        clock_t t0 = clock();
        int n = tw_check_run(i, buf, TW_BUFFER) / 3;
        if (times) {
            printf("%-60s %6d values %8.2f s\n", tw_check_name(i), n, (double)(clock() - t0) / CLOCKS_PER_SEC);
            continue;
        }
        printf("  {name: \"%s\", tol: [0, %.3g, %.3g],\n   k: \"", tw_check_name(i), tw_check_tolerance(i, 1),
               tw_check_tolerance(i, 2));
        for (int k = 0; k < n; ++k) putchar('0' + (int)buf[3 * k]);
        printf("\",\n   v: [");
        for (int k = 0; k < n; ++k) {
            number(buf[3 * k + 1]);
            if (k + 1 < n) putchar(',');
        }
        printf("],\n   s: [");
        for (int k = 0; k < n; ++k) {
            number(buf[3 * k + 2]);
            if (k + 1 < n) putchar(',');
        }
        printf("]},\n");
    }
    if (!times) printf(" ]\n};\n");
    return 0;
}
