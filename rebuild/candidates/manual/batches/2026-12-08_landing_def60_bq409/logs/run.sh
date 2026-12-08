# run_template.sh: land_check runner for one agent's respell / port runs (pre, land, tracker post, then pk + witness per run).
# Usage: S=<scratch> L=<landing dir> R="run1 run2" CLAIM=BEH57 TAG=beh57 DATE=2026-12-07 bash run_template.sh 2>&1 | tee $L/run.log
#   L/<run>/ holds each staged run; L/EXPECTED_ALL.tsv the expected tracker moves (columns: address old new run).
#   It stops after land when the lander holds a row (a recheck FAIL: e.g. a new `// Pass:` pattern the
#   catalog lacks), after the hooks have run.
#   The pre step stops the script when any run FAILs or would be held (it greps $L/run.log, so tee into exactly that file).
#   Insert per-landing hooks (t3_restore.py, descriptive_names removes / adds) just before the line that counts EXPECTED_ALL.tsv (wc -l).
source $S/wine/env.sh >/dev/null 2>&1; cd "${W:-$(git rev-parse --show-toplevel)}"
LC=tools/decomp_pipeline/linux_lane/lane_tools/coordinator; AT=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py
: "${L:?}" "${R:?}" "${CLAIM:?}" "${TAG:?}" "${DATE:?}"; R0=${R%% *}
for r in $R; do echo "pre $r"; timeout 3000 python3 $LC/land_check.py pre $L/$r --claim $CLAIM --work $L/lc_$r 2>&1 | grep -E '^(PASS|FAIL)|would be held' | cut -c1-200; done
grep -qE "^FAIL|would be held" $L/run.log && { echo STOP after pre; exit 1; }
python3 tools/decomp_pipeline/naming_status.py --dump-rec $L/base.json 2>&1 | tail -1 | cut -c1-60
for r in $R; do [ -f $L/$r/relabel.tsv ] && { grep -v '^address' $L/$r/relabel.tsv > $L/relabel_$r.tsv; python3 $LC/relabel_tab.py $L/relabel_$r.tsv 2>&1 | tail -1; }; echo "land $r"; timeout 3000 python3 $LC/land_check.py land $L/$r ${DATE}_landing_${TAG}_$r $CLAIM --work $L/lc_$r 2>&1 | tail -2 | head -1 | cut -c1-200; done
grep -v "^action" /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/land/def60b/bq409/HAND_TABLE_CHANGES.tsv > /dev/null && { echo "hand table bq409"; python3 $AT /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/land/def60b/bq409/HAND_TABLE_CHANGES.tsv 2>&1 | tail -2; }
python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/session_kit/t3_restore.py $L
wc -l < $L/EXPECTED_ALL.tsv
grep -qE '"held": [1-9]' $L/run.log && { echo "STOP after land: the lander held rows (see each record's rows_held.txt)"; exit 1; }
python3 $LC/land_check.py post $L/$R0 ${DATE}_landing_${TAG}_$R0 --work $L/lc_t0 --base $L/base.json --expected $L/EXPECTED_ALL.tsv --stages tracker 2>&1 | grep -E '^(OK|FAIL)|^  ' | cut -c1-200
for r in $R; do mkdir -p $L/lc_$r/trk; cp $L/lc_t0/trk/after.json $L/lc_$r/trk/; echo "== $r"; timeout 3000 python3 $LC/land_check.py post $L/$r ${DATE}_landing_${TAG}_$r --work $L/lc_$r --base $L/base.json --expected $L/EXPECTED_ALL.tsv --stages pk,witness 2>&1 | grep -E '^(OK|FAIL|PASS)|derived|^  ' | grep -v 'may land' | cut -c1-230; ls $L/lc_$r/derive 2>/dev/null | tr '\n' ' '; echo; done
echo DONE
