# od2.sh ROW N : compiles e/ROW.cpp as it is (no switch changed) and compares with Fable.exe
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e.sh; cd $S/wt_cb2_h; sed "s/^i=re.search.*/pass/; s/; t=re.sub(r'(?m)^#define FABLE_RETAIL_CINTELLIGENTPOINTER_.*$//" $L/r/C_IPTR/od.py > $L/r/C_IPTR/od2.py; python3 $L/r/C_IPTR/od2.py $1 "" - ${2:-400} | cut -c1-220
