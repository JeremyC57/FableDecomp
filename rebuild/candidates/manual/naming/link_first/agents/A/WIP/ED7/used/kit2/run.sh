# run.sh ROW.. : make the tests, run them with the new objects, then with today's objects (must fail)
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; K=$L/kit_C_USED_2
python3 $K/mktests.py "$@" | cut -c1-130; python3 $KEEP/tt7.py $K/st "$@" 2>&1 | cut -c1-700; echo "--- today's objects"; bash $K/headrun.sh "$@" >/dev/null; grep -v "open names" $K/hd/log | cut -c1-230
