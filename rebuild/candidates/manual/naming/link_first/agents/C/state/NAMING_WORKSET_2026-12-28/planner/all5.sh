#!/bin/bash
cd "$(dirname "$(readlink -f "$0")")"
for s in $L5;do echo "== $s $(date +%H:%M:%S)"; nice timeout ${T:-420} python3 $s.py > log/c_$s.txt 2>&1 || echo "FAILED $s"; tail -2 log/c_$s.txt; done
echo ALL5 DONE $(date +%H:%M:%S)
