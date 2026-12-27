S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
while pgrep -f "try1.sh C_SUMMONER_1" >/dev/null; do sleep 2; done
bash $L/r/trn19.sh C_SUMMONER_1 h.out 0096fcd0 0096ff10
bash $L/r/vt6.sh C_SUMMONER_1 00970240; bash $L/r/vt6.sh C_KRAKEN_1 00923cd0; echo SK_DONE > $L/r/sk.out
