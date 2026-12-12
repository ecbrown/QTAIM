#!/bin/sh
# make_inputs.sh FOLDER: a server log and a console log that make the report check reach every allocation: names of the
# math library that differ, messages of failed cases and of errors, a label with escapes, and a console log with text.
set -eu
D=$1
mkdir -p "$D"
REPORT='{"pass":true,"cases":2,"values":10,"failed":["a%20case%20é%20outside"],"maxRel":1e-15,"maxAbs":0,"stackSize":1048576,"stackPeak":400000,"stackPeakCase":"a%20case\n","dataAbove":true,"overflowTrapped":true,"libm":[["log",1,160,2],["exp",3,160,1],["cos",0,160,0]],"milliseconds":1500,"errors":["an%20error"],"smoked":3}'
printf '127.0.0.1 - - [11/Dec/2026 18:43:21] "GET /research-toy-lchem/selftest-report?%s HTTP/1.1" 404 -\n' "$REPORT" > "$D/server.log"
printf 'CONSOLE(1): a line of the console\nUncaught: another line\n' > "$D/console.log"
