#!/bin/bash
# the BUILDER_PASS part of ship_c.sh alone, on made kits with planted faults (nothing is queued)
S=${S:?}; T=$(mktemp -d $S/oc/s3b/tk.XXXX); n=0; bad=0
awk '/^if ! grep -q "_GATES_PASS"/{f=1} f{print} f&&/^fi$/{exit}' $S/lfc/ship_c.sh > $T/part.sh; [ "$(wc -l < $T/part.sh)" -gt 8 ] || { echo "part not found"; exit 1; }
mk() { K=C_X_1; KD=$T/k$((++n)); mkdir -p $KD/logs $KD/stage/rebuild/src; echo 'int a;' > $KD/stage/rebuild/src/a.cpp
  printf 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\nrebuild/src/a.cpp\t%s\t1\t-\treplace\t0\nrebuild/src/old.cpp\t-\t0\t-\tdelete\t0\n' "$(sha1sum < $KD/stage/rebuild/src/a.cpp | cut -c1-40)" > $KD/FILES.tsv
  FP=$(tail -n +2 $KD/FILES.tsv | cut -f1,2 | sha1sum | cut -c1-40); echo KIT_C_X_1_PRECHECK_PASS > $KD/logs/precheck.log; sixb "${1:-5}" "${2:-5}" "${3:-0}" "${4:-0}"; }
sixb() { printf 'new-self check (X): 5 new selves (0 homes), 9 candidate objects read, %s define the self: %s identical pick-any copies, %s T3 pick-any debt, %s pre-existing outside copies listed (O)\n[step end] x\nKIT_C_X_1_BUILDER_PASS %s\n' $1 $2 $4 $3 $FP > $KD/logs/land_check.log; }
t() { local want=$1 what=$2; shift 2; out=$(K=$K KD=$KD S=$S env "$@" bash -c 'set -- "$K"; source '$T'/part.sh; echo PASSED' 2>&1); if echo "$out" | grep -q "^PASSED$"; then r=pass; else r=stop; fi; [ $r = $want ] && echo "ok   $what: $r $(echo "$out" | head -1 | cut -c1-110)" || { bad=1; echo "FAIL $what: $r $out"; }; }
mk; t pass "good kit" A=1
mk; echo KIT_C_X_1_GATES_PASS >> $KD/logs/land_check.log; t pass "full gate as before" A=1
mk; echo later >> $KD/logs/land_check.log; t stop "a line behind the pass" A=1
mk; echo CHAIN_STOP x > $KD/logs/land_check.log; t stop "stopped run" A=1
mk; sed -i s/C_X_1/C_X_2/ $KD/logs/land_check.log; t stop "pass of another kit" A=1
mk; echo KIT_C_X_1_PRECHECK_PASS > $KD/logs/land_check.log; t stop "pre-check alone" A=1
mk; rm $KD/logs/land_check.log; t stop "no log" A=1
mk; echo 'int b;' > $KD/stage/rebuild/src/a.cpp; t stop "stage file changed after the run" A=1
mk; echo 'int b;' > $KD/stage/rebuild/src/a.cpp; sed -i "s/$(echo 'int a;' | sha1sum | cut -c1-40)/$(echo 'int b;' | sha1sum | cut -c1-40)/" $KD/FILES.tsv; t stop "stage file and FILES.tsv changed" A=1
mk; rm $KD/logs/precheck.log; t stop "no pre-check" A=1
mk 7 5 2; t stop "unused copies, no review" A=1
mk 7 5 2; echo x > $KD/DIFFCOPY_OK.txt; t pass "unused copies, reviewed" SHIP_UNUSED_OK=1
mk 7 5 1; echo x > $KD/DIFFCOPY_OK.txt; t stop "one copy that is no unused old one" SHIP_UNUSED_OK=1
mk 7 5 2; echo x > $KD/DIFFCOPY_OK.txt; echo x > $KD/DIFFCOPY_REF.tsv; t stop "a copy that code uses" SHIP_UNUSED_OK=1
mk 7 5 2; t stop "unused copies, SHIP_GENDTOR set" SHIP_GENDTOR=00401000
mk 7 5 2 1; echo x > $KD/DIFFCOPY_OK.txt; t stop "a T3 debt" SHIP_UNUSED_OK=1
[ $bad = 0 ] && echo "test_ship_builder: OK" || echo "test_ship_builder: FAILED"
