#!/bin/bash
# take.sh KIT SAVEDIR : take a gated kit of the second machine from origin/FullDecomp-B, compare it with what main read
S=/tmp/claude-0/s/912842151751/scratchpad; N=$1; R=$2; D=$S/codex_review/kits; cd $S/wt_coord || exit 1
P=rebuild/candidates/manual/naming/link_first/agents/C/state/HANDOVER_TABLES/B2/kits/$N; T=$(mktemp -d $S/tmp1/take_XXXX)
git archive origin/FullDecomp-B $P | tar -x -C $T || exit 1
diff -r $T/$P/stage $R/stage > /dev/null && echo "stage same as read" || { echo "STAGE DIFFERS"; exit 1; }
diff $T/$P/README.md $R/README.md | cut -c1-600
[ -e $D/$N ] && mv $D/$N $(mktemp -d $S/tmp1/old_XXXX)/; cp -r $T/$P $D/$N
KITS=$D bash $S/lanes/CB1/t/stagesha.sh $N | head -1; echo "files $(find $D/$N -type f | wc -l)"; cat $D/$N/logs/GATED_AT.txt; tail -1 $D/$N/logs/land_check.log; tail -1 $D/$N/logs/kit_tests.log
grep -rlE "@(gmail|hotmail|outlook|yahoo)|https?://" $D/$N | head; find $D/$N -size +400k
