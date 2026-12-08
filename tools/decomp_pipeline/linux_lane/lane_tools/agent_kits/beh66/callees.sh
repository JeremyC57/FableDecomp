#!/bin/bash
# callees.sh <hexaddr> <len>: unique call targets with the landed row's Leaf (or manifest name)
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/wt_BEH66
objdump -d -M intel --no-show-raw-insn --start-address=0x$1 --stop-address=$(printf '0x%x' $((0x$1+$2))) "$FABLE_EXE" | grep -oP 'call\s+0x\K[0-9a-f]+' | awk '!s[$0]++' | while read t; do
  t8=$(printf '%08x' 0x$t); f=$(ls $W/rebuild/src/compiled/${t8:0:2}/${t8:2:2}/*_$t8.cpp 2>/dev/null | head -1)
  if [ -n "$f" ]; then echo "$t8 $(grep -m1 '^// Leaf:' $f | cut -d' ' -f3) [$(basename $f)]"; else echo "$t8 NOROW $(awk -F'\t' -v a=$t8 '$1==a{print $2; exit}' $W/rebuild/manifest/functions.tsv)"; fi
done
