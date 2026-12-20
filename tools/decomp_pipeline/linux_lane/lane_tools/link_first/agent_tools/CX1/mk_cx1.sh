#!/bin/bash
# mk_cx1.sh KIT KDIR : hand kit build (mirrors pipeline5 pl_kit.sh). KDIR has KIT.tsv, src/<addr>.cpp (replaces the landed row source), hdr list in HDRS.txt (patch names in $S/p9_cx1/hdr)
export FABLE_PENDING=rebuild/candidates/manual/pending/2026-12-19_cx1
source $S/p9_cx1/env.sh
export FABLE_TOOLS_REPO=$T
source $P/p5env.sh; KIT=$1; K=$(realpath $2); OUT=$FABLE_KITS_OUT/$KIT; export RESERVED_SKIP_KIT=$KIT
git update-index --no-assume-unchanged rebuild/build_candidates.ps1 2>/dev/null; git checkout -q -- rebuild/build_candidates.ps1   # CX1g: undo a CATALOG_EDITS.in pre-apply
p5_reset; git clean -fdq -- rebuild/src rebuild/tests rebuild/include; git ls-files -o --exclude-standard -- "ghidra_out/labels_cx1_*" | xargs -r rm -f; p5_compiler; export C32X_CC_TIMEOUT=${C32X_CC_TIMEOUT:-400}; echo "AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
rm -rf $OUT; mkdir -p "$FABLE_KITS_OUT" "$FABLE_CENSUS_CACHE"
printf 'owner\told\tnew\ttarget\n' > $K/HAND.tsv; [ -s $K/HAND.in ] && cat $K/HAND.in >> $K/HAND.tsv
python3 $RB prep $K/KIT.tsv $OUT --cache "$FABLE_CENSUS_CACHE" 2>&1 | tail -4
[ -s $K/hdr.patch ] && { git apply $K/hdr.patch || { echo "hdr.patch failed"; exit 1; }; echo "hdr.patch applied"; }   # CX1d: header opt-ins recovered from edits.patch (HDRS.txt not handed back)
for h in $(cat $K/HDRS.txt 2>/dev/null); do patch -s -p0 rebuild/include/engine/$h.h < $S/p9_cx1/hdr/$h.patch || { echo "patch $h failed"; exit 1; }; done
for f in $K/src/*.cpp; do [ -e "$f" ] || continue; a=$(basename $f .cpp); [[ $a == *_test ]] && continue; d=$(ls rebuild/src/compiled/*/*/*_$a.cpp 2>/dev/null | head -1); [ -n "$d" ] || { echo "no landed file for $a"; exit 1; }; cp $f $d; done
for f in $K/src/*_test.cpp; do [ -e "$f" ] || continue; a=$(basename $f _test.cpp); d=$(ls rebuild/tests/*/*/*_${a}_test.cpp 2>/dev/null | head -1); [ -n "$d" ] || { echo "no landed test for $a"; exit 1; }; cp $f $d; done
git status --short | wc -l; git diff > $K/edits.patch
# CX1g: CATALOG_EDITS.in (address field old new, header line) pre-applied to the catalog for the build (respell_batch compiles with catalog flags;
# the gate applies the same lines at step 1b); hidden from git status during the build, restored after it.
[ -s $K/CATALOG_EDITS.in ] && { python3 $S/p9_cx1/tools/catedit.py $K/CATALOG_EDITS.in && git update-index --assume-unchanged rebuild/build_candidates.ps1; }
nice -n 5 python3 $RB build $K/KIT.tsv $OUT --hand $K/HAND.tsv --kit-id $KIT --headers --cache "$FABLE_CENSUS_CACHE" 2>&1 | tail -14
echo BUILD_END
git update-index --no-assume-unchanged rebuild/build_candidates.ps1; git checkout -q -- rebuild/build_candidates.ps1
[ -s $K/CATALOG_EDITS.in ] && [ -d $OUT ] && tail -n +2 $K/CATALOG_EDITS.in >> $OUT/CATALOG_EDITS.tsv && echo "catalog edits added: $(($(wc -l < $K/CATALOG_EDITS.in) - 1))"
[ -d $OUT ] || exit 2
mkdir -p $OUT/logs; cp $K/KIT.tsv $OUT/logs/$KIT.tsv; cp $K/HAND.tsv $OUT/logs/; cp $K/edits.patch $OUT/logs/edits.patch; rm -rf $K/_work; mv $OUT/_work $K/_work
mkdir -p $FABLE_P5_WORK/kitwork/$KIT; git rev-parse --short=10 HEAD > $FABLE_P5_WORK/kitwork/$KIT/BASE; echo BASE=$(cat $FABLE_P5_WORK/kitwork/$KIT/BASE) OUT=$OUT
[ -s $K/RELABEL.tsv ] && cat $K/RELABEL.tsv >> $OUT/MANIFEST_RELABEL.tsv && echo "relabel lines: $(wc -l < $K/RELABEL.tsv)"
[ -s $K/LEFT_ADD.tsv ] && cat $K/LEFT_ADD.tsv >> $OUT/LEFT.tsv && echo "left lines added: $(wc -l < $K/LEFT_ADD.tsv)"   # CX1c: ruled binder follow-ups (coordinator 2026-12-19)
[ -s $K/RESIDUAL_OK.add ] && cat $K/RESIDUAL_OK.add >> $OUT/RESIDUAL_OK.tsv && echo "residual_ok lines added: $(wc -l < $K/RESIDUAL_OK.add)"   # CX1f
[ -s $K/LEFT_DROP.in ] && while read -r a rest; do [ -n "$a" ] && sed -i "/^$a\t/d" $OUT/LEFT.tsv && echo "left line dropped: $a"; done < $K/LEFT_DROP.in   # CX1f: owner lines a TABLE_ADD delete resolves (funclet rows)
[ -s $K/MOVES_ADD.tsv ] && cat $K/MOVES_ADD.tsv >> $OUT/EXPECTED_MOVES.tsv && echo "moves added: $(wc -l < $K/MOVES_ADD.tsv)"

# CX1c (PKLIST pilot, 2026-12-19): hand tables + new rows. new/<addr>.cpp + new/<addr>_test.cpp staged at the NEW_ROWS.in paths
# CX1k (ruling "DATA_ADDEND rows in the build step"): HANDOWN.in rows (data spelling + addend change) staged as replace owners with hand
# self / LEAFEQ / RENAME lines (tools/handown.py); DATA_ADDEND.tsv copied to OUT; gate step 7d (leafeq --data-addend) proves them
[ -s $K/HANDOWN.in ] && { python3 $S/p9_cx1/tools/handown.py $K $OUT || exit 4; }
[ -s $K/DATA_ADDEND.tsv ] && cp $K/DATA_ADDEND.tsv $OUT/DATA_ADDEND.tsv
[ -s $K/TABLE_ADD.tsv ] && cat $K/TABLE_ADD.tsv >> $OUT/TABLE_CHANGES.tsv && echo "table adds: $(wc -l < $K/TABLE_ADD.tsv)"
[ -s $K/DESCRIPTIVE_ADD.tsv ] && cat $K/DESCRIPTIVE_ADD.tsv >> $OUT/DESCRIPTIVE.tsv && echo "descriptive adds: $(wc -l < $K/DESCRIPTIVE_ADD.tsv)"
if [ -s $K/NOHOME_BOOK.in ]; then [ -s $OUT/NOHOME_BOOK.tsv ] || printf 'symbol\tshape\tsource\tnote\n' > $OUT/NOHOME_BOOK.tsv; cat $K/NOHOME_BOOK.in >> $OUT/NOHOME_BOOK.tsv; echo "nohome bookings: $(wc -l < $K/NOHOME_BOOK.in)"; fi   # CX1d: no-home copy bookings (land_check 3n)
[ -s $K/OPTION_S.in ] && { [ -s $OUT/OPTION_S.tsv ] || printf 'thin\tparent\n' > $OUT/OPTION_S.tsv; cat $K/OPTION_S.in >> $OUT/OPTION_S.tsv; echo "option_s lines: $(wc -l < $K/OPTION_S.in)"; }   # CX1g
[ -s $K/PLACEHOLDER_OK.tsv ] && cp $K/PLACEHOLDER_OK.tsv $OUT/ && echo "placeholder_ok copied"
[ -s $K/VT_ACCEPT.tsv ] && cp $K/VT_ACCEPT.tsv $OUT/VT_ACCEPT.tsv && echo "vt_accept: $(($(wc -l < $K/VT_ACCEPT.tsv) - 1))"
[ -d $K/logs ] && cp $K/logs/* $OUT/logs/ 2>/dev/null
if [ -s $K/NEW_ROWS.in ]; then
  tail -n +2 $K/NEW_ROWS.in >> $OUT/NEW_ROWS.tsv; cat $K/BOUNDS.in >> $OUT/BOUNDS.tsv; cat $K/LABELS.in >> $OUT/LABELS.tsv; cat $K/SELF_NEW.in >> $OUT/SELF_SYMBOLS.tsv
  tail -n +2 $K/NEW_ROWS.in | while IFS=$'\t' read -r a mod nm len by src tst rest; do
    for pair in "src/compiled/$src:$K/new/$a.cpp:new row source" "tests/$tst:$K/new/${a}_test.cpp:new row test"; do
      sp=rebuild/${pair%%:*}; r=${pair#*:}; from=${r%%:*}; kind=${r#*:}
      mkdir -p $OUT/stage/$(dirname $sp); cp $from $OUT/stage/$sp
      printf '%s\t%s\t%s\t%s\t%s\t\n' $sp $(sha1sum < $from | cut -d' ' -f1) $(wc -l < $from) stage/$sp "$kind" >> $OUT/FILES.tsv
    done; echo $a >> $OUT/ROWS.txt; echo $a >> $OUT/rows.txt; echo "new row $a staged"
  done
fi
# CX1c (DEFDTOR_1 strongdef, 2026-12-19): OWNERS_ADD.in (one address per line) = landed rows whose src/ copy changes only pick-any copies
# (no respell pair, so respell_batch reverts them): staged as `replace` owners, proven by 7d LEAFEQ (own leaf unchanged), LEFT line dropped
if [ -s $K/OWNERS_ADD.in ]; then
  while read -r a rest; do [ -n "$a" ] || continue; sp=$(git ls-files "rebuild/src/compiled/*_$a.cpp" | head -1); from=$K/src/$a.cpp
    [ -n "$sp" ] && [ -f $from ] || { echo "owners_add $a: no landed file or src"; exit 3; }
    hs=$(git show HEAD:$sp | sha1sum | cut -d' ' -f1); leaf=$(awk -F'\t' -v a=$a '$1""==a"" && $2!=""{print $2; exit}' rebuild/oracles/self_symbols.tsv); [ -n "$leaf" ] || leaf=$(grep -m1 '// Leaf:' $from | sed 's/.*Leaf: *//; s/[[:space:]].*//')
    mkdir -p $OUT/stage/$(dirname $sp); cp $from $OUT/stage/$sp
    printf '%s\t%s\t%s\t%s\t%s\t%s\n' $sp $(sha1sum < $from | cut -d' ' -f1) $(wc -l < $from) stage/$sp replace $hs >> $OUT/FILES.tsv
    [ -s $OUT/OWNERS.tsv ] || printf 'address\tleaf\n' > $OUT/OWNERS.tsv; [ -s $OUT/LEAFEQ.tsv ] || printf 'address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n' > $OUT/LEAFEQ.tsv
    printf '%s\t%s\n' $a "$leaf" >> $OUT/OWNERS.tsv; printf '%s\t%s\t%s\n' $a "$leaf" "$leaf" >> $OUT/LEAFEQ.tsv
    sed -i "/^$a\t/d" $OUT/LEFT.tsv; echo "owner $a staged (copy-fix, leaf $leaf)"
  done < $K/OWNERS_ADD.in
fi
true
