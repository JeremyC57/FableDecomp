#!/bin/bash
cd "$(dirname "$(readlink -f "$0")")"
while kill -0 $1 2>/dev/null;do sleep 2;done
for s in $L8;do echo "== $s $(date +%H:%M:%S)"; nice timeout ${T:-300} python3 $s.py > log/f_$s.txt 2>&1 || echo "FAILED $s"; tail -2 log/f_$s.txt; done
echo ALL8 DONE $(date +%H:%M:%S)
