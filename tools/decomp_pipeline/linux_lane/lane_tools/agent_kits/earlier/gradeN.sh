#!/bin/bash
# gradeN.sh <batch>: new-row batch: mkb (rows.tsv + payload), clang gate, oracle, strict vland, vtgate, pk_all per row, relsym. Waits on the landing flag.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF32; W=$S/w23/wt_DEF32; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; B=$1; BD=$A/batches/$B; cd $W
python3 $A/gen/mkb.py $BD
bash $A/gen/chk.sh $BD >/dev/null || { echo "CLANG GATE FAIL"; exit 1; }
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
python3 $T/chunk_pool/oracle_from_exe.py $BD/rows.tsv DEF32_$B >/dev/null 2>&1
rm -rf $A/lvw_$B
FABLE_ROOT=$W FABLE_HDR_OVERLAY=$A/HEADERS LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$A/lvw_$B timeout 1800 python3 -u $T/vland.py $BD/payload.json $S/batch/DEF32_${B}_oracle.tsv > $BD/vland.log 2>&1
grep -E '^[0-9a-f]{8} ' $BD/vland.log | awk '{print $1,$2,$3}'
echo "WARN/RELOC_IDENTITY lines: $(grep -ciE 'warn|RELOC_IDENTITY' $BD/vland.log)"
python3 $A/gen/vtgate.py $(find $A/lvw_$B -name "*.obj" | grep -v '_test\|\.t\.obj') > $BD/VTGATE.txt 2>&1; echo "vtgate: $(grep -c 'UNBOUND=0' $BD/VTGATE.txt) clean / $(grep -c 'UNBOUND' $BD/VTGATE.txt)"
tail -n +2 $BD/rows.tsv | while IFS=$'\t' read a mod nm len; do
  o=$(find $A/lvw_$B -name "$a.obj" | head -1); leaf=$(grep -h "^// Leaf:" $BD/src/*_$a.cpp | head -1 | awk '{print $3}')
  python3 $T/pk_all/pk_all.py $o $a --tsv --merge-anon --fold-eg --leaf="$leaf" > $BD/pk_$a.tsv 2>&1
  echo "$a pk NEQ=$(awk -F'\t' '$1=="NEQ"' $BD/pk_$a.tsv | wc -l) EQ=$(awk -F'\t' '$1=="EQ"' $BD/pk_$a.tsv | wc -l)"
  awk -F'\t' '$1=="NEQ"{print "   NEQ",$3,$6,$7,$10}' $BD/pk_$a.tsv | cut -c1-160
done
python3 $A/gen/relsym.py $A/lvw_$B $BD/rows.tsv 2>&1 | tail -6 > $BD/RELSYM.txt; cat $BD/RELSYM.txt
