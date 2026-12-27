#!/bin/bash
# outtab.sh LST OUTDIR TABLE...: compiles the landed rows of LST from wt_coord (read only) and prints each class table of TABLE... that they write, with slots and verdict (vtgate2.py)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; R=$1; X=$2; shift 2; RE=$(echo "$*" | sed 's/ /\\|/g'); mkdir -p $X; cd $S/wt_coord || exit 1; export W=$S/wt_coord FABLE_ROOT=$S/wt_coord FABLE_REPO=$S/wt_coord
one(){ a=$1; fl=$(python3 - $a <<'P'
import re,sys
t=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read().replace('\r',''); i=t.find("Address = '%s'"%sys.argv[1]); b=t[i:t.index('\n    }',i)]; m=re.search(r"CompilerFlags = '([^']*)'",b); print(' '.join(x for x in (m[1] if m else '').split() if x not in('/O2','/Oy','/W3')))
P
); [ -f $X/$a.obj ] || nice -n 19 timeout 170 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py rebuild/src/compiled/*/*/*_$a.cpp $X/$a.obj -I$W/rebuild/include $fl >/dev/null 2>&1; [ -f $X/$a.obj ] || { echo "$a NOOBJ"; return; }
python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py $X/$a.obj > $X/$a.vt 2>&1; n=$(grep -c "retail \($RE\) " $X/$a.vt); grep "retail \($RE\) " $X/$a.vt | sed "s/^/$a /" | awk '{print $1,$3,$5,$6,$7,$8}'; [ $n = 0 ] && echo "$a NONE"; }
export -f one; export X RE; xargs -P 2 -I{} bash -c 'one {}' < $R; echo OUTTABEND
