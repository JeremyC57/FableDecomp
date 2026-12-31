#!/bin/bash
# comp.sh ADDR...: compile ds/src with kt head as base
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/one11; H=$(ls -d $L/v12/one11/kt/head_*); cd $H
python3 $L/v12/one11/t/inclcheck.py one11 >&2 || exit 1
for a in "$@"; do fl=$(python3 - $a <<'P'
import re,sys
t=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read().replace('\r',''); i=t.find("Address = '%s'"%sys.argv[1]); b=t[i:t.index('\n    }',i)]; m=re.search(r"CompilerFlags = '([^']*)'",b); print(' '.join(x for x in (m[1] if m else '').split() if x not in('/O2','/Oy','/W3')))
P
); [ -f $D/flags/$a ] && fl=$(cat $D/flags/$a); gcc -E -nostdinc -M -MG -w -x c++ -m32 -D_MSC_VER=1310 -D_M_IX86=600 -D_WIN32 -I$D/inc -I$H/rebuild/include $D/src/$a.cpp 2>&1 >/dev/null | grep -m2 "#error" && { echo "$a #error, not compiled"; continue; }; ts=$(grep -A12 "Address = '$a'" rebuild/build_candidates.ps1 | tr -d '\r' | sed '/^    }/q' | sed -n "s/^ *Compiler = '\([^']*\)'.*/\1/p" | head -1);   # the catalog's Compiler value (31 Dec: 00c138f0 was compiled with the default)
C32X_TOOLSET=$ts FABLE_ROOT=$H FABLE_REPO=$H nice -n 19 timeout 60 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $D/src/$a.cpp $D/obj/$a.obj -I$D/inc -I$H/rebuild/include $fl 2>&1 | grep -v "^rc=0" | head -${ERR:-6}; [ -f $D/obj/$a.obj ] && echo "$a ok [$fl]"; done
