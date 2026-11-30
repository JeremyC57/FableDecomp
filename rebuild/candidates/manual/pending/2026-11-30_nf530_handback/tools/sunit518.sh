#!/usr/bin/env bash
# sunit518.sh <b> <objdir>: s_unit_check (repo copy, unchanged) over a sandbox root (symlinks made only with ln -sfn) whose
# rebuild/src/compiled holds batch <b>'s owner and thin texts at their catalog Source paths and the repo everywhere else; --objdir = the
# NEW objects. Then the planted control: the same with the thin row's Leaf ??_9@$BA@AE changed to the absent ??_9@$BIA@AE (must FAIL).
: ${S:?}; W=$S/w22/agentNF530; b=$1; OD=$2; R=/home/user/FableDecomp; CLEAN=$R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
for v in real plant; do
  RT=$W/work/su_${b}_$v/root; python3 $CLEAN $W $W/work/su_${b}_$v > /dev/null 2>&1; mkdir -p $RT/rebuild/src/compiled $RT/rebuild/include
  for x in docs ghidra_out refs tools; do ln -sfn $R/$x $RT/$x; done
  for x in $R/rebuild/*; do n=$(basename $x); case $n in src|include) ;; *) ln -sfn $x $RT/rebuild/$n;; esac; done
  for x in $R/rebuild/include/*; do ln -sfn $x $RT/rebuild/include/$(basename $x); done
  for x in $R/rebuild/src/*; do n=$(basename $x); [ $n = compiled ] || ln -sfn $x $RT/rebuild/src/$n; done
  for a in $(cat $W/batches/$b/rows.txt); do
    s=$(grep -A3 "Address = '$a'" $R/rebuild/build_candidates.ps1 | grep "Source =" | head -1 | sed "s/.*Source = '//;s/'//")
    d1=${s%%/*}; rest=${s#*/}; d2=${rest%%/*}
    if [ ! -d $RT/rebuild/src/compiled/$d1 ] || [ -L $RT/rebuild/src/compiled/$d1 ]; then
      [ -L $RT/rebuild/src/compiled/$d1 ] && python3 $CLEAN $W $RT/rebuild/src/compiled/$d1 > /dev/null
      mkdir -p $RT/rebuild/src/compiled/$d1; for y in $R/rebuild/src/compiled/$d1/*; do ln -sfn $y $RT/rebuild/src/compiled/$d1/$(basename $y); done; fi
    if [ -L $RT/rebuild/src/compiled/$d1/$d2 ]; then python3 $CLEAN $W $RT/rebuild/src/compiled/$d1/$d2 > /dev/null
      mkdir -p $RT/rebuild/src/compiled/$d1/$d2; for y in $R/rebuild/src/compiled/$d1/$d2/*; do ln -sfn $y $RT/rebuild/src/compiled/$d1/$d2/$(basename $y); done; fi
    [ -L $RT/rebuild/src/compiled/$s ] && python3 $CLEAN $W $RT/rebuild/src/compiled/$s > /dev/null
    if [ $v = plant ]; then sed 's|// Leaf: ??_9@\$BA@AE|// Leaf: ??_9@$BIA@AE|' $W/batches/$b/rows/$a.cpp > $RT/rebuild/src/compiled/$s; else cp $W/batches/$b/rows/$a.cpp $RT/rebuild/src/compiled/$s; fi
  done
  for x in $R/rebuild/src/compiled/*; do n=$(basename $x); [ -e $RT/rebuild/src/compiled/$n ] || ln -sfn $x $RT/rebuild/src/compiled/$n; done
  python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/s_unit_check.py $RT --objdir $OD > $W/work/su_${b}_$v.out 2>&1
done
echo done > $W/work/su_$b.done
