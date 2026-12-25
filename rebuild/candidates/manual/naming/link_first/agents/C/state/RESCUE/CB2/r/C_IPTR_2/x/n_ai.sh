S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
while pgrep -f ht2.sh >/dev/null; do sleep 15; done
flock $S/lanes/trial.lock bash $L/r/trn19.sh C_IPTR_2 n_ai.out 009352c0 00916910 0094ce60 009857d0 009859a0 00929820 009812c0 00911630 0079fe90 007a0310 007c21a0
echo N_AI_DONE
