export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
cd $S/w22/agentNF525
bash tools/runpair510.sh F1 > work/runpair_F1.out 2>&1
bash tools/strictpair485.sh F1 > work/strict_F1.out 2>&1
echo done > work/job_F1r.done
