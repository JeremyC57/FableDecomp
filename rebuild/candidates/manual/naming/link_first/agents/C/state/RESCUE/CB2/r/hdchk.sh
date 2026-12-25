# hdchk.sh ROWSFILE OUTDIR : HEAD objects of the rows (tree wt_cb2_h) through vtgate2 (class tables); OUTDIR/res.txt: row, OK/BAD/NOTABLE, tables that are wrong
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e_g.sh; export FABLE_EXE; D=$2; mkdir -p $D; W=$S/wt_cb2_h; cd $W; export FABLE_ROOT=$W W HT=$W FABLE_REPO=$W VTG_HEAD_BINDINGS=$W/rebuild/oracles/reloc_bindings.tsv
LC=$W/tools/decomp_pipeline/linux_lane/lane_tools/coordinator; printf '' > $D/res.txt; printf '' > $D/none.tsv
for a in $(cat $1); do f=$(git ls-files rebuild/src/compiled | grep "_$a.cpp$"); [ -n "$f" ] || { echo "$a NOT LANDED" >> $D/res.txt; continue; }
 [ -s $D/$a.obj ] || python3 -I $L/tools/hdcc.py $a $D/$a.obj > $D/$a.log 2>&1
 [ -s $D/$a.obj ] || { echo "$a COMPILE" >> $D/res.txt; continue; }
 n=$(llvm-objdump -t $D/$a.obj | grep -cF '??_7'); [ $n -gt 0 ] || { echo "$a NOTABLE" >> $D/res.txt; continue; }
 VTG_EXTRA=$D/none.tsv timeout 300 python3 -B $LC/vtgate2.py $D/$a.obj > $D/$a.vt 2>&1; v=$(tail -1 $D/$a.vt)
 echo "$a $v $(grep -E 'slots [0-9]+ BAD' $D/$a.vt | awk '{print $2,$4,$6}' | tr '\n' ';')" >> $D/res.txt; done; echo HDCHK_DONE >> $D/res.txt
