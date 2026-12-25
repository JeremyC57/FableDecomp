S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
for K in C_CAMTAB_1 C_NYMPH_1 C_IPTR_1 C_IPTR_3 C_JACKRUSH_1 C_ACTION_11 C_ACTION_7 C_ACTION_3; do nice -n 12 bash $L/r/vt6.sh $K > /dev/null 2>&1; echo "$K $(awk '{print $2}' $L/r/$K/vt6.txt | sort | uniq -c | tr '\n' ' ')"; grep -v " OK | GATE2 OK\|VT6_DONE" $L/r/$K/vt6.txt | head -12; done; echo VTALL_DONE
