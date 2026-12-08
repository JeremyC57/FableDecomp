#!/bin/bash
# lnk.sh <out.txt> <obj>...: VC7.1 link.exe /dll /noentry /force:unresolved over the objects; prints LNK2005 / LNK4006 / LNK1169 lines
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
W=$S/w23/wt_DEF56; out=$1; shift
cd $W && timeout 300 python3 - "$@" > $out 2>&1 <<'PY'
import sys,os,tempfile
sys.path.insert(0,"tools/decomp_pipeline")
import verify_and_land as V
e=V.env(); d=tempfile.mkdtemp(dir="/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentDEF56/x")
r=V.run_tool(V.VC/"bin"/"link.exe",["/nologo","/dll","/noentry","/force:unresolved",f"/out:{d}/t.dll"]+sys.argv[1:],e)
print(r.stdout); print(r.stderr)
PY
grep -E "LNK2005|LNK4006|LNK1169|LNK1[0-9]{3}" $out | grep -v LNK2019 | sed -E 's/^.*(LNK[0-9]+)/\1/' | cut -c1-160 | sort | uniq -c | head
echo "link done: $(grep -c LNK2005 $out) LNK2005"
