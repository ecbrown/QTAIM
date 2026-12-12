#!/bin/sh
# last_cpus.sh -- prints the last two of the processors that this process may run on, as a list for taskset -c, for
# example 30,31 (one processor, if it may run on one). check.sh runs its browser on them.
# Usage: dev/toyweb/last_cpus.sh
# SPDX-License-Identifier: MIT
set -eu
list=$(taskset -cp "$$" | sed 's/.*: *//')
all=
saved=$IFS
IFS=,
for part in $list; do
    first=${part%-*}
    last=${part#*-}
    i=$first
    while [ "$i" -le "$last" ]; do
        all="$all $i"
        i=$((i + 1))
    done
done
IFS=$saved
# shellcheck disable=SC2086 # the list is split into its numbers
set -- $all
if [ "$#" -eq 0 ]; then
    echo "last_cpus.sh: no processors in the list '$list'" >&2
    exit 1
fi
if [ "$#" -gt 2 ]; then
    shift $(($# - 2))
fi
if [ "$#" -eq 2 ]; then
    echo "$1,$2"
else
    echo "$1"
fi
