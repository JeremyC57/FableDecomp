#!/bin/bash
# landed.sh KIT COMMIT ["extra headers,comma"] : all steps after a landing: sync, compare, claims done, push, census refill
S=/tmp/claude-0/s/912842151751/scratchpad; export S; K=${1:?}; C=${2:?}; cd $S/wt_coord || exit 1
[ -d $S/research/rd_$K/stage/rebuild ] || { echo "STOP $K is no kit of ours (no rd_$K/stage): for a landing of A only the census refill, research/refill.sh"; exit 1; }
[ -z "$(git status --porcelain | head -1)" ] || { echo "tree not clean"; git status --porcelain | head -5; exit 1; }
bash $S/research/sync.sh 2>&1 | tail -1 | cut -c1-160
git merge-base --is-ancestor $C origin/FullDecomp || { echo "STOP $C is not on FullDecomp"; exit 1; }
D=$(python3 $S/research/delchk.py $K | tail -1); echo "$D"; echo "$D" | grep -q "differ 0 absent 0" || { echo "STOP delchk"; exit 1; }
R=$S/research/rd_$K/stage/rebuild; A=$(find $R/src/compiled -name '*.cpp' | grep -oE "[0-9a-f]{8}\.cpp$" | cut -c1-8 | sort -u | paste -sd,); H=$( (cd $R/.. && find rebuild/include -type f 2>/dev/null) | sort | paste -sd,)
P=rebuild/candidates/manual/COORDINATION_CLAIMS.tsv; printf '%s\tC\t%s\tnaming\tdone\t%s landed %s\n' "$(date -u +%F)" "$(echo "$A,$H" | sed 's/^,//;s/,$//')" $K $C >> $P
git add $P; bash $S/research/cpush.sh "docs: C claims of $K done" 2>&1 | tail -1
source $S/wine/env.sh >/dev/null 2>&1; export S=/tmp/claude-0/s/912842151751/scratchpad; export L=$S/lanes/CB1 W=$S/wt_coord CENSUS_CACHE=$S/census/cache FABLE_ROOT=$S/wt_coord FABLE_REPO=$S/wt_coord; cd $W
python3 $L/t/censusfull.py $S/tmp1/need.txt | tail -1 | cut -c1-160; bash $S/research/run_cen.sh $S/tmp1/need.txt 2 >/dev/null; python3 $L/t/censusfull.py $S/tmp1/need2.txt | tail -1 | grep -oE "without a census entry.*" | cut -c1-120
echo "- $(date -u +%H:%M) real: $K LANDED $C, compared, claims done, census filled (landed.sh)" >> $S/RESUME.md; echo LANDED_DONE $K
