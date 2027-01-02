# mutall.sh STAGE LISTFILE : changed instructions for every row of the list
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; . $S/keep/ED6/J/env.sh; cd $N; export N W KEEP; t0=$(date +%s)
for a in $(cat $2); do n=$(grep -h -m1 '^// Leaf' $W/rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp | cut -d' ' -f3); python3 -B w/UN/mutempty.py $1 $a 2>/dev/null || T0D=$1/ python3 -B w/V3/mut.py $a "$n" > $1/mut_$a.log 2>&1; done; echo "END $(( $(date +%s)-t0 )) s" > $1/mutall.end
