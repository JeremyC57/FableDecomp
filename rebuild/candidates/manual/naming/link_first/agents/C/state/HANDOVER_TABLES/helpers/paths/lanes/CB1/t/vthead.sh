#!/bin/bash
# vthead.sh KIT: gate step 6 with the kit's name tables as they are now, without the kit applied: every row object with a class table is OK, HEAD's verdict, better than HEAD (vtbetter.py), or its VT_ACCEPT record.
# Uses the $L/vtk/w tree that vtk.sh made last for this KIT, and s56_KIT's objects. TREE= the worktree.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; W=${TREE:-$W}; k=$1; K=$KITS/$k; O=$L/s56_$k; OH=${OH:-$O/own_head}; X=$L/vtk; C=$W/tools/decomp_pipeline/linux_lane/lane_tools/coordinator; D=$L/v12/vth_$k; mkdir -p $D/em; cd $W; bad=0; n=0
export VTG_EXTRA=$X/selfs.tsv VTG_HEAD_BINDINGS=$W/rebuild/oracles/reloc_bindings.tsv FABLE_ROOT=$W FABLE_REPO=$W
flt() { grep -v '^VTG_EXTRA' "$1" | grep -vE '^\s*[0-9]+ OK ' | sed -E 's/^[0-9a-f]*\.obj //; s/A0x[0-9a-f]{8}/A0x/g'; }
for a in $(tr -d '\r' < $K/rows.txt); do o=$O/lv/${a:0:2}/${a:2:2}/$a/$a.obj; [ "$(llvm-objdump -t $o 2>/dev/null | grep -cF '??_7')" -gt 0 ] || continue; n=$((n+1))
  W=$X/w python3 -B $C/vtgate2.py $o > $D/n_$a.txt 2>&1; [ "$(tail -1 $D/n_$a.txt)" = "GATE2 OK" ] && { echo "$a OK"; continue; }
  W=$X/w python3 -B $C/vtgate2.py $OH/$a.obj > $D/h_$a.txt 2>&1
  if diff <(flt $D/n_$a.txt) <(flt $D/h_$a.txt) > /dev/null; then echo "$a HEAD verdict unchanged"; continue; fi
  for e in $(python3 $C/vtbetter.py --emitters $a $K/VT_GONE.tsv 2>/dev/null); do [ -f $D/em/vt_$e.txt ] || W=$X/w python3 -B $C/vtgate2.py $O/lv/${e:0:2}/${e:2:2}/$e/$e.obj > $D/em/vt_$e.txt 2>&1; done
  if W=$X/w VTB_HEAD_OBJ=$OH/$a.obj python3 $C/vtbetter.py $a $D/h_$a.txt $D/n_$a.txt $K/VT_GONE.tsv $D/em > $D/b_$a.txt 2>&1; then echo "$a better than HEAD"; continue; fi
  if grep -qP "^$a\t" $K/VT_ACCEPT.tsv && diff <(flt $D/n_$a.txt) <(flt $K/logs/vt_$a.expected) > /dev/null; then echo "$a recorded"; continue; fi
  echo "$a REFUSED: $(grep STOP $D/b_$a.txt | head -3 | cut -c1-250)"; bad=$((bad+1)); done; echo "vthead $k: $n objects, $bad refused"
