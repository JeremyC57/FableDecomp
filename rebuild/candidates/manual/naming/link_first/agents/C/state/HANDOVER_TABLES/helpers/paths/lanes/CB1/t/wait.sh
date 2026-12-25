# wait.sh MIN: until the headtree build or the W gate says something new
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; B=${2:-C_SORTFAM_1}; G=${3:-C_ENGNAMES_1}
g0=$(cat $L/$G.land_check.log 2>/dev/null | wc -l)
for i in $(seq 1 $(( ${1:-9} * 2 ))); do sleep 30; grep -q "build exit\|Error\|Traceback" $L/b_$B.log && break; grep -q "STOP\|GATES_PASS" $L/$G.land_check.log 2>/dev/null && break; done
tail -2 $L/b_$B.log | cut -c1-300; echo "-- gate"; tail -2 $L/$G.land_check.log | cut -c1-250; date -u +%T
