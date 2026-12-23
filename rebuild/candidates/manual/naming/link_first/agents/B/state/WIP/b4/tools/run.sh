#!/bin/bash
# run.sh KDIR KIT ROWS N : newest FullDecomp, build with the shared builder, checks and gate; stops when the builder does not prove N rows
source /opt/fable_lane/p9_b4.env; cd $S/p9_b4; K=$1; : > $K/post.log; rm -f $K/gate.out
bash tools/throw.sh; git -C w2 log -1 --format=%h > $K/BASE; bash tools/build.sh $PWD/$K $2 $PWD/$3 > $K/run.log 2>&1; tail -12 $K/run.log | cut -c1-400
cat $K/out/EXPECTED_MOVES.tsv $K/out/FINDINGS.tsv $K/out/DEFINER_KEPT.tsv; [ -f $K/MOVES_FIXED ] || cp $K/out/EXPECTED_MOVES.tsv $K/MOVES.tsv
git -C w2 checkout -q -- rebuild; git -C w2 clean -fdq rebuild; grep -q "$4 rows proven" $K/run.log || { echo ALL_DONE build >> $K/post.log; exit 1; }
bash tools/seqN.sh $K $2 > $K/chain.log 2>&1; echo ALL_DONE >> $K/post.log; grep -v 'EQUAL LEAFEQ PASS' $K/post.log | tail -30 | cut -c1-300; tail -5 $K/gate.out | cut -c1-300
