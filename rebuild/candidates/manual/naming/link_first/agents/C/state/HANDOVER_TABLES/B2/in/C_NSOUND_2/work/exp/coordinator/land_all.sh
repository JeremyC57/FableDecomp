#!/bin/bash
# land_all.sh (coordinator, 2026-11-30): one stop-on-fail landing of a hand-back's run dirs, the sequence land_check.py checks stage by stage.
#   land_all.sh <L> <CLAIM> <BATCH_PREFIX> <BASE_REC.json> <RUN> [<RUN> ...]
# <L> holds the landing copies <L>/<RUN>/ (from the agent's batches/), the screened hand-back copy <L>/handback/, and optionally
# <L>/relabel.tsv (address, module, name) and <L>/EXPECTED_MOVES.tsv (address, from, to; header optional; `None` = absent from the base).
# Order: pre (every run) -> land (every run) -> HAND_TABLE_CHANGES (apply_table, --dry first) -> relabel -> tracker (once, against BASE_REC)
# -> pk, then witness, per run (the HAND witnesses passed as rewitness extras). Batch dirs are <BATCH_PREFIX>_<run lowercased>.
# Stops at the first failing stage; each stage's log is <L>/<stage>_<RUN>.log. Needs `export S` (env.sh) and the repo as cwd.
set -u
L=$1; CLAIM=$2; BP=$3; BASE=$4; shift 4; RUNS="$@"
D=tools/decomp_pipeline/linux_lane/lane_tools/coordinator; LC=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/land_check.py; AT=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py
stop() { echo "STOPPED: $1"; exit 1; }
# Marker (2026-11-30, NF533 / NF535): agents read the working tree, so a landing in progress (or one not yet committed or reverted) is
# visible to them. The marker says "take no tracker base". The coordinator moves it away after the commit or the revert, not this script.
printf 'landing %s (runs: %s) started %s\n' "$CLAIM" "$RUNS" "$(date -u +%FT%TZ)" > "$S/LANDING_IN_PROGRESS"
ok() { grep -E "^(OK|NOTE|FAIL)" "$1" | cut -c1-240; grep -q "^STOPPED" "$1" && stop "$2 (see $1)"; return 0; }
for r in $RUNS; do timeout 3600 python3 $LC pre $L/$r --claim $CLAIM --work $L/pre_$r --handback $L/handback > $L/pre_$r.log 2>&1; echo "== pre $r"; ok $L/pre_$r.log "pre $r"; done
for r in $RUNS; do lb=$(echo $r | tr A-Z a-z); timeout 7200 python3 $LC land $L/$r ${BP}_$lb ${CLAIM,,}_$lb --work $L/land_$r > $L/land_$r.log 2>&1; echo "== land $r"; ok $L/land_$r.log "land $r"; done
for r in $RUNS; do f=$L/$r/HAND_TABLE_CHANGES.tsv; [ -f $f ] && [ $(tail -n +2 $f | grep -c .) -gt 0 ] || continue
  python3 $AT $f --dry > $L/hand_$r.log 2>&1 || stop "HAND --dry $r (see $L/hand_$r.log)"; python3 $AT $f >> $L/hand_$r.log 2>&1 || stop "HAND $r"; echo "== hand $r: $(head -1 $L/hand_$r.log)"; done
[ -s $L/relabel.tsv ] && { python3 $D/relabel_tab.py $L/relabel.tsv || stop relabel; echo "== relabel $(wc -l < $L/relabel.tsv)"; }
first=${RUNS%% *}; lb=$(echo $first | tr A-Z a-z)
timeout 2400 python3 $LC post $L/$first ${BP}_$lb --work $L/post_trk --base $BASE --expected $L/EXPECTED_MOVES.tsv --stages tracker > $L/post_trk.log 2>&1; echo "== tracker"; ok $L/post_trk.log tracker
for r in $RUNS; do lb=$(echo $r | tr A-Z a-z); mkdir -p $L/post_$r/trk; ln -sfn $L/post_trk/trk/after.json $L/post_$r/trk/after.json
  ex=$(awk -F'\t' 'NR>1 && $4!=""{print $4}' $L/$r/HAND_TABLE_CHANGES.tsv 2>/dev/null | sed 's/.*-> *//' | tr A-Z a-z | sed 's/^0x//' | sort -u | paste -sd,)
  for st in pk witness; do timeout 10800 python3 $LC post $L/$r ${BP}_$lb --work $L/post_$r --base $BASE --expected $L/EXPECTED_MOVES.tsv --head-work $L/pre_$r --stages $st ${ex:+--rewitness-extra $ex} > $L/post_${r}_$st.log 2>&1
    echo "== $st $r"; ok $L/post_${r}_$st.log "$st $r"; [ -f $L/post_$r/UNEXPECTED.txt ] && mv $L/post_$r/UNEXPECTED.txt $L/post_$r/UNEXPECTED_$st.txt; done; done
echo LAND_ALL_OK
