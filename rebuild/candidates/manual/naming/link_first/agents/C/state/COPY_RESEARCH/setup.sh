#!/bin/bash
# setup.sh SCRATCH TREE : lays the tools of the copy research down under SCRATCH/cr (links to wine, dl, pdb, census; TREE = worktree at FullDecomp b58e6122fa's sources), all paths rewritten
set -e; SC=$1; TREE=$2; H=$(cd "$(dirname "$0")"; pwd); R=$SC/cr; [ -d "$SC/wine" ] && [ -d "$TREE/rebuild" ] || { echo "SCRATCH/wine or TREE missing"; exit 1; }
mkdir -p $R; cp -r $H/root/. $R/; for x in wine dl pdb census; do [ -e $SC/$x ] && ln -sfn $SC/$x $R/$x; done; ln -sfn $TREE $R/wt_coord
cat $R/tmp1/cp/ALL_WRONG_0*.tsv > $R/tmp1/cp/ALL_WRONG.tsv; rm $R/tmp1/cp/ALL_WRONG_0*.tsv
grep -rlF /tmp/claude-0/s/912842151751/scratchpad $R/tmp1 $R/research $R/lanes | xargs sed -i "s#/tmp/claude-0/s/912842151751/scratchpad#$R#g"
sed "s#/tmp/claude-0/s/912842151751/scratchpad#$R#g" $H/workflow.js > $R/workflow.js
mkdir -p $R/tmp1/cps/sl $R/tmp1/ws/out; cp $H/../NAMING_WORKSET_2026-12-28/research/*.jsonl $R/tmp1/ws/out/
. $R/tmp1/cps/env.sh; python3 $H/mkleaf.py $LEAFHOMES $H/leaf_diff.tsv
echo "expected 58441 $(cat $H/leaf_sha.txt)"; echo SETUP_DONE
