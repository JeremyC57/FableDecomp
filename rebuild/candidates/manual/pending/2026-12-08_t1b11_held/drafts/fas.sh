#!/bin/bash
# fas.sh <src.cpp> [func-substr]: compile with /FAs, print the leaf's frame symbol map (named + temps collapsed)
source /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentT1B11/t2/env.sh >/dev/null 2>&1
src=$1; f=${2:-DoTheCoolEffects}
rm -f $A/scratch/fa.asm $A/scratch/fa.obj
FABLE_ROOT=$W FABLE_HDR_OVERLAY=$A/HEADERS timeout 150 python3 -B $A/t2/clc.py $src $A/scratch/fa.obj /FAs "/Fa$(winepath -w $A/scratch/fa.asm 2>/dev/null)" >/dev/null 2>&1 || { echo CL_FAIL; exit 1; }
python3 - "$f" "$A/scratch/fa.asm" <<'PY'
import sys,re
f,a=sys.argv[1:3]; L=open(a,errors='replace').read().split('\n')
idx=[i for i,l in enumerate(L) if 'COMDAT' in l and f in l and L[i+1].startswith('_TEXT')][-1]
out=[];seen={}
for l in L[idx+1:]:
    m=re.match(r'^(\S+)\s*=\s*(-?\d+)\s*;\s*size = (\d+)',l)
    if m: 
        n,o,sz=m.group(1),int(m.group(2)),m.group(3)
        if o not in seen: seen[o]=[]; out.append(o)
        if not (n.startswith('$T') and any(x.startswith('$T') for x in seen[o])): seen[o].append(n if not n.startswith('$T') else 'T'+sz)
    elif l.startswith('?') or 'PROC' in l: break
base=0x130+4  # esp-rel = off + frame
print(' '.join('%x:%s'%(o+0x140 , '/'.join(seen[o])) for o in out))
PY
