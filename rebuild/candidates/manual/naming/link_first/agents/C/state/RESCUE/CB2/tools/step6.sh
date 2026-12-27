#!/bin/bash
# step6.sh KIT_OUT [write] : gate step 6 (vtgate2 + vtbetter) on the objects `respell_batch.py build` left in KIT_OUT/_work/obj. Run it from the worktree root after build.
# One line per row: OK / BETTER pass, STOP does not (the reason follows). VT_GONE.tsv of the kit is read; its emitters are compiled from the worktree. Exit 1 when a row stops.
# RECORD: the row passes with a VT_ACCEPT record (vtrecord.py says when); `write` writes the records into the kit.
T=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/RS1; K=$(realpath "$1"); export W=$PWD FABLE_ROOT=$PWD VTG_HEAD_BINDINGS=${VTG_HEAD_BINDINGS:-$PWD/rebuild/oracles/reloc_bindings.tsv}; LT=tools/decomp_pipeline/linux_lane/lane_tools; C=$LT/coordinator; V=$K/_work/vt; mkdir -p $V; rc=0
[ -n "$FABLE_EXE" ] && [ -f $K/OWNERS.tsv ] || { echo "source the lane's env.sh first; KIT_OUT needs OWNERS.tsv"; exit 2; }
# write: the VT_GONE.tsv lines of this folder for the kit's rows (rows whose object stops emitting ??_7CPredicateBase)
[ "${2:-}" = write ] && [ -f $T/../VT_GONE.tsv ] && awk -F'\t' 'NR==FNR{o[$1]=1;next} FNR==1||($1 in o)' $K/OWNERS.tsv $T/../VT_GONE.tsv > $V/gone.tsv && [ "$(wc -l < $V/gone.tsv)" -gt 1 ] && [ ! -f $K/VT_GONE.tsv ] && cp $V/gone.tsv $K/VT_GONE.tsv
# names the kit gives: known to vtgate2 like landed ones
[ -s $K/SELF_SYMBOLS.tsv ] && export VTG_EXTRA=$K/SELF_SYMBOLS.tsv
for e in $([ -f $K/VT_GONE.tsv ] && awk -F'\t' 'NR>1{print $3}' $K/VT_GONE.tsv | sort -u); do
  python3 - $e > $V/plan.txt <<'P'
import sys; sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch')
import census_pairs as CP
kv = CP.catalog('.')[sys.argv[1]]; print('rebuild/src/compiled/' + kv['Source'], *[f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')])
P
  read -r src fl < $V/plan.txt; python3 -I $LT/c32x/fx/cc.py $src $V/$e.obj $fl > $V/$e.log 2>&1; python3 $C/vtgate2.py $V/$e.obj > $V/vt_$e.txt 2>&1; done
for a in $(awk -F'\t' 'NR>1{print $1}' $K/OWNERS.tsv); do n=$K/_work/obj/$a.new.obj; h=$K/_work/obj/$a.head.obj; [ -f $n ] || { echo "$a STOP no object"; rc=1; continue; }
  python3 $C/vtgate2.py $n > $V/n_$a.txt 2>&1; if [ "$(tail -1 $V/n_$a.txt)" = "GATE2 OK" ] && ! grep -q "^$a" $K/VT_GONE.tsv 2>/dev/null && [ "$(grep -c '??_7' $V/n_$a.txt)" -ge "$(python3 $C/vtgate2.py $h | tee $V/h_$a.txt | grep -c '??_7')" ]; then echo "$a OK"; continue; fi
  python3 $C/vtgate2.py $h > $V/h_$a.txt 2>&1
  if VTB_HEAD_OBJ=$h python3 $C/vtbetter.py $a $V/h_$a.txt $V/n_$a.txt $K/VT_GONE.tsv $V > $V/b_$a.txt 2>&1; then echo "$a BETTER"; elif ! grep -q "STOP GONE\|STOP NEW_WRONG\|STOP VT_GONE" $V/b_$a.txt && r=$(python3 $T/vtrecord.py $K $V/h_$a.txt $V/n_$a.txt $a ${2:-check}); then echo "$r"; elif grep -qP "^$a\t" $K/VT_ACCEPT.tsv 2>/dev/null && [ "$(grep -c STOP $V/b_$a.txt)" = 1 ] && [ "$(tail -1 $V/n_$a.txt)" = "GATE2 OK" ] && diff <(sed -E '/^VTG_EXTRA /d; s/^[0-9a-f]*(\.new)?\.obj //' $V/n_$a.txt) <(sed -E '/^VTG_EXTRA /d; s/^[0-9a-f]*(\.new)?\.obj //' $K/logs/vt_$a.expected) > /dev/null; then echo "$a ACCEPTED by A (VT_ACCEPT.tsv): its one stop line is $(grep -m1 STOP $V/b_$a.txt | cut -c1-120)"   # A, 2026-12-25 14:11: one line, all tables of the new object right
  else echo "$a STOP $(grep -m1 STOP $V/b_$a.txt | cut -c1-260)"; rc=1; fi; done; exit $rc
