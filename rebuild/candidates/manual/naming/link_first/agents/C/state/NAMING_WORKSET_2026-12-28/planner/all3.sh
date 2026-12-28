#!/bin/bash
cd "$(dirname "$(readlink -f "$0")")"
while kill -0 $1 2>/dev/null && ! grep -q "round 3 24" log/a_gen4.txt;do sleep 2;done
kill $1 2>/dev/null
for s in gen5 gen6 gen10 gen8 gent gen7 gen3 mkauto;do echo "== $s $(date +%H:%M:%S)"; nice timeout ${T:-560} python3 $s.py > log/b_$s.txt 2>&1 || echo "FAILED $s"; tail -2 log/b_$s.txt; done
echo ALL3 DONE $(date +%H:%M:%S)
