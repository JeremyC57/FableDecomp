#!/bin/bash
# var.sh ROW NAME DEFS...: row with extra defines before the first #include -> own function + differing used copies
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; U=$L/v12/u4; cd $W; a=$1; n=$2; shift 2; T=$U/var/$n; mkdir -p $T/obj $T/src
python3 - $U/src/$a.cpp $T/src/$a.cpp "$@" <<'P'
import sys,re
t=open(sys.argv[1],encoding='latin-1').read(); add=''.join('#define '+d+'\n' for d in sys.argv[3:] if not d.startswith(('-','+'))); 
for d in sys.argv[3:]:
    if d.startswith('-'): t=re.sub(r'#define %s\b.*\n'%d[1:],'',t)
i=t.index('#include'); t=t[:i]+add+t[i:]
open(sys.argv[2],'w',encoding='latin-1').write(t)
P
ln -sfn $U/src/compiled $T/src/compiled
nice -n 19 timeout 170 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $T/src/$a.cpp $T/obj/$a.obj -I$U/inc > $T/obj/$a.log 2>&1 || grep -m3 error $T/obj/$a.log
sed "s,v12/u4/',v12/u4/var/$n/'," $U/own.py > $T/own.py; python3 $T/own.py $a | cut -c1-200; PYTHONPATH=$L/t python3 $L/t/usedcopies.py --all $T/obj $a | grep "DIFF\|NONAME" | grep -v unused | cut -f1,2,3,7,8,9| cut -c1-170
