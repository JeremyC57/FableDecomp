#!/bin/bash
cd "$(dirname "$(readlink -f "$0")")"
E0=$(date +%s);while kill -0 $1 2>/dev/null && ! grep -q "round 3 24" log/d_gen13.txt && [ $(( $(date +%s)-E0 )) -lt 260 ];do sleep 2;done
kill $1 2>/dev/null
for s in $L7;do echo "== $s $(date +%H:%M:%S)"; nice timeout ${T:-300} python3 $s.py > log/e_$s.txt 2>&1 || echo "FAILED $s"; tail -2 log/e_$s.txt; done
echo ALL7 DONE $(date +%H:%M:%S)
