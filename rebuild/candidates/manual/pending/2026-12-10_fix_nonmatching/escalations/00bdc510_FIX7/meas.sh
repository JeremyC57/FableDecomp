#!/bin/bash
# meas.sh <src.cpp> : c2 IL probe (no grade): keys of the new[] count product (W key first?) and base temp numbers
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
t=$(basename $1 .cpp)
( cd /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentFIX7/tools/sched && env FABLE_ROOT=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/wt_BEH69 FABLE_HDR_OVERLAY=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentFIX7/HDR C2PRIO_RUNS=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentFIX7/x/c2runs/$t timeout 600 python3 host.py /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentFIX7/tools/il/dump2.py $1 /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentFIX7/x/c2p/$t.json >/dev/null 2>&1 )
FN='?UpdateForeground@CEngineLandscapeMap' python3 /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentFIX7/tools/il/mulk.py /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentFIX7/x/c2p/$t.json | grep 'ty=2004'
python3 - /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentFIX7/x/c2p/$t.json <<'PY'
import json,struct,sys
t=json.load(open(sys.argv[1])); syms=t['syms']; ev=t['events']
import os
pi=[i for i,e in enumerate(ev) if e[0]=='pipe']; ti=[i for i in pi if 'UpdateForeground@CEngineLandscapeMap' in (ev[i][1] or '')][0]; prev=max([i for i in pi if i<ti] or [-1])
for e in ev[prev+1:ti]:
    if e[0]!='t': continue
    d=struct.unpack('<12I',bytes.fromhex(e[2]))
    if d[1]==0x27a and (d[2]>>16)==0x2004:
        for o in e[3][2:]:
            od=struct.unpack('<12I',bytes.fromhex(o[1])); s=syms.get('%x'%od[6]); w=struct.unpack('<12I',bytes.fromhex(s[3]))
            print('  base temp #%x mod4=%d'%(w[7],w[7]%4))
PY
rm -rf /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentFIX7/x/c2runs/$t
