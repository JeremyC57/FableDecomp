#!/bin/bash
# hthin_a1.sh KIT : AUTO1 run 2 pilot build of a THIN-HOME kit (the stock pl_decl.sh hthin steps: prep, pl_hthin.py, respell_batch build
# --hthin; header-only DECL.tsv) in the TH1 lane tree wt_mc1, keeping _work for POST_BUILD2 (expected moves from the build's own tracker runs).
# Kit input $S/th1/kits_in/KIT: HTHIN.tsv (home parent copy symbol edit new_leaf; edit none: the binder's copy is already pick-any),
# DESCRIPTIVE.add, POST_BUILD.sh, optional HAND.tsv. Output $S/auto1/kits/KIT (never codex_review/kits). Nothing is shipped.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/th1/env.sh
export FABLE_TOOLS_REPO=$T
[ -n "$TH1_OUT" ] && export FABLE_KITS_OUT=$TH1_OUT
source $P/p5env.sh; KIT=$1; K=${TH1_KI:-$S/th1/kits_in}/$KIT; OUT=$FABLE_KITS_OUT/$KIT; export RESERVED_SKIP_KIT=$KIT
NB="$P5DIR/../naming_batch"; RB="${TH1_RB:-$NB/respell_batch.py}"; echo "RB=$RB"
python3 "$NB/decl_check.py" validate_hthin "$K/HTHIN.tsv" "$K/DECL.tsv" "" || exit 2
p5_reset; p5_compiler; export C32X_CC_TIMEOUT=${C32X_CC_TIMEOUT:-400}; echo "AT=$(git rev-parse --short=10 HEAD)"
rm -rf -- "$OUT"; mkdir -p "$FABLE_KITS_OUT" "$FABLE_CENSUS_CACHE"
printf 'address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n' > "$K/KIT.tsv"
python3 "$RB" prep "$K/KIT.tsv" "$OUT" --cache "$FABLE_CENSUS_CACHE" 2>&1 | tail -1
python3 "$P5DIR/pl_hthin.py" "$K/HTHIN.tsv" | tail -40
HA=(); [ -s "$K/HAND.tsv" ] && HA=(--hand "$K/HAND.tsv")
nice -n 10 timeout 5400 python3 "$RB" build "$K/KIT.tsv" "$OUT" --decl "$K/DECL.tsv" --hthin "$K/HTHIN.tsv" "${HA[@]}" --kit-id "$KIT" --cache "$FABLE_CENSUS_CACHE" 2>&1 | tail -8
echo BUILD_END
[ -d "$OUT" ] || { echo "BUILD_FAILED no kit written"; exit 3; }
git diff -- rebuild > "$K/edits.patch"
mkdir -p "$OUT/logs"; cp "$K/HTHIN.tsv" "$OUT/logs/HTHIN_planned.tsv"; cp "$K/edits.patch" "$OUT/logs/edits.patch"
rm -rf "$K/_work"; mv "$OUT/_work" "$K/_work"
mkdir -p "$FABLE_P5_WORK/kitwork/$KIT"; git rev-parse --short=10 HEAD > "$FABLE_P5_WORK/kitwork/$KIT/BASE"; echo "BASE=$(cat $FABLE_P5_WORK/kitwork/$KIT/BASE) OUT=$OUT"
[ -x "$K/POST_BUILD.sh" ] && "$K/POST_BUILD.sh" "$OUT"
(cd "$FABLE_ROOT" && python3 "$P/autoport/reserved.py" --kit "$OUT" 2>&1 | tail -1)
[ -f "$OUT/LEFT.tsv" ] && echo "LEFT lines: $(tail -n +2 "$OUT/LEFT.tsv" | wc -l)"
git -C "$FABLE_ROOT" checkout -q -- . ; git -C "$FABLE_ROOT" status --porcelain | head -3
echo "HTHIN_BUILD_DONE rows=$(grep -c . "$OUT/SELF_SYMBOLS.tsv" 2>/dev/null) $(date -u +%T)"
