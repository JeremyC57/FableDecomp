#!/bin/bash
# sweep.sh : grade every landed respell unit (new strict, HEAD plain), objcmp, pairs. chunks under $S/naming/sweep/cNN
source $S/wine/env.sh >/dev/null 2>&1; cd /home/user/FableDecomp; L=tools/decomp_pipeline/linux_lane/lane_tools; T=$S/naming/tools
for G in $S/naming/sweep/c*; do
  [ -f $G/DONE ] && continue
  mkdir -p $G/head; python3 $L/recheck.py $G/head $(cut -f1 $G/units.tsv) > $G/recheck.log 2>&1
  python3 $T/mkpay.py $G >> $G/recheck.log 2>&1 || { echo MKPAY_FAIL > $G/FAIL; continue; }
  LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$G/wnew timeout 7200 python3 $L/vland.py $G/new/payload.json $G/new/oracle.tsv --recheck-landed > $G/new/grade.log 2>&1 </dev/null
  LANDVERIFY_WORK=$G/whead timeout 7200 python3 $L/vland.py $G/head/payload.json $G/head/oracle.tsv --recheck-landed > $G/head/grade.log 2>&1 </dev/null
  python3 $T/cmp.py $G > /dev/null 2>&1; python3 $T/pairs.py $G new > /dev/null 2>&1; python3 $T/pairs.py $G head >/dev/null 2>&1
  find $G/wnew $G/whead -type f \( -name '*.exe' -o -name '*.t.obj' -o -name '*.cpp' -o -name '*.pdb' -o -name '*.ilk' \) -delete 2>/dev/null
  touch $G/DONE; echo "$(date +%T) $(basename $G) done" >> $S/naming/sweep/progress.log
done
echo ALLDONE >> $S/naming/sweep/progress.log
