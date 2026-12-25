# v.sh ROW:VARIANT:REGEX .. 
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e_g.sh; export L FABLE_EXE; X=$L/r/C_IPTR_2/x
for q in "$@"; do IFS=: read a v r <<<"$q"; for w in ${v//,/ }; do TO=60 nice -n 19 python3 $L/tools/veq.py C_IPTR_2 $a "$r" -d $X/$a.$w.cpp 2>&1 | cut -c1-150 | grep "^  *[-+] \|EQUAL\|DIFF\|error" | head -${N:-24}; done; done
