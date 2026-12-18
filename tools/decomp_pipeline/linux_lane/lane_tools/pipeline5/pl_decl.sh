#!/bin/bash
# pl_decl.sh KIT DECL.tsv [HAND.patch|-] [GTHIN.tsv] : build one declaration-edit kit (owner 2026-12-18, EXTRA_RULES "strong local copies"
# rules 1 and 4; coordinator ruling 2026-12-18 on the ??_G rows). DECL.tsv columns copy, symbol, home [, basis, home_not_self] (a header-only
# DECL.tsv is allowed with GTHIN.tsv); GTHIN.tsv columns grow, home. Both are validated first (decl_check.py validate: field counts, empty
# fields, addresses, no scratch path). FABLE_DECL_PICKANY=1 turns on rule 4 (a pick-any copy against a strong home) in pl_decledit.py and
# respell_batch. FABLE_ROOT is reset to the fetched tip; HAND.patch (optional hand edits, e.g. a macro use replaced for one class) is applied;
# pl_decledit.py edits each copy row; pl_gthin.py makes each ??_G row an Option S thin row of its home; respell_batch build --decl [--gthin]
# proves each row (naming_batch/decl_check.py); then gate step 4 (pl_regrade.py: behaviour tests, strict headers) runs on the proven rows.
# A row failing step 4 leaves DECL.tsv / GTHIN.tsv (by column name) and the kit is built again (at most 2 times); a pl_regrade error that is
# not a row's (recheck failure, vland timeout) retries without dropping rows. No rename and no tracker move. Output: $FABLE_KITS_OUT/KIT;
# BASE in $FABLE_P5_WORK/kitwork/KIT (gate with autoport/gd_gate.sh KIT; its log is $FABLE_P5_WORK/gate/KIT.log: copy it to the kit as
# logs/gate_KIT.log before a README names it).
set -euo pipefail
KIT=${1:-}; DIN=${2:-}; HAND=${3:-}; GIN=${4:-}
[ "$HAND" = "-" ] && HAND=
[[ "$KIT" =~ ^[A-Za-z0-9][A-Za-z0-9_]{2,60}$ ]] || { echo "pl_decl.sh: bad KIT name '$KIT'"; exit 2; }
[ -s "$DIN" ] || { echo "pl_decl.sh: DECL.tsv '$DIN' missing or empty"; exit 2; }
DIN=$(realpath -e -- "$DIN")                                   # p5_reset cds to FABLE_ROOT: every input path absolute first
[ -z "$HAND" ] || { [ -s "$HAND" ] || { echo "pl_decl.sh: HAND.patch '$HAND' missing or empty"; exit 2; }; HAND=$(realpath -e -- "$HAND"); }
[ -z "$GIN" ] || { [ -s "$GIN" ] || { echo "pl_decl.sh: GTHIN.tsv '$GIN' missing or empty"; exit 2; }; GIN=$(realpath -e -- "$GIN"); }
source "$(dirname "$0")/p5env.sh"
[ -n "${FABLE_KITS_OUT:-}" ] && [ -n "${FABLE_P5_WORK:-}" ] || { echo "pl_decl.sh: FABLE_KITS_OUT / FABLE_P5_WORK unset"; exit 2; }
NB="$P5DIR/../naming_batch"; RB="$NB/respell_batch.py"   # the tools copies beside this script (they may be newer than FABLE_ROOT's)
python3 "$NB/decl_check.py" validate "$DIN" "$GIN"
if [ -z "$GIN" ] && [ "$(tail -n +2 "$DIN" | grep -c .)" = 0 ]; then echo "pl_decl.sh: DECL.tsv has no line and no GTHIN.tsv"; exit 2; fi
PK=(); [ "${FABLE_DECL_PICKANY:-0}" = 1 ] && PK=(--pickany)
OUT="$FABLE_KITS_OUT/$KIT"; K="$FABLE_P5_WORK/decl/$KIT"
mkdir -p "${FABLE_CENSUS_CACHE:?FABLE_CENSUS_CACHE unset}"
rm -rf -- "$K"; mkdir -p "$K" "$FABLE_KITS_OUT"; cp "$DIN" "$K/DECL.tsv"; cp "$DIN" "$K/DECL_planned.tsv"
GA=(); if [ -n "$GIN" ]; then cp "$GIN" "$K/GTHIN.tsv"; cp "$GIN" "$K/GTHIN_planned.tsv"; GA=(--gthin "$K/GTHIN.tsv"); fi
for try in 1 2 3; do
  p5_reset; p5_compiler; export C32X_CC_TIMEOUT=${C32X_CC_TIMEOUT:-400}; echo "AT=$(git rev-parse --short=10 HEAD) try $try"
  rm -rf -- "$OUT"
  printf 'address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n' > "$K/KIT.tsv"
  python3 "$RB" prep "$K/KIT.tsv" "$OUT" --cache "$FABLE_CENSUS_CACHE" 2>&1 | tail -1
  [ -n "$HAND" ] && git apply "$HAND"
  python3 "$P5DIR/pl_decledit.py" "$K/DECL.tsv" "${PK[@]}" | tail -3
  [ -n "$GIN" ] && python3 "$P5DIR/pl_gthin.py" "$K/GTHIN.tsv" | tail -3
  nice -n 5 python3 "$RB" build "$K/KIT.tsv" "$OUT" --decl "$K/DECL.tsv" "${GA[@]}" "${PK[@]}" --kit-id "$KIT" --cache "$FABLE_CENSUS_CACHE" 2>&1 | tail -4
  [ -d "$OUT" ] || { echo "pl_decl.sh: no kit written"; exit 3; }
  git diff -- rebuild > "$K/edits.patch"   # after build: respell_batch reverted the rows that did not prove, so only staged rows remain
  rows=$(tail -n +2 "$OUT/OWNERS.tsv" | cut -f1 | tr '\n' ' ')
  [ -n "${rows// }" ] || { echo "pl_decl.sh: no row proved"; exit 4; }
  rg=$(python3 "$P5DIR/pl_regrade.py" "$K/rg" $rows | grep '^{' | tail -1 || true)
  err=$(printf '%s' "$rg" | python3 -c 'import sys,json; d=json.loads(sys.stdin.read() or "{}"); print(d.get("err", "") if d else "no pl_regrade result")')
  bad=$(printf '%s' "$rg" | python3 -c 'import sys,json; d=json.loads(sys.stdin.read() or "{}"); print(" ".join(sorted(d.get("bad", {}))))')
  echo "regrade: err [${err:0:120}] bad [$bad]"
  if [ -n "$err" ]; then   # not a row's failure: build again with the same lines
    [ "$try" = 3 ] && { echo "pl_decl.sh: gate step 4 errored 3 times: ${err:0:200}"; exit 5; }
    continue
  fi
  [ -z "$bad" ] && break
  [ "$try" = 3 ] && { echo "pl_decl.sh: rows still fail gate step 4 after 2 rebuilds: $bad"; exit 5; }
  printf '%s' "$rg" | python3 -c 'import sys,json; [print(a+"\t"+r) for a,r in json.loads(sys.stdin.read())["bad"].items()]' >> "$K/regrade_dropped.tsv"
  python3 "$NB/decl_check.py" drop "$K/DECL.tsv" copy $bad
  [ -z "$GIN" ] || python3 "$NB/decl_check.py" drop "$K/GTHIN.tsv" grow,home $bad
done
echo BUILD_END
mkdir -p "$OUT/logs"; cp "$K/DECL_planned.tsv" "$OUT/logs/DECL_planned.tsv"; cp "$K/edits.patch" "$OUT/logs/edits.patch"
[ -z "$GIN" ] || cp "$K/GTHIN_planned.tsv" "$OUT/logs/GTHIN_planned.tsv"
[ -f "$K/regrade_dropped.tsv" ] && cp "$K/regrade_dropped.tsv" "$OUT/logs/" || true
mkdir -p "$OUT/logs/checks"
for f in "$OUT"/_work/obj/lnk_*/link.log; do [ -f "$f" ] && cp "$f" "$OUT/logs/checks/$(basename "$(dirname "$f")").log"; done
cp "$OUT"/_work/obj/comdat_*.txt "$OUT/logs/checks/" 2>/dev/null || true
mkdir -p "$FABLE_P5_WORK/kitwork/$KIT"; git rev-parse --short=10 HEAD > "$FABLE_P5_WORK/kitwork/$KIT/BASE"
rm -rf -- "$OUT/_work"   # respell_batch scratch (tracker records, objects): about 140 MB
