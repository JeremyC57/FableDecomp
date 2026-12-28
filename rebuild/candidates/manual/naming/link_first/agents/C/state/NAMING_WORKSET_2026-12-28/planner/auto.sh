#!/bin/bash
# auto.sh: the script layer. Makes candidate texts by pattern, compiles every one against the finished headers, keeps the best per file (eng/best.pkl) and writes auto/, AUTO*.tsv, auto_hdr/ (run_all.sh lays them over).
# After new inputs: run_all.sh ; auto.sh ; run_all.sh ; try_all.sh -w . First run about 50 minutes, a repeat is short (results are cached by text and headers). One compile at a time; waits above load 12.
cd "$(dirname "$(readlink -f "$0")")" || exit 1
mkdir -p eng log
for s in survey libidx gen1 try1 gen2 gen3 gen4 gen5 gen6 gen10 gen13 gen14 gen15 gen16 gen17 gen18 gen8 gen7 gen9 gen11 gen3 gent mkauto; do
  [ $s = libidx ] && [ -e eng/libidx.pkl ] && [ -z "$NEWLIB" ] && continue
  echo "== $s $(date +%H:%M:%S)"; nice timeout ${T:-1800} python3 $s.py > log/auto_$s.txt 2>&1 || echo "FAILED $s"; tail -2 log/auto_$s.txt
done
