#!/bin/bash
# hchain.sh KIT ROWS TAG : hand kit: build -> (LEFT) HAND lines from relpair -> rebuild -> gate. Log p9_lf22/h_TAG.log
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; KIT=$1 N=$2 T=$3
K=$S/p9_lf3/kits/$KIT; O=$S/codex_review/kits/$KIT; L=$S/p9_lf22/h_$T.log; cd $S/p9_lf22
b() { (cd $S/p9_lf3 && bash $S/p9_lf5/tools/lf5lock.sh bash $S/p9_lf10/tools/build_kits.sh 3 $KIT) >> $L 2>&1; }
left() { tail -n +2 $O/LEFT.tsv 2>/dev/null | cut -f1 | sort -u; }
echo "=== $(date +%T) build 1" >> $L; b
if [ -n "$(left)" ]; then
  python3 relpair.py $K $(left) 2>>$L | grep -v '^#' | awk -F'\t' -v OFS='\t' '{if($4 ~ /^\?/) $4="-"; print}' >> $K/HAND_ADD.tsv; sort -u -o $K/HAND_ADD.tsv $K/HAND_ADD.tsv
  echo "HAND lines now $(wc -l < $K/HAND_ADD.tsv)" >> $L; echo "=== $(date +%T) build 2" >> $L; b
fi
python3 $S/p9_lf21/tools/hpcheck.py $KIT >> $L
[ -n "$(left)" ] && { echo "HCHAIN_STOP left $(left | paste -sd,)" >> $L; exit 1; }
echo "=== $(date +%T) gate" >> $L
for g in 1 2 3; do
  (cd $S/p9_lf7 && bash $S/p9_lf5/tools/lf5lock.sh bash $S/p9_lf15/tools/gate_kits.sh 3 $KIT) > $L.g 2>&1; cat $L.g >> $L
  grep -q "HEAD_MOVED.*rebuild the kit" $L.g || break
  echo "=== $(date +%T) HEAD_MOVED: rebuild + regate ($g)" >> $L; b
  [ -n "$(left)" ] && { echo "HCHAIN_STOP left after HEAD_MOVED rebuild $(left | paste -sd,)" >> $L; exit 1; }
done
python3 $S/p9_lf21/tools/hpcheck.py $KIT >> $L; echo HCHAIN_DONE >> $L
