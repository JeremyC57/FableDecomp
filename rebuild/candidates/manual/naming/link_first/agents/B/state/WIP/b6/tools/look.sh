#!/bin/bash
# look.sh ADDR : self source, binders (from bind.tsv), how each binder object defines the binder spelling (P/D/U)
source /opt/fable_lane/p9_b6.env; a=$1; cd $S/p9_b6
src() { ls $W/rebuild/src/compiled/00/${1:2:2}/*_$1.cpp 2>/dev/null | head -1; }
echo "SELF $(basename $(src $a)) :: $(grep -m1 '^// Leaf:' $(src $a) | cut -c1-150)"
awk -F'\t' -v a=$a '$2==a' bind.tsv | while IFS=$'\t' read sp t rows; do
  for r in ${rows//,/ }; do f=$(src $r); [ -z "$f" ] && { echo "  $r (no src)"; continue; }
    o=$(bash tools/try.sh $f $r 2>/dev/null | tail -1 | sed 's/obj: //'); k=$(python3 tools/syms.py $o 2>/dev/null | awk -v s="$sp" '$2==s{print $1}' | tr '\n' ' ')
    echo "  binder $r [$k] $(basename $f) :: ${sp:0:110}"; done; done
