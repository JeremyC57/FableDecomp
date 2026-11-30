export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF520
bash tracker/trackdry512.sh H1 /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF520/work/ovl_H1 > work/trackdry_H1.out 2>&1
bash tracker/trackdry512.sh I1 /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF520/work/ovl_I1 > work/trackdry_I1.out 2>&1
bash tracker/trackdry512.sh ALL /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF520/work/ovl_ALL > work/trackdry_ALL.out 2>&1
echo done > work/job_trk.done
