# cenfull.sh TREE : CB1's t/censusfull.py on TREE's HEAD: exit 1 when a row's present text has no entry in census/cache (main, 2026-12-27)
# main, 2026-12-30: a gap right after a landing is filled by landed.sh. Rows without an entry are looked at again every 20 s, 15 min at most; then it stops as before. A row without a source, or an unreadable tree, is no gap and does not wait.
S=/tmp/claude-0/s/912842151751/scratchpad; M=${CENFULL_LIST:-$S/lanes/CB2/tmp/censusmiss.$$.txt}; e=$(( $(date +%s) + ${CENFULL_WAIT:-900} )); n=0
while :; do
  o=$(L=$S/lanes/CB1 W=$1 CENSUS_CACHE=${CENSUS_CACHE_T:-$S/census/cache} PYTHONDONTWRITEBYTECODE=1 python3 $S/lanes/CB1/t/censusfull.py $M); rc=$?
  [ $rc = 1 ] && [ -s $M ] && [ $(date +%s) -lt $e ] || break
  [ $n = 0 ] && echo "$o" && echo "CENFULL waits for the refill ($(date +%T))"; n=1; sleep ${CENFULL_STEP:-20}
done
echo "$o"; [ $n = 0 ] || echo "CENFULL waited until $(date +%T), rc $rc"; [ -n "$CENFULL_LIST" ] || rm -f $S/lanes/CB2/tmp/censusmiss.$$.txt; exit $rc
