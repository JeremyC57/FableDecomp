#!/bin/bash
# tchain.sh KIT RES.jsonl TIER TAG : tinst kit build loop: build -> HAND lines from relpair for LEFT rows -> rebuild -> drop rows still LEFT -> rebuild -> gate
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; KIT=$1 RES=$2 TIER=$3 T=$4
export RB_OVERRIDE=${RB_OVERRIDE:-}; K=$S/p9_lf3/kits/$KIT; O=$S/codex_review/kits/$KIT; L=$S/p9_lf22/t_$T.log; D=$S/p9_lf22/t_${T}_drop.txt; cd $S/p9_lf22; touch $D
b() { for t in 1 2; do (cd $S/p9_lf3 && bash $S/p9_lf5/tools/lf5lock.sh bash $S/p9_lf10/tools/build_kits.sh 3 $KIT) > $L.b 2>&1; cat $L.b >> $L
       grep -q "BUILD_FAILED" $L.b || return 0; echo "=== build failed, retry ($t)" >> $L; done; echo "TCHAIN_STOP build failed twice" >> $L; exit 1; }
left() { tail -n +2 $O/LEFT.tsv 2>/dev/null | cut -f1 | sort -u; }
tc=$(python3 testchk.py $KIT | cut -d' ' -f1)
if [ -n "$tc" ]; then echo "$tc" >> $D; echo "TESTCHK drop $(echo $tc)" >> $L; python3 tinst_kit.py $KIT $RES $TIER --drop $(sort -u $D | paste -sd,) >> $L; fi
echo "=== $(date +%T) build 1" >> $L; b
if [ -n "$(left)" ]; then
  python3 relpair.py $K $(left) 2>>$L > $K/relpair.out; awk -F'\t' '$1=="#AGREE"{print $2}' $K/relpair.out | sort -u >> $D
  [ -s $D ] && python3 tinst_kit.py $KIT $RES $TIER --drop $(sort -u $D | paste -sd,) >> $L
  cat $K/relpair.out | grep -v '^#' | awk -F'\t' -v OFS='\t' '{if($4 ~ /^\?/) $4="-"; print}' >> $K/HAND_ADD.tsv; sort -u -o $K/HAND_ADD.tsv $K/HAND_ADD.tsv
  echo "HAND lines: $(wc -l < $K/HAND_ADD.tsv) for $(left | wc -l) LEFT rows" >> $L
  echo "=== $(date +%T) build 2" >> $L; b
fi
for pass in 3 4; do
  [ -n "$(left)" ] || break
  tail -n +2 $O/LEFT.tsv | cut -f1,5 >> $S/p9_lf22/t_${T}_dropped.tsv; left >> $D
  echo "DROP $(left | paste -sd,)" >> $L
  python3 tinst_kit.py $KIT $RES $TIER --drop $(sort -u $D | paste -sd,) >> $L
  for x in $(cat $D); do sed -i "/^$x\t/d" $K/HAND_ADD.tsv; done
  echo "=== $(date +%T) build $pass" >> $L; b
done
n=$(grep -c . $K/ROWS.gen)
python3 $S/p9_lf21/tools/hpcheck.py $KIT >> $L
[ -n "$(left)" ] && { echo "TCHAIN_STOP left $(left | paste -sd,)" >> $L; exit 1; }
echo "=== $(date +%T) gate ($n rows)" >> $L
for g in 1 2 3; do
  (cd $S/p9_lf7 && bash $S/p9_lf5/tools/lf5lock.sh bash $S/p9_lf15/tools/gate_kits.sh 3 $KIT) > $L.g 2>&1; cat $L.g >> $L
  grep -q "HEAD_MOVED.*rebuild the kit" $L.g || break
  echo "=== $(date +%T) HEAD_MOVED: rebuild + regate ($g)" >> $L; b
  [ -n "$(left)" ] && { echo "TCHAIN_STOP left after HEAD_MOVED rebuild $(left | paste -sd,)" >> $L; exit 1; }
done
python3 $S/p9_lf21/tools/hpcheck.py $KIT >> $L; echo TCHAIN_DONE >> $L
