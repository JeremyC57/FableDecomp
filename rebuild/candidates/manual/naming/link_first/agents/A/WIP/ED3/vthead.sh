#!/bin/bash
[ -n "$1" ] || { echo "KIT missing"; exit 1; }
# vthead.sh KIT : gate step 6 as the gate judges it: every row object with a class table must give GATE2 OK, its HEAD object's verdict line for line, or vtbetter.py; name tables as the kit leaves them (the $L/vtk/w tree of vtk.sh, whose class-table step must have run last for KIT)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED3.env; K=$KITS/$1; H=$L/ho_$1; X=$L/vtk; C=$W/tools/decomp_pipeline/linux_lane/lane_tools/coordinator; D=$(mktemp -d "$L/vth.XXXX"); cd "$W" || exit 1; bad=0; n=0
export VTG_EXTRA=$X/selfs.tsv VTG_HEAD_BINDINGS=$W/rebuild/oracles/reloc_bindings.tsv
flt() { grep -v '^VTG_EXTRA' "$1" | grep -vE '^\s*[0-9]+ OK ' | sed -E 's/^[0-9a-f]*\.obj //; s/A0x[0-9a-f]{8}/A0x/g'; }
for a in $(tr -d '\r' < $K/rows.txt); do o=$H/lv/${a:0:2}/${a:2:2}/$a/$a.obj; [ "$(llvm-objdump -t $o | grep -cF '??_7')" -gt 0 ] || continue; n=$((n+1))
  W=$X/w timeout 300 python3 -B $C/vtgate2.py $o > $D/n_$a.txt 2>&1; [ "$(tail -1 $D/n_$a.txt)" = "GATE2 OK" ] && { echo "$a OK"; continue; }
  W=$X/w timeout 300 python3 -B $C/vtgate2.py $H/own_head/$a.obj > $D/h_$a.txt 2>&1
  if diff <(flt $D/n_$a.txt) <(flt $D/h_$a.txt) > /dev/null; then echo "$a not OK, HEAD verdict unchanged"; elif W=$X/w python3 $C/vtbetter.py $a $D/h_$a.txt $D/n_$a.txt $K/VT_GONE.tsv $D > $D/b_$a.txt 2>&1; then echo "$a better than HEAD"; else echo "$a REFUSED: $(tail -1 $D/b_$a.txt | cut -c1-200)"; bad=$((bad+1)); fi; done; echo "vthead $1: $n objects, $bad refused"; [ $bad = 0 ]
