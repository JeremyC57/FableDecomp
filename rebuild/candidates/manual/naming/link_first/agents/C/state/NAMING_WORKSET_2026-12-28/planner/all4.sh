#!/bin/bash
cd "$(dirname "$(readlink -f "$0")")"
E0=$(date +%s);while kill -0 $1 2>/dev/null;do [ $(( $(date +%s)-E0 )) -gt 420 ] && kill $1; sleep 2;done
for s in gent gen7 gen11 gen10 gen3 mkauto;do echo "== $s $(date +%H:%M:%S)"; nice timeout ${T:-480} python3 $s.py > log/b_$s.txt 2>&1 || echo "FAILED $s"; tail -2 log/b_$s.txt; done
echo ALL4 DONE $(date +%H:%M:%S)
