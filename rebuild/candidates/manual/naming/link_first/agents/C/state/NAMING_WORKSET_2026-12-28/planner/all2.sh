#!/bin/bash
cd "$(dirname "$(readlink -f "$0")")"
while kill -0 $1 2>/dev/null;do sleep 3;done
for s in gen5 gen6 gen10 gen8 gen7 gen9 gen3 mkauto;do echo "== $s $(date +%H:%M:%S)"; nice timeout ${T:-600} python3 $s.py > log/b_$s.txt 2>&1 || echo "FAILED $s"; tail -3 log/b_$s.txt; done
echo ALL2 DONE $(date +%H:%M:%S)
