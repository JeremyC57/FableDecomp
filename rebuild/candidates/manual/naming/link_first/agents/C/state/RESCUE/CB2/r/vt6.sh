# vt6.sh KIT [ROW..] : gate step 6 (class tables) on the trial objects: r/KIT/cmp/ROW.head.obj against r/KIT/e/ROW.obj; names of the kit from new_names.tsv; VT_GONE.tsv of extra/KIT. Output r/KIT/vt6.txt
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e.sh; K=$1; shift; R=$L/r/$K; D=$R/vt6; mkdir -p $D/em; W=$S/wt_cb2_h; cd $W; LC=$LT/coordinator; [ -f $LC/vtgate2.py ] || LC=$W/tools/decomp_pipeline/linux_lane/lane_tools/coordinator
export FABLE_ROOT=$W; X=$D/extra.tsv; cp $R/new_names.tsv $X 2>/dev/null || : > $X; awk -F'\t' '$3 ~ /^\?\?_7/ && $4 ~ /^[0-9a-f]+$/{print $4"\t"$3}' $R/HAND0.tsv 2>/dev/null | sort -u >> $X; G=$L/extra/$K/VT_GONE.tsv; [ -f $G ] || { G=$D/none.tsv; printf 'address\thead_table\temitter\temitter_table\n' > $G; }
BT=$W/rebuild/oracles/reloc_bindings.tsv; cp $BT $D/head_bind.tsv; export VTG_HEAD_BINDINGS=$D/head_bind.tsv; trap 'git -C $W checkout -q -- rebuild/oracles/reloc_bindings.tsv' EXIT   # table names of the kit are in the tree's list, as after the gate has applied TABLE_CHANGES.tsv
[ -f $R/HAND0.tsv ] && awk -F'\t' '$3 ~ /^\?\?_7/ && $4 ~ /^[0-9a-f]+$/{print $3"\t"$4"\t"$1}' $R/HAND0.tsv | sort -u -k1,1 >> $BT; : > $R/vt6.txt
for a in ${@:-$(cat $R/in.txt)}; do o=$R/e/$a.obj; [ -f $o ] || o=$R/cmp/$a.new.obj; h=$R/cmp/$a.head.obj; [ -f $o ] || { echo "$a no object" >> $R/vt6.txt; continue; }
 p=$(python3 $L/r/thinp.py $K $a); [ -n "$p" ] && [ -f $R/e/$p.obj ] && o=$R/e/$p.obj   # a thin row of a row of the kit: the parent object
 nt=$(llvm-objdump -t $o | grep -cF '??_7'); hv=$(llvm-objdump -t $h 2>/dev/null | grep -cF '??_7'); [ $nt -gt 0 ] || { [ $hv -gt 0 ] && echo "$a EMITS NO TABLE, HEAD $hv" >> $R/vt6.txt; continue; }
 VTG_EXTRA=$X timeout 300 nice -n 12 python3 -B $LC/vtgate2.py $o > $D/now_$a.txt 2>&1; v=$(tail -1 $D/now_$a.txt)
 timeout 300 nice -n 12 python3 -B $LC/vtgate2.py $h > $D/head_$a.txt 2>&1
 for e in $(python3 -B $LC/vtbetter.py --emitters $a $G); do [ -f $R/e/$e.obj ] && VTG_EXTRA=$X python3 -B $LC/vtgate2.py $R/e/$e.obj > $D/em/vt_$e.txt 2>&1; done
 if [ "$v" = "GATE2 OK" ]; then b=OK; VTB_HEAD_OBJ=$h python3 -B $LC/vtbetter.py $a $D/head_$a.txt $D/now_$a.txt $G $D/em > $D/b_$a.txt 2>&1; { [ "$(grep -c "??_7" $D/now_$a.txt)" -lt "$(grep -c "??_7" $D/head_$a.txt)" ] || grep -q "^$a" $G; } && grep -q "STOP " $D/b_$a.txt && b=STOP; else VTB_HEAD_OBJ=$h python3 -B $LC/vtbetter.py $a $D/head_$a.txt $D/now_$a.txt $G $D/em > $D/b_$a.txt 2>&1 && b=BETTER || b=STOP; fi
 echo "$a $b | $v" >> $R/vt6.txt; done; awk '{print $2}' $R/vt6.txt | sort | uniq -c; echo VT6_DONE >> $R/vt6.txt
