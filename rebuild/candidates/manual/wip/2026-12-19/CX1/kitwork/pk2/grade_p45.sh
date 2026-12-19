#!/bin/bash
S=$S; cd $S/p9_cx1
while IFS=$'\t' read -r a leaf T mem pat; do
  len=; [ "$mem" = PKCTRList ] && len=18
  r=$(CXROOT=$S/p9_cx1/proot_t nice -n 15 bash tools/tryc.sh kitwork/pk2/out/$a.cpp $a "$len" "$leaf" 2>&1 | tail -1)
  t=-; if [ -f kitwork/pk2/out/${a}_test.cpp ]; then t=$(CXROOT=$S/p9_cx1/proot_t nice -n 15 bash tools/runtest.sh kitwork/pk2/out/${a}_test.cpp $a "$pat" 2>&1 | tail -1); fi
  echo -e "$a\t$T\t$mem\t$r\ttest=$t"
done < kitwork/pk2/out/ROWS.p45.tsv
echo GRADE_DONE
