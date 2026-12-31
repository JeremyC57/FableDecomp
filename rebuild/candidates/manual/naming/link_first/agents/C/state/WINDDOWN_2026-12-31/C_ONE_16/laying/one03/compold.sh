#!/bin/bash
# comp.sh ADDR...: compile ds/src with kt head as base
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/one03; H=$(ls -d $L/v12/one03/kt/head_*); cd $H
for a in "$@"; do [ -f $D/obj_old/$a.obj ] && continue; fl=$(python3 - $a <<'P'
import re,sys
t=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read().replace('\r',''); i=t.find("Address = '%s'"%sys.argv[1]); b=t[i:t.index('\n    }',i)]; m=re.search(r"CompilerFlags = '([^']*)'",b); print(' '.join(x for x in (m[1] if m else '').split() if x not in('/O2','/Oy','/W3')))
P
); FABLE_ROOT=$H FABLE_REPO=$H nice -n 19 timeout 170 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $(ls rebuild/src/compiled/*/*/*_$a.cpp) $D/obj_old/$a.obj -I$H/rebuild/include $fl 2>&1 | grep -v "^rc=0" | head -${ERR:-6}; [ -f $D/obj/$a.obj ] && echo "$a ok [$fl]"; done
