#!/bin/bash
# comp.sh ADDR...: compile ds/src with kt head as base
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/bc; H=$(ls -d $L/v12/kt/head_*); cd $H
python3 $L/t/inclcheck.py bc >&2 || exit 1
for a in "$@"; do fl=$(python3 - $a <<'P'
import re,sys
t=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read().replace('\r',''); i=t.find("Address = '%s'"%sys.argv[1]); b=t[i:t.index('\n    }',i)]; m=re.search(r"CompilerFlags = '([^']*)'",b); print(' '.join(x for x in (m[1] if m else '').split() if x not in('/O2','/Oy','/W3')))
P
); [ -f $D/flags/$a ] && fl=$(cat $D/flags/$a); FABLE_ROOT=$H FABLE_REPO=$H nice -n 19 timeout 170 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $D/src/$a.cpp $D/obj/$a.obj -I$D/inc -I/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/am/inc -I/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/ev/inc -I/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/pk7/inc -I/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/pk4/inc -I/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/pkl3/inc -I/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/pk5/inc -I/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/rv/inc -I/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/pk3/inc -I/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/pkl2/inc -I/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/sm/inc -I/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/pk2/inc -I/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/pkl/inc -I$H/rebuild/include $fl 2>&1 | grep -v "^rc=0" | head -${ERR:-6}; [ -f $D/obj/$a.obj ] && echo "$a ok [$fl]"; done
