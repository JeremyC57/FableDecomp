# trun.sh KIT N : run3.sh with the time of every line in w/T7/runN.time
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; cd $N; t0=$(date +%s); : > w/T7/run$2.time
ED6_JOBS=1 bash $S/keep/ED6/U3/run3.sh $1 2>&1 | while IFS= read -r l; do printf '%s\n' "$l" >> w/T7/run$2.log; echo "$(( $(date +%s)-t0 )) ${l:0:90}" >> w/T7/run$2.time; done
