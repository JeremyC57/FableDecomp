#!/bin/bash
# mk2.sh KIT [build options]: spec files, descriptive lines, patch in headtree, then drive2
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; shift; export W=$S/wt_cb1 FABLE_ROOT=$S/wt_cb1 FABLE_REPO=$S/wt_cb1; cd $W || exit 1
[ -z "$(git status --porcelain | grep -v '^??')" ] || { echo dirty; exit 1; }
mkdir -p $L/out/$N; python3 $L/t/author.py $L/out/$N $L/k/$N.spec.tsv; [ -s $L/k/$N/DESCRIPTIVE.tsv ] && cp $L/k/$N/DESCRIPTIVE.tsv $L/out/$N/
git apply $L/k/$N.patch || exit 1
bash $L/t/drive2w.sh $N "$@"
