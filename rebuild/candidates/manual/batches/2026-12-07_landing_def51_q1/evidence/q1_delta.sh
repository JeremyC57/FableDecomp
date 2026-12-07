#!/bin/bash
# q1_delta.sh <root> <run dir> <work dir> [list]: the Q50-1 census delta at landing. <root> = the tree to check (repo or a worktree),
# with the lane env sourced and S set. Without [list]: closure.py over <root>, minus this run's evidence/closure.txt = includers that landed
# after wt_DEF51. Each is compiled HEAD v NEW (census51.py SWAP mode: 3 per-worker copies of <root>/rebuild/include, the run's header
# swapped in between the two compiles; the run's rows/ give the opt-out rows' NEW source). Every line must read SAME or ALIGN
# (a DIFF needs pass-2 triage as in CENSUS_SUMMARY.txt).
set -e; ROOT=$1; R=$2; WK=$3; E=$R/evidence; mkdir -p $WK; cd $ROOT
if [ -n "$4" ]; then cp $4 $WK/delta.txt; else
  python3 $E/closure.py . rebuild/include/engine/CSubDefClassBase.h $WK/closure_now.txt rebuild tools lift share_openfable refs
  comm -13 <(sort $E/closure.txt) <(sort $WK/closure_now.txt) > $WK/delta.txt; fi
echo "delta: $(wc -l < $WK/delta.txt) files"
for k in 0 1 2; do rm -rf $WK/tree_w$k; cp -r $ROOT/rebuild/include $WK/tree_w$k; done
cp $E/census51.py $E/coffeq.py $WK/
W=$ROOT SWAP=1 NEWH=$R/HEADERS/engine/CSubDefClassBase.h python3 $WK/census51.py $WK/delta.txt $WK/obj 3 $WK/tree $R/rows | tee $WK/delta.log
rm -rf $WK/tree_w0 $WK/tree_w1 $WK/tree_w2
