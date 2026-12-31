#!/bin/bash
# basejoin.sh KIT: rows of the base kits (k/KIT/base.lst) that are NOT in KIT but whose preprocessed text changes by KIT's headers or files: they join KIT (hdrpre_kit.sh leaves them out: 26 Dec, 0x00C09AD0 in C_BANK_CLASS_1)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=${1:?}; Z=ZBASE_$K; T=$L/v12/one03/kt; export S FABLE_ROOT; mkdir -p $L/k/$Z; cp $L/k/$K/base.lst $L/k/$Z/base.lst; : > $L/k/$Z.patch
bash $L/v12/one03/t/ktree.sh $Z | grep FAILED; bash $L/v12/one03/t/ktree.sh $K | grep FAILED
cat /dev/null $(for b in $(cat $L/k/$K/base.lst); do echo $L/pm/pt_$b.lst; done) | sort -u | grep -vxFf $L/pm/pt_$K.lst > $L/pm/bj_$K.rows; wc -l < $L/pm/bj_$K.rows
cd $T/$Z && nice -n 19 python3 -I $S/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py $T/$Z/rebuild/include $T/$K/rebuild/include $L/pm/bj_$K.tsv $L/pm/bj_$K.rows
for a in $(cat $L/pm/bj_$K.rows); do f=$(ls rebuild/src/compiled/*/*/*_$a.cpp 2>/dev/null); [ -z "$f" ] && echo "NOFILE $a" && continue; cmp -s $f ../$K/$f || echo "FILE $a"; done
cut -f1,2,5 $L/pm/bj_$K.tsv | sort -u; cd $L; rm -rf "${T:?}/${Z:?}" "${T:?}/${K:?}" "${L:?}/k/${Z:?}" "$L/k/${Z:?}.patch"; echo BJEND
