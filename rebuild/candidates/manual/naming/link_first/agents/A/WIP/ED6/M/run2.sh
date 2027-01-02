. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; . $S/keep/ED6/J/env.sh; cd $N; export N W KEEP
while ! grep -q "RUN1 END" w/M/run1.log; do sleep 5; done
nice -n 10 $PY -B w/J/hdcc.py w/M/todo2.rows w/M/new one
nice -n 10 $PY -B w/M/m1.py w/M/full; $PY -B w/M/m2.py w/M/full w/M/rf; $PY -B w/M/m3.py w/M/full3; echo RUN2 END
