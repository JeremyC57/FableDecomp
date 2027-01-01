S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; L=$S/lanes/ED2
bash $S/keep/ED6/L2/buildonly.sh > $L/build_C_ONE_LEFT2.log 2>&1
grep -q "^build: 43 rows proven.* 0 lines left" $L/build_C_ONE_LEFT2.log || { grep "^build:" $L/build_C_ONE_LEFT2.log; echo "BUILD NOT CLEAN"; exit 1; }
bash $S/keep/ED6/L2/runafter.sh; tail -4 $L/after_LEFT2.log | cut -c1-200
