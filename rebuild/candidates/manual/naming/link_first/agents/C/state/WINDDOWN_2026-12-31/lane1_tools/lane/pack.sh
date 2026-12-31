#!/bin/bash
# pack.sh: alltests on the drafts, tables, pack, taken, purchk, class tables, pretrial
S=/tmp/claude-0/s/912842151751/scratchpad; F=$S/lanes/CB1/v12/one11; K=C_ONE_11
source $F/envr.sh; export S L W; cd $F
export TT=$S/wt_coord; bash t/alltests.sh one11 $F/all.lst > alltests.log 2>&1; tail -3 alltests.log
nice -n 19 bash $L/t/mkkit.sh $K $F > $L/pm/mkkit_one11.out 2>&1; tail -5 $L/pm/mkkit_one11.out | cut -c1-200
cp $F/model.rows $L/k/$K/model.tsv   # mkkit.sh takes it away; with the rows outside whose file includes a text of the kit (the builder joins them itself)
P=$S/cb1tmp/pur_$K; mkdir -p $P/inc; ln -sfn $F/src $P/e; cp -rL $F/inc/. $P/inc/
(cd $W; echo "== taken"; python3 $L/t/taken.py $K | tail -4; echo "== purchk"; python3 $S/lanes/CB2/tools/purchk.py $K $P | tail -5) > pack.chk 2>&1; cat pack.chk
(cd $W; python3 $F/tabchk.py $(cat $F/all.lst) > $L/pm/tabchk_one11.out 2>&1); tail -2 $L/pm/tabchk_one11.out
nice -n 19 bash pt.sh; echo PACKEND
