#!/bin/bash
# hown.sh KDIR : rows whose data relocations change name and offset together (EXTRA_RULES "DATA_ADDEND rows in the build step"): the shared handown.py stages them from KDIR/ho
# (HANDOWN.in, DATA_ADDEND.tsv, src/, tests/), gate step 7d proves them; here the same leafeq --data-addend runs first. Then the files go into the tree for the later checks.
source /opt/fable_lane/p9_b6/env2; K=$1; H=$K/ho; cd $W || exit 1
rm -rf $H/_work; mkdir -p $H/_work/obj; cp $K/out/_work/head_pairs.json $H/_work/
python3 $LT/link_first/agent_tools/CX1/handown.py $H $K/out || exit 1
for f in $H/tests/*_test.cpp; do [ -e $f ] || continue; a=$(basename $f _test.cpp); sp=$(git ls-files "rebuild/tests/*_${a}_test.cpp"); [ -n "$sp" ] || exit 1
  mkdir -p $K/out/stage/$(dirname $sp); cp $f $K/out/stage/$sp
  printf '%s\t%s\t%s\t%s\t%s\t%s\n' $sp $(sha1sum < $f | cut -d' ' -f1) $(wc -l < $f) stage/$sp replace $(git show HEAD:$sp | sha1sum | cut -d' ' -f1) >> $K/out/FILES.tsv; cp $f $sp; done
[ -f $H/TABLE_ADD.tsv ] && cat $H/TABLE_ADD.tsv >> $K/out/TABLE_CHANGES.tsv
bash $S/p9_b6/tools/hownobj.sh $K || exit 1
exit 0
