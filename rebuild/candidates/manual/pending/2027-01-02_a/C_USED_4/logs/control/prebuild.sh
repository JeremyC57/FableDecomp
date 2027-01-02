#!/bin/bash
# prebuild.sh : the checks that stopped the first build, by hand over all rows: harmless_copy.py check for all pairs of harm, strongdef_check.py for the 14 rows. The patch is applied for the run and taken back.
K=$L/kit_C_USED_4; B=tools/decomp_pipeline/linux_lane/lane_tools; cd $W; export FABLE_ROOT=${W%/} FABLE_REPO=${W%/}; rm -rf $K/pre; mkdir -p $K/pre
git apply --whitespace=nowarn $K/edits.patch || exit 1
tail -n +2 $K/harm/DIFFCOPY_REF.tsv | while IFS=$'\t' read h a s r; do o=$K/o/$a.obj; [ $a = 00676ad0 ] && o=$K/o/00676be0.obj
  leaf=$(grep -h '^// Leaf:' rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp | head -1 | awk '{print $3}')
  [ -f $K/pre/$a.pk ] || python3 -I -B $B/pk_all/pk_all.py $o $a "--leaf=$leaf" --tsv > $K/pre/$a.pk
  [ -f $K/pre/$h.obj ] || python3 -I -B $B/c32x/fx/cc.py $PWD/$(ls rebuild/src/compiled/${h:0:2}/${h:2:2}/*_$h.cpp) $K/pre/$h.obj > /dev/null 2>&1
  echo "$h $a $(python3 $B/coordinator/kit/harmless_copy.py check $K/harm $a $h "$s" $o $K/pre/$a.pk $K/pre/$h.obj 2>&1 | tail -1) rc ${PIPESTATUS[0]}"; done
R="006bc290 0074c5f0 0077ce00 007b1f10 007b5740 007b7d20 007d0070 007d0a40 007e81b0 00676be0 00676ad0 00452045 0040fef0 00450ba0"
for a in $R; do d=$K/pre/lv/${a:0:2}/${a:2:2}/$a; mkdir -p $d $K/pre/own_head; o=$a; [ $a = 00676ad0 ] && o=00676be0; cp $K/o/$o.obj $d/$a.obj; cp $K/o/h_$a.obj $K/pre/own_head/$a.obj; done
mkdir -p $K/pre/kit; printf 'address\tsymbol\tstatus\tname\n00676ad0\t??1?$CPersistTraits@VCThingComponentSet@@@@QAE@XZ\n' > $K/pre/kit/SELF_SYMBOLS.tsv; cp $K/harm/* $K/pre/kit/
nice -n 10 python3 $B/coordinator/kit/strongdef_check.py $K/pre/kit $K/pre $R 2>&1 | tail -25; echo "strongdef rc ${PIPESTATUS[0]}"
git apply -R --whitespace=nowarn $K/edits.patch; git status --short | head -3
