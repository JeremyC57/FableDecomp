#!/bin/bash
# mk_lf1.sh KIT KDIR : hand kit build (mirrors pipeline5 pl_kit.sh). KDIR has KIT.tsv, src/<addr>.cpp (replaces the landed row source), hdr list in HDRS.txt (patch names in $S/p9_b1c/hdr)
source /tmp/claude-0/s/990992108023/scratchpad/p9_b1c.env
export FABLE_TOOLS_REPO=$T
source $P/p5env.sh; KIT=$1; K=$(realpath $2); OUT=$FABLE_KITS_OUT/$KIT; export RESERVED_SKIP_KIT=$KIT
p5_reset; p5_compiler; export C32X_CC_TIMEOUT=${C32X_CC_TIMEOUT:-400}; echo "AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
rm -rf $OUT; mkdir -p "$FABLE_KITS_OUT" "$FABLE_CENSUS_CACHE"
printf 'owner\told\tnew\ttarget\n' > $K/HAND.tsv
# hand map lines (e.g. identity lines that make a caller-retype owner part of the kit): kits/<KIT>/HAND_ADD.tsv (owner old new target)
[ -s $K/HAND_ADD.tsv ] && cat $K/HAND_ADD.tsv >> $K/HAND.tsv
python3 $RB prep $K/KIT.tsv $OUT --cache "$FABLE_CENSUS_CACHE" 2>&1 | tail -4
for h in $(cat $K/HDRS.txt 2>/dev/null); do case $h in */*) hp=rebuild/include/$h.h;; *) hp=rebuild/include/engine/$h.h;; esac; patch -s -p0 $hp < $S/p9_b1c/hdr/$(echo $h | tr / _).patch || { echo "patch $h failed"; exit 1; }; done
for f in $K/src/*.cpp; do a=$(basename $f .cpp); d=$(ls rebuild/src/compiled/*/*/*_$a.cpp 2>/dev/null | head -1); [ -n "$d" ] || { echo "no landed file for $a"; exit 1; }; cp $f $d; done
git status --short | wc -l; git diff > $K/edits.patch
nice -n 5 python3 $RB build $K/KIT.tsv $OUT --hand $K/HAND.tsv --kit-id $KIT --headers --cache "$FABLE_CENSUS_CACHE" 2>&1 | tail -14
echo BUILD_END
[ -d $OUT ] || exit 2
mkdir -p $OUT/logs; cp $K/KIT.tsv $OUT/logs/$KIT.tsv; cp $K/HAND.tsv $OUT/logs/; cp $K/edits.patch $OUT/logs/edits.patch; rm -rf $K/_work; mv $OUT/_work $K/_work
mkdir -p $FABLE_P5_WORK/kitwork/$KIT; git rev-parse --short=10 HEAD > $FABLE_P5_WORK/kitwork/$KIT/BASE; echo BASE=$(cat $FABLE_P5_WORK/kitwork/$KIT/BASE) OUT=$OUT
# hand manifest relabels (catalog stand-ins): kits/<KIT>/RELABEL.tsv lines (address module name manifest_name_now manifest_module_now) appended
[ -s $K/RELABEL.tsv ] && cat $K/RELABEL.tsv >> $OUT/MANIFEST_RELABEL.tsv && echo "relabel lines: $(wc -l < $K/RELABEL.tsv)"
# hand expected tracker moves: kits/<KIT>/MOVES_ADD.tsv lines (address from to) appended
[ -s $K/MOVES_ADD.tsv ] && cat $K/MOVES_ADD.tsv >> $OUT/EXPECTED_MOVES.tsv && echo "moves added: $(wc -l < $K/MOVES_ADD.tsv)"
true
# B1: kit-level extra files copied into OUT (NOHOME_BOOK.tsv, VT_ACCEPT.tsv extras, PK_DEBT.tsv, NAME_FIXES.tsv, DESCRIPTIVE.tsv)
for x in NOHOME_BOOK.tsv PK_DEBT.tsv NAME_FIXES.tsv DESCRIPTIVE.tsv; do [ -s $K/$x ] && cp $K/$x $OUT/$x && echo "copied $x"; done
[ -s $K/RESIDUAL_OK_ADD.tsv ] && cat $K/RESIDUAL_OK_ADD.tsv >> $OUT/RESIDUAL_OK.tsv && echo "residual_ok lines: $(wc -l < $K/RESIDUAL_OK_ADD.tsv)"
[ -x $K/POST_BUILD.sh ] && bash $K/POST_BUILD.sh $OUT
true
