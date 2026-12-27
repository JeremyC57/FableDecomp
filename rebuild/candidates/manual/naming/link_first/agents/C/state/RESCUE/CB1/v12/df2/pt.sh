#!/bin/bash
# pt.sh [addr...]: kit_tests.py on fin/, test/ and inc/ of the _3 inputs (stage below $L/ktroot)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/df2; K=DF2; R=$L/ktroot; Q=$R/codex_review/kits/$K; mkdir -p $R/kit_tests; cd $W
[ "${R%/ktroot}" = "$L" ] && rm -rf "$R/codex_review/kits/DF2"; mkdir -p $Q/stage/rebuild/include
for x in $S/*; do b=$(basename $x); [ $b = codex_review -o $b = kit_tests ] || ln -sfn $x $R/$b; done
cp -r $D/inc/. $Q/stage/rebuild/include/; cp $L/v12/C_DISKFILE_2.lst $Q/rows.txt
for a in $(cat $L/v12/C_DISKFILE_2.lst); do f=$(git ls-files "rebuild/src/compiled/*_$a.cpp"); mkdir -p $Q/stage/$(dirname $f); cp $D/src/$a.cpp $Q/stage/$f; if [ -f $D/test/$a.cpp ]; then t=$(git ls-files "rebuild/tests/*$a*_test.cpp" | head -1); mkdir -p $Q/stage/$(dirname $t); cp $D/test/$a.cpp $Q/stage/$t; fi; done
S=$R nice -n 15 python3 tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/kit_tests.py $K "$@"
