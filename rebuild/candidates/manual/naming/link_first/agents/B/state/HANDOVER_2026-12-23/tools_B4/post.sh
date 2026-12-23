#!/bin/bash
# post.sh KDIR KIT [HOMES.txt] : assemble, leafeq, copies, tests, 6b alone, pre-check (all in $W). Stops at the first failure.
source LANEROOT/p9_b4.env; K=$1; N=$2; T=$S/p9_b4/tools; KD=$S/codex_review/kits/$N; cd $W
git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming; git fetch -q origin FullDecomp && git checkout -q --detach FETCH_HEAD || exit 3; echo "base $(git log -1 --format=%h)"
W=$S/p9_b4/w2 python3 $T/kitfin.py $K $N; export FABLE_ROOT=$W
python3 -I $LT/coordinator/kit/local_models.py $KD HEAD > $KD/logs/local_models.log 2>&1; grep -v "^REVIEW" $KD/logs/local_models.log; grep -c "^REVIEW" $KD/logs/local_models.log; tail -1 $KD/logs/local_models.log | grep -q " OK$" || { echo POST_STOP local_models; exit 1; }
KDIR=$K python3 $T/proof.py $N | cut -c1-330; tail -1 $KD/logs/leafeq.txt | grep -q ' 0 not equal' || { echo POST_STOP leafeq; exit 1; }; python3 $S/p9_b4/tools/gained.py $N || { echo POST_STOP copies; exit 1; }
if [ -n "$3" ]; then python3 $T/copies.py $N $3 || { echo POST_STOP copies.py; exit 1; }; touch $K/COPY_DEBT.txt; awk 'NR>1 && $1!="COPIES" && $3!="IDENTICAL"{print $1" "$2}' $KD/logs/copies.txt | grep -vxFf $K/COPY_DEBT.txt && { echo POST_STOP comdat; exit 1; }; fi   # COPY_DEBT.txt: copies that HEAD's object holds in the same bytes
[ "$(wc -l < $KD/NEW_ROWS.tsv)" -gt 1 ] && { python3 $LT/coordinator/kit/apply_new_rows.py $KD/NEW_ROWS.tsv || { echo POST_STOP new_rows; exit 1; }; }   # step 2 of the gate, for kit_tests.py
python3 $LT/coordinator/kit/catalog_edits.py $KD || { echo POST_STOP catalog; exit 1; }   # the gate's step 1b: kit_tests.py reads flags and PassPattern from the catalogue
python3 $LT/link_first/coordinator/kit_tests.py $N > $KD/logs/kit_tests.log 2>&1; grep -v ' PASS$' $KD/logs/kit_tests.log | tail -5; tail -1 $KD/logs/kit_tests.log | grep -q ' 0 not PASS' || { echo POST_STOP tests; exit 1; }
git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming
[ -f $K/SELF_ADD.tsv ] && for a in $(cut -f1 $K/SELF_ADD.tsv); do cp $S/p9_b4/pf/$N/o/$a.n.obj $K/out/_work/obj/$a.new.obj; cp $S/p9_b4/pf/$N/o/$a.h.obj $K/out/_work/obj/$a.head.obj; done   # owners the builder did not compile: the step-5 pre-check reads proof.py's objects
bash $T/sd.sh $N 14 $K > $S/p9_b4/pf/sd_$N.log 2>&1; cat $S/p9_b4/pf/sd_$N.log; python3 $S/p9_b4/tools/stops.py $N $S/p9_b4/pf/sd_$N.log || { echo POST_STOP step5; exit 1; }; grep -q '^rc=0' $S/p9_b4/pf/sd_$N.log || { echo POST_STOP 6b; exit 1; }
python3 $T/outside.py $K $N || { echo POST_STOP outside; exit 1; }
python3 $LT/link_first/coordinator/slot_name_check.py $KD 2>&1 | tail -4
bash $T/pre.sh $N 4; echo POST_DONE $N
