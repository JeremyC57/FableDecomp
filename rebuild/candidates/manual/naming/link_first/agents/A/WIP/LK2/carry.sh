#!/bin/bash
# carry.sh: a probe folder of a newer commit from the last one, see carry.py. Stops at the first step that fails; a second run goes on where it stopped.
#   OLD_LP, OLD_ROOT   the last probe folder and its source tree, only read
#   LP, FABLE_ROOT     the new folder, and a source tree of the new commit:
#       git worktree add --no-checkout --detach $FABLE_ROOT <commit>
#       git -C $FABLE_ROOT sparse-checkout set --no-cone /tools/ /rebuild/ '!/rebuild/tests/' '!/rebuild/candidates/manual/' \
#           /rebuild/candidates/manual/naming/status/ /rebuild/candidates/manual/naming/link_first/ '!/rebuild/candidates/manual/naming/link_first/agents/'
#       git -C $FABLE_ROOT checkout --detach <commit>
#   CENSUS_ROOT, CENSUS_CACHE   a census cache and the tree it belongs to (the coordinator's, or OLD_ROOT with $OLD_LP/cs/census/cache)
#   NW                 workers (2)                 the lane's variables as for build_objs.py
set -e -o pipefail
P=$(cd "$(dirname "$0")" && pwd); NW=${NW:-2}; export PYTHONDONTWRITEBYTECODE=1 LP FABLE_ROOT; unset LINK
C=(--old-lp "$OLD_LP" --old-root "$OLD_ROOT" --root "$FABLE_ROOT" --lp "$LP" --workers "$NW")
step() { echo "== $(date +%T) $*"; }
if [ ! -e "$LP/.planned" ]; then step plan; nice -n 15 python3 "$P/carry.py" plan "${C[@]}"; touch "$LP/.planned"; fi
step build; nice -n 15 python3 "$P/build_objs.py" "$NW" | tail -2
step check; nice -n 15 python3 "$P/carry.py" check "${C[@]}"
if [ ! -e "$LP/.sampled" ]; then step sample; nice -n 15 python3 "$P/carry.py" sample "${C[@]}"; touch "$LP/.sampled"; fi
step census
if [ ! -e "$LP/cs/rows.txt" ]; then nice -n 15 python3 "$P/carry.py" census "${C[@]}" --census-root "$CENSUS_ROOT" --cache "$CENSUS_CACHE"; fi
for w in $(seq 0 $((NW - 1))); do
  (cd "$FABLE_ROOT" && S=$LP/cs CENSUS_OVERRIDE= CENSUS_TAG=carry nice -n 15 python3 "$P/../coordinator/census/drv.py" $w $NW "$LP/cs/rows.txt") & pid[w]=$!
done
for w in "${pid[@]}"; do wait "$w"; done
tail -qn1 "$LP"/cs/census/logs/*.log
step tables
nice -n 15 python3 "$P/coffscan.py" "$LP/obj" "$LP/coff.tsv.new"; rm -f "$LP/coff.tsv"; mv "$LP/coff.tsv.new" "$LP/coff.tsv"
nice -n 15 python3 "$P/mk_coffonly.py"
mkdir -p "$LP/coffanon"; cp --remove-destination "$LP/coffonly/link.log" "$LP/coffanon/link.log"
CENSUS=$LP/cs/census/cache nice -n 15 python3 "$P/analyze.py" coffanon --alias-out "$LP/coffanon/alias.rsp" > "$LP/coffanon/analyze.out"
head -4 "$LP/coffanon/analyze.out"; step done
