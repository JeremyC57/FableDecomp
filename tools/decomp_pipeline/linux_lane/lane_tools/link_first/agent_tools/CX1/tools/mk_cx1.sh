#!/bin/bash
# mk_cx1.sh KIT KDIR : hand kit build (mirrors pipeline5 pl_kit.sh). KDIR has KIT.tsv, src/<addr>.cpp (replaces the landed row source), hdr list in HDRS.txt (patch names in $S/p9_cx1/hdr)
export FABLE_PENDING=rebuild/candidates/manual/pending/2026-12-19_cx1
source /tmp/claude-0/s/998039617953/scratchpad/p9_cx1/env.sh
export FABLE_TOOLS_REPO=$T
source $P/p5env.sh; KIT=$1; K=$(realpath $2); OUT=$FABLE_KITS_OUT/$KIT; export RESERVED_SKIP_KIT=$KIT
p5_reset; p5_compiler; export C32X_CC_TIMEOUT=${C32X_CC_TIMEOUT:-400}; echo "AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
rm -rf $OUT; mkdir -p "$FABLE_KITS_OUT" "$FABLE_CENSUS_CACHE"
printf 'owner\told\tnew\ttarget\n' > $K/HAND.tsv; [ -s $K/HAND.in ] && cat $K/HAND.in >> $K/HAND.tsv
python3 $RB prep $K/KIT.tsv $OUT --cache "$FABLE_CENSUS_CACHE" 2>&1 | tail -4
for h in $(cat $K/HDRS.txt 2>/dev/null); do patch -s -p0 rebuild/include/engine/$h.h < $S/p9_cx1/hdr/$h.patch || { echo "patch $h failed"; exit 1; }; done
for f in $K/src/*.cpp; do a=$(basename $f .cpp); [[ $a == *_test ]] && continue; d=$(ls rebuild/src/compiled/*/*/*_$a.cpp 2>/dev/null | head -1); [ -n "$d" ] || { echo "no landed file for $a"; exit 1; }; cp $f $d; done
for f in $K/src/*_test.cpp; do [ -e "$f" ] || continue; a=$(basename $f _test.cpp); d=$(ls rebuild/tests/*/*/*_${a}_test.cpp 2>/dev/null | head -1); [ -n "$d" ] || { echo "no landed test for $a"; exit 1; }; cp $f $d; done
git status --short | wc -l; git diff > $K/edits.patch
nice -n 5 python3 $RB build $K/KIT.tsv $OUT --hand $K/HAND.tsv --kit-id $KIT --headers --cache "$FABLE_CENSUS_CACHE" 2>&1 | tail -14
echo BUILD_END
[ -d $OUT ] || exit 2
mkdir -p $OUT/logs; cp $K/KIT.tsv $OUT/logs/$KIT.tsv; cp $K/HAND.tsv $OUT/logs/; cp $K/edits.patch $OUT/logs/edits.patch; rm -rf $K/_work; mv $OUT/_work $K/_work
mkdir -p $FABLE_P5_WORK/kitwork/$KIT; git rev-parse --short=10 HEAD > $FABLE_P5_WORK/kitwork/$KIT/BASE; echo BASE=$(cat $FABLE_P5_WORK/kitwork/$KIT/BASE) OUT=$OUT
[ -s $K/RELABEL.tsv ] && cat $K/RELABEL.tsv >> $OUT/MANIFEST_RELABEL.tsv && echo "relabel lines: $(wc -l < $K/RELABEL.tsv)"
[ -s $K/MOVES_ADD.tsv ] && cat $K/MOVES_ADD.tsv >> $OUT/EXPECTED_MOVES.tsv && echo "moves added: $(wc -l < $K/MOVES_ADD.tsv)"
true
