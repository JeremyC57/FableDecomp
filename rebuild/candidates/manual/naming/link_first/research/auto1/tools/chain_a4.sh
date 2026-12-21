#!/bin/bash
# chain_a4.sh (chain_a1.sh with the census-40 tracker dump as the base reference) KIT RES.jsonl ONLY.txt : AUTO1 copy of LF22 tchain3's build loop (build -> relpair HAND lines for leafeq-LEFT rows -> drop other
# LEFT -> rebuild, up to 3 builds). Never gates (gate_a1.sh does, after census FINAL_OK).
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; KIT=$1; RES=$2; ONLY=$3; A=$S/auto1; K=$A/kits_in/$KIT; O=$A/kits/$KIT; D=$A/work/${KIT}_drop.txt; touch $D
cd $A
mk() { AUTO1_ONLY=$ONLY BASEJSON=$A/work/base_r40.json python3 tools/tinst_kit_a1.py $KIT $RES B --drop "$(sort -u $D | paste -sd,)" | tail -1; for x in $(cat $D); do sed -i "/^$x\t/d" $K/HAND_ADD.tsv; done; }
mk
for pass in 1 2 3; do
  bash tools/build_a1.sh $KIT > work/${KIT}_b$pass.log 2>&1; grep -E "^build:|LEFT lines|BUILD_FAILED" work/${KIT}_b$pass.log
  [ -s $O/LEFT.tsv ] && [ $(tail -n +2 $O/LEFT.tsv | wc -l) -gt 0 ] || { echo "CHAIN_BUILT pass $pass"; exit 0; }
  tail -n +2 $O/LEFT.tsv | cut -f1,5 >> work/${KIT}_left_all.tsv
  if [ $pass = 1 ]; then
    L=$(tail -n +2 $O/LEFT.tsv | grep "objeq_rename and leafeq fail" | cut -f1 | sort -u)
    tail -n +2 $O/LEFT.tsv | grep -v "objeq_rename and leafeq fail" | cut -f1 | sort -u >> $D
    [ -n "$L" ] && python3 tools/relpair.py $K $L 2>>work/${KIT}_relpair.err > $K/relpair.out
    awk -F'\t' '$1=="#AGREE"{print $2}' $K/relpair.out | sort -u >> $D
    grep -v '^#' $K/relpair.out | awk -F'\t' -v OFS='\t' '{if($4 ~ /^\?/) $4="-"; print}' >> $K/HAND_ADD.tsv; sort -u -o $K/HAND_ADD.tsv $K/HAND_ADD.tsv
  else
    tail -n +2 $O/LEFT.tsv | cut -f1 | sort -u >> $D
  fi
  mk
done
echo CHAIN_STOP_LEFT
