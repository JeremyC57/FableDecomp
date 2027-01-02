# mutrun.sh STAGE OWNLIST LOG
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; . $S/keep/ED6/J/env.sh; cd $N; export N W KEEP
while read a s; do echo "== $a"; T0D=$1/ nice -n 10 $PY -B w/V3/mut.py $a "$s" </dev/null 2>&1 | grep -v "TEST OUTPUT"; done < $2 > $3; echo DONE >> $3
