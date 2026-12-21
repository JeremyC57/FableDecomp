#!/bin/bash
# mk_auto1.sh (AUTO1 copy of p9_lf10/tools/mk_lf10.sh, pilot.env: wt_gen4, kits to $S/auto1/kits) KIT KDIR : hand kit build (mirrors pipeline5 pl_kit.sh). KDIR has KIT.tsv, src/<addr>.cpp (replaces the landed row source), hdr list in HDRS.txt (patch names in $S/p9_lf3/hdr)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/pilot.env
export FABLE_TOOLS_REPO=$T
source $P/p5env.sh; KIT=$1; K=$(realpath $2); OUT=$FABLE_KITS_OUT/$KIT; export RESERVED_SKIP_KIT=$KIT
p5_reset; p5_compiler; export C32X_CC_TIMEOUT=${C32X_CC_TIMEOUT:-400}; echo "AT=$(git rev-parse --short=10 HEAD)"
RB=${RB_OVERRIDE:-tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py}
rm -rf $OUT; mkdir -p "$FABLE_KITS_OUT" "$FABLE_CENSUS_CACHE"
printf 'owner\told\tnew\ttarget\n' > $K/HAND.tsv
# hand map lines (e.g. identity lines that make a caller-retype owner part of the kit): kits/<KIT>/HAND_ADD.tsv (owner old new target)
[ -s $K/HAND_ADD.tsv ] && cat $K/HAND_ADD.tsv >> $K/HAND.tsv
python3 $RB prep $K/KIT.tsv $OUT --cache "$FABLE_CENSUS_CACHE" 2>&1 | tail -4
for h in $(cat $K/HDRS.txt 2>/dev/null); do pn=${h##*=}; h=${h%%=*}; case $h in */*) hf=rebuild/include/$h.h;; *) hf=rebuild/include/engine/$h.h;; esac; patch -s --no-backup-if-mismatch -p0 $hf < $S/p9_lf3/hdr/$(basename $pn).patch || { echo "patch $h ($pn) failed"; exit 1; }; done
for f in $K/src/*.cpp; do a=$(basename $f .cpp); [[ $a == *_test ]] && continue; d=$(ls rebuild/src/compiled/*/*/*_$a.cpp 2>/dev/null | head -1); [ -n "$d" ] || { echo "no landed file for $a"; exit 1; }; cp $f $d; done
for f in $K/src/*_test.cpp; do [ -e "$f" ] || continue; a=$(basename $f _test.cpp); d=$(ls rebuild/tests/*/*/*_${a}_test.cpp 2>/dev/null | head -1); [ -n "$d" ] || { echo "no landed test for $a"; exit 1; }; cp $f $d; done
git status --short | wc -l; git diff > $K/edits.patch
R4BARG=""; [ -s $K/R4B.tsv ] && R4BARG="--r4b $K/R4B.tsv"
nice -n 5 python3 $RB build $K/KIT.tsv $OUT --hand $K/HAND.tsv --kit-id $KIT --headers $R4BARG --cache "$FABLE_CENSUS_CACHE" 2>&1 | tail -14
echo BUILD_END
[ -d $OUT ] || exit 2
mkdir -p $OUT/logs; cp $K/KIT.tsv $OUT/logs/$KIT.tsv; cp $K/HAND.tsv $OUT/logs/; cp $K/edits.patch $OUT/logs/edits.patch; rm -rf $K/_work; mv $OUT/_work $K/_work
mkdir -p $FABLE_P5_WORK/kitwork/$KIT; git rev-parse --short=10 HEAD > $FABLE_P5_WORK/kitwork/$KIT/BASE; echo BASE=$(cat $FABLE_P5_WORK/kitwork/$KIT/BASE) OUT=$OUT
# hand manifest relabels (catalog stand-ins): kits/<KIT>/RELABEL.tsv lines (address module name manifest_name_now manifest_module_now) appended
[ -s $K/RELABEL.tsv ] && cat $K/RELABEL.tsv >> $OUT/MANIFEST_RELABEL.tsv && echo "relabel lines: $(wc -l < $K/RELABEL.tsv)"
# hand expected tracker moves: kits/<KIT>/MOVES_ADD.tsv lines (address from to) appended
[ -s $K/MOVES_ADD.tsv ] && cat $K/MOVES_ADD.tsv >> $OUT/EXPECTED_MOVES.tsv && echo "moves added: $(wc -l < $K/MOVES_ADD.tsv)"
true
