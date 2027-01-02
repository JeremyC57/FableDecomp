# g4.sh ROW.. : writes the object tests of the rows and runs them with the objects of w/SL1/s4/on
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; . $S/keep/ED6/J/env.sh; cd $N; export N W KEEP
$PY -B w/SL1/gen4.py "$@" </dev/null && bash w/T14/t.sh w/SL1/s4 "$@"; tail -1 w/T7/run60.time
