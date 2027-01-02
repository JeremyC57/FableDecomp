#!/bin/bash
# prebuild.sh : harmless_copy.py check for the two copies and strongdef_check.py for the row, by hand. The patch is applied for the run and taken back.
K=$L/kit_C_USED_4B; B=tools/decomp_pipeline/linux_lane/lane_tools; cd $W; export FABLE_ROOT=${W%/} FABLE_REPO=${W%/}; a=006773f0; rm -rf $L/kit_C_USED_4B/pre; mkdir -p $K/pre/own_head $K/pre/kit $K/pre/lv/00/67/$a
git apply --whitespace=nowarn $K/edits.patch || exit 1
python3 -I -B $B/pk_all/pk_all.py $K/o/$a.obj $a '--leaf=?Transfer@CActionUseDef@@UAEXAAVCPersistContext@@@Z' --tsv > $K/pre/$a.pk; cut -f1-3,5-7,10 $K/pre/$a.pk | grep NEQ
tail -n +2 $K/harm/DIFFCOPY_REF.tsv | while IFS=$'\t' read h r s x; do python3 -I -B $B/c32x/fx/cc.py $PWD/$(ls rebuild/src/compiled/${h:0:2}/${h:2:2}/*_$h.cpp) $K/pre/$h.obj > /dev/null 2>&1; echo "$h $r $(python3 $B/coordinator/kit/harmless_copy.py check $K/harm $r $h "$s" $K/o/$r.obj $K/pre/$r.pk $K/pre/$h.obj 2>&1 | tail -1) rc ${PIPESTATUS[0]}"; done
cp $K/o/$a.obj $K/pre/lv/00/67/$a/; cp $K/o/h_$a.obj $K/pre/own_head/$a.obj; printf 'address\tsymbol\tstatus\tname\n' > $K/pre/kit/SELF_SYMBOLS.tsv; cp $K/harm/* $K/pre/kit/
nice -n 10 python3 $B/coordinator/kit/strongdef_check.py $K/pre/kit $K/pre $a 2>&1 | tail -12; echo "strongdef rc ${PIPESTATUS[0]}"
git apply -R --whitespace=nowarn $K/edits.patch; git status --short | head -3
