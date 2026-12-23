#!/bin/bash
[ -n "$1" ] || { echo "KIT missing"; exit 1; }
# strict.sh KIT : (ED3, from NE4) the gate's step 4 (strict leaf + strict headers) and 4c (call targets) for the rows of a built kit, with the kit's edits standing in the worktree
# (right after `build`, before restore.sh). Writes <kit>/logs/strict_leaf.log. The pre-check skips these steps.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED3.env; export WINEPREFIX=$S/wine/prefix2; cd $W
T=tools/decomp_pipeline/linux_lane/lane_tools; k=$1; K=$KITS/$k; D=$L/st_$k; rm -rf "$D"; mkdir -p $D/rs $D/rp; log=$K/logs/strict_leaf.log; : > $log
while IFS=$'\t' read -r p r; do cmp -s <(tr -d '\r' < "$p") <(tr -d '\r' < "$K/stage/$p") || echo "TREE DIFFERS FROM KIT $p"; done < <(tail -n +2 $K/FILES.tsv) | tee -a $log
hp=$(cat $K/HDR_AS_HEAD.txt 2>/dev/null | tr '\n' ' '); all=$(tr -d '\r' < $K/rows.txt); st=$(grep -v -x -F -f <(tr ' ' '\n' <<<"$hp" | grep . || echo NONE) <<<"$all" | tr '\n' ' '); n=0
one() { python3 $T/recheck.py $D/$1 --with-includers $2 > $D/$1.txt 2>&1 || { echo "recheck failed"; tail -2 $D/$1.txt; }; timeout 3000 nice -n 10 python3 -u $T/coordinator/kit/vland_par.py $D/$1/payload.json $D/$1/oracle.tsv --recheck-landed 2>&1 </dev/null | grep -E '^[0-9a-f]{8} ' >> $log
  m=$(python3 -c "import json;print(len(json.load(open('$D/$1/payload.json'))['result']['authored']))"); n=$((n+m)); }
export LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_CLEANUP_DIR=$K
[ -z "${st// /}" ] || LANDVERIFY_STRICT_HEADERS=1 one rs "$st"; [ -z "${hp// /}" ] || one rp "$hp"
ok=$(grep -cE '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH) +PASS ' $log); grep -vE '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH) +PASS ' $log | cut -c1-260
echo "strict leaf + headers: $ok / $n MATCH or RELOCATION_MATCH with PASS" | tee -a $log
