# prep.sh KIT OBJDIR : fresh objects, judged again, tests made and sorted, doubles counted; seconds in w/UN/KIT.times
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; . $S/keep/ED6/J/env.sh; cd $N; export N W KEEP; k=$1; : > w/UN/$k.times
T() { n=$1; shift; t0=$(date +%s); "$@"; echo "$n $(( $(date +%s)-t0 ))" >> w/UN/$k.times; }
mkdir -p $2; T compile nice $PY -B w/J/hdcc.py w/UN/$k.rows $2 one; T judge nice $PY -B w/J/unitmake.py $k w/UN/$k.pick.tsv $2; T tests $PY -B w/UN/unitall.py $k $2; $PY -B w/UN/dblk.py w/UN/$k.pick.tsv $2 > w/UN/$k.doubles.txt; head -1 w/UN/$k.doubles.txt; echo "PREP END $k"
