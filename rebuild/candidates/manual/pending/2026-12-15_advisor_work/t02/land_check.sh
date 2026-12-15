#!/bin/bash
# land_check.sh [OUT] : apply this table-only reloc_bindings kit to the tree the script sits in and run every gate; nothing is committed.
# Land it with coordinator/c32/land_followon.sh (KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv), which runs this
# script, checks the last line `<KIT>_GATES_PASS`, writes the batch record and commits with fin.sh. README.md has the gate table.
#   0. clean landing paths; the tree's code, catalog, oracles (but data_vas / string_vas, which fin.sh regenerates and no gate reads),
#      manifest and labels equal BASE (the commit the kit was measured on) and the table's sha1 is TABLE_SHA1_BEFORE: otherwise stop with "regenerate" (tools/regen.sh rebuilds the kit at the new HEAD)
#   1. proof (tools/tablegate.py proof): every add proven by the census cache ($S/census/cache, keyed by source sha1), and the grader's
#      one table read (reloc_identity.check RELOC_CONFLICT) evaluated over every catalog row before and after: no warning gained or lost
#   2. baselines: tracker (naming_status --dump-rec), descriptive_check.py, bindings_multi_check.py
#   3. EVERY witness row (+ VT_ROWS) recompiled fresh with the census worker (tools/fid.py, about 0.2 s a row): its (symbol, target)
#      lines must equal the cache the proof read (so each add is re-proven live at the landing HEAD); pk_all and vtgate2 with the table
#      before on a seeded sample of those objects (SAMPLE rows + VT_ROWS; pk_all is about 1 s an object)
#   4. apply_table TABLE_CHANGES.tsv (misses 0; multi-target count unchanged)
#   5. pk_all and vtgate2 on the same objects with the table after: delta == PK_DELTA.tsv / VT_DELTA.tsv (the table is pk_all's
#      address source b and vtgate2's slot bindings; bytes cannot change, so only these readers can move)
#   6. descriptive_check.py after: delta == DESCRIPTIVE_DELTA.tsv; multi-target after == MULTI_AFTER (default: before)
#   (3b) LINKAGE.tsv, when present: each static line's fresh witness object defines the symbol with storage class 3
#   7. tracker after v baseline: status moves == EXPECTED_MOVES.tsv and spelling-count changes == SPELLING_MOVES.tsv, exactly
#      (the agree -> split moves are the measurement correction RULINGS Q3 waives: the split already exists in the landed objects)
# MEASURE=1 (regen.sh only, never in the shared checkout): write the expected files instead of comparing.
# Env: S (scratch lane root). Run from a clean checkout.
set -u -o pipefail
: "${S:?set S}"; N=$(cd "$(dirname "$0")" && pwd); cd "$(git -C "$N" rev-parse --show-toplevel)"; R=$PWD; NR=${N#$R/}; KIT=$(basename $N)
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$R W=$R FABLE_REPO=$R PYTHONDONTWRITEBYTECODE=1 S
LT=tools/decomp_pipeline/linux_lane/lane_tools; LC=$LT/coordinator; TG="python3 $NR/tools/tablegate.py"
L=${1:-$S/land_adv_$KIT}; rm -rf $L; mkdir -p $L/big; MEASURE=${MEASURE:-0}; M=""; [ "$MEASURE" = 1 ] && M=--measure
CACHE=${CENSUS_CACHE:-$S/census/cache}; SAMPLE=${SAMPLE:-120}
stop() { echo "CHAIN_STOP $*"; exit 1; }
[ "$MEASURE" = 1 ] && [ "$R" = /home/user/FableDecomp ] && stop "MEASURE=1 is for regen.sh in a scratch worktree"
pgrep -x wineserver32 >/dev/null || { (setsid wineserver -p </dev/null >/dev/null 2>&1 &); sleep 1; (setsid wine cmd /c echo boot </dev/null >/dev/null 2>&1 &); sleep 6; }
# 0. base
[ -z "$(git status --porcelain -- rebuild/src rebuild/tests rebuild/include rebuild/oracles rebuild/manifest rebuild/build_candidates.ps1 ghidra_out)" ] || stop "dirty tree under the landing paths"
BASE=$(cat $NR/BASE); git cat-file -e $BASE^{commit} 2>/dev/null || stop "base commit $BASE unknown"
git diff --quiet $BASE HEAD -- rebuild/src rebuild/include rebuild/tests rebuild/build_candidates.ps1 rebuild/manifest ghidra_out \
  $(cd rebuild/oracles && ls | grep -vxE 'reloc_bindings.tsv|data_vas.tsv|string_vas.tsv' | sed 's|^|rebuild/oracles/|') || stop "the tree moved since base $BASE under code / catalog / oracles / manifest / labels: regenerate (tools/regen.sh)"
[ "$(sha1sum rebuild/oracles/reloc_bindings.tsv | cut -c1-40)" = "$(cat $NR/TABLE_SHA1_BEFORE)" ] || stop "reloc_bindings.tsv is not the table the kit was measured on (land the kits in README order, or regenerate)"
echo "base $BASE; table sha1 as measured"
# 1. proof
$TG proof $NR $CACHE $M > $L/proof.txt 2>&1; rc=$?; cat $L/proof.txt; [ $rc = 0 ] || stop proof
# 2. baselines
timeout 1800 python3 tools/decomp_pipeline/naming_status.py --out $L/big/trk0 --dump-rec $L/big/base.json >/dev/null 2>&1 || stop baseline
python3 tools/decomp_pipeline/descriptive_check.py > $L/big/desc0.txt 2>&1; tail -1 $L/big/desc0.txt
m0=$(python3 $LC/bindings_multi_check.py rebuild/oracles/reloc_bindings.tsv | head -1)
# 3. witness sample: fresh census lines, pk_all and vtgate2 with the table before
$TG sample $NR $SAMPLE $(cat $NR/VT_ROWS.txt 2>/dev/null) > $L/sample.txt || stop sample
(awk -F'\t' 'NR>1{print $1}' $NR/WITNESS_PROOF.tsv; cat $NR/VT_ROWS.txt 2>/dev/null) | grep . | sort -u > $L/big/witnesses.txt
(cat $L/sample.txt; [ -f $NR/LINKAGE.tsv ] && awk -F'\t' 'NR>1{print $3}' $NR/LINKAGE.tsv) | sort -u > $L/big/keep.txt
CENSUS_OVERRIDE=$R/rebuild/candidates/manual/pending/2026-12-14_full_census/tools/ovr.json FID_KEEP=$L/big/keep.txt FID_DIR=$L/big/fid timeout 9000 python3 $NR/tools/fid.py $L/big/witnesses.txt > $L/big/fid.log 2>&1 || stop "fid.py"
$TG fidcmp $L/big/fid/cache $CACHE $L/big/witnesses.txt > $L/fidelity.txt 2>&1; rc=$?; cat $L/fidelity.txt; [ $rc = 0 ] || stop fidelity
if [ -f $NR/LINKAGE.tsv ]; then $TG linkage $NR $L/big/fid/objects.tsv > $L/linkage.txt 2>&1; rc=$?; cat $L/linkage.txt; [ $rc = 0 ] || stop linkage; fi
awk -F'\t' 'NR==FNR{w[$1]=1; next} ($1 in w)' $L/sample.txt $L/big/fid/objects.tsv > $L/big/sample_objects.tsv
readers() {   # $1 = out dir: pk_all (every sample object) and vtgate2 (objects that define a ??_7)
  mkdir -p $1; while IFS=$'\t' read a leaf o; do
    python3 -I -B $LT/pk_all/pk_all.py $o $a "--leaf=$leaf" --tsv 2>&1 </dev/null | sed "s|^|$a\t|" >> $1/pk.tsv
    if [ "$(llvm-objdump -t $o 2>/dev/null </dev/null | grep -cF '??_7')" -gt 0 ]; then timeout 600 python3 $LC/vtgate2.py $o 2>&1 </dev/null | sed "s|^|$a\t|" >> $1/vt.txt; fi
  done < $L/big/sample_objects.tsv; touch $1/pk.tsv $1/vt.txt; }
readers $L/big/r0
# 4. table
python3 $LT/naming_batch/apply_table.py $NR/TABLE_CHANGES.tsv > $L/apply_table.log 2>&1 || { tail -5 $L/apply_table.log; stop apply_table; }
grep -q "misses 0" $L/apply_table.log || stop "apply_table misses"; cat $L/apply_table.log
# 5. readers after
readers $L/big/r1
echo "sample objects: $(grep -c . $L/big/sample_objects.tsv); pk_all lines $(grep -c . $L/big/r0/pk.tsv); vtgate2 objects $(cut -f1 $L/big/r0/vt.txt | sort -u | grep -c .)"
$TG delta $L/big/r0/pk.tsv $L/big/r1/pk.tsv $N/PK_DELTA.tsv $M || stop "pk_all delta"
$TG delta $L/big/r0/vt.txt $L/big/r1/vt.txt $N/VT_DELTA.tsv $M || stop "vtgate2 delta"
# 6. descriptive_check and multi-target
python3 tools/decomp_pipeline/descriptive_check.py > $L/big/desc1.txt 2>&1; tail -1 $L/big/desc1.txt
$TG delta $L/big/desc0.txt $L/big/desc1.txt $N/DESCRIPTIVE_DELTA.tsv $M || stop "descriptive_check delta"
m1=$(python3 $LC/bindings_multi_check.py rebuild/oracles/reloc_bindings.tsv | head -1); me=$m0; [ -f $NR/MULTI_AFTER ] && me=$(cat $NR/MULTI_AFTER)
[ "$MEASURE" = 1 ] && [ "$m1" != "$m0" ] && { echo $m1 > $N/MULTI_AFTER; me=$m1; }
echo "multi-target $m0 -> $m1 (expected $me; fin.sh then needs MULTI=$m1)"; [ "$m1" = "$me" ] || stop "multi-target count $m1, expected $me"
# 7. tracker
timeout 1800 python3 tools/decomp_pipeline/naming_status.py --out $L/big/trk1 --dump-rec $L/big/after.json >/dev/null 2>&1 || stop "tracker dump"
$TG trk $L/big/base.json $L/big/after.json $N $M > $L/tracker.txt 2>&1; rc=$?; cat $L/tracker.txt; [ $rc = 0 ] || stop tracker
[ "$MEASURE" = 1 ] || rm -rf $L/big
echo "${KIT^^}_GATES_PASS"
