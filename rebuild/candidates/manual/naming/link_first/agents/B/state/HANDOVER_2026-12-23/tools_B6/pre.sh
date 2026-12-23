#!/bin/bash
# pre.sh kNN [--notest] : every pre-build check on the trial objects kNN/l and the thin sources that lists.sh does not run; result kNN/pre.out. pretest needs no wt3kit (it works on copies).
cd LANEROOT/p9_b6; K=$1; exec > $K/pre.out 2>&1; R=$(ls $K/thin | cut -c1-8); L=$K/l
echo "## vtpre"; rm -rf $PWD/$K/vtp; mkdir -p $K/vtp; ln -s $PWD/$L/n $K/vtp/n; ln -s $PWD/$L/h $K/vtp/h; cp $K/HAND.tsv $K/vtp/; [ -f $K/VT_GONE.tsv ] && cp $K/VT_GONE.tsv $K/vtp/; (source env3; export W=LANEROOT/wt_b6; bash ../sr/vtpre.sh $PWD/$K/vtp) 2>&1 | tail -4 | cut -c1-300
echo "## vttry"; bash tools/vttry.sh $PWD/$L 2>&1 | tail -12 | cut -c1-300
echo "## lmpre"; rm -rf $PWD/$K/lmw; mkdir -p $K/lmw; W=$PWD/wt3 bash ../sr/lmpre.sh $K/lmw $K/thin/*.cpp 2>&1 | tail -8 | cut -c1-300
echo "## usedchg"; (source env3; python3 ../sr/usedchg.py "$L/w/n{}/out" "$L/w/h{}/out" $R) 2>&1 | tail -12 | cut -c1-300
echo "## namechk"; python3 tools/namechk.py $K 2>&1 | tail -8 | cut -c1-300
echo "## newself6b"; python3 tools/newself6b.py $K 2>&1 | tail -12 | cut -c1-300
echo "## res3b"; (source env3; python3 tools/res3b.py $K) 2>&1 | tail -30 | cut -c1-300
echo "## debtpre"; (source env3; python3 tools/debtpre.py $PWD/$K $PWD/$L/n $PWD/$L/h) 2>&1 | tail -8 | cut -c1-300
echo "## nohpre"; (source env3; python3 tools/nohpre.py $K $L) 2>&1 | tail -8 | cut -c1-300
[ "$2" = --notest ] || { echo "## tests"; (source env3; python3 tools/pretest.py $PWD/$K) 2>&1 | grep -v " PASS$" | tail -12 | cut -c1-300; }
echo "PRE_DONE $(date)"
