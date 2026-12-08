#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
# hdrgate.sh: pin moved asserts, run hdrcheck2 on the overlay, flag any pre-existing macro (or default) that is not =same
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w23/agentDEF32; W=$S/w23/wt_DEF32; T=$W/tools/decomp_pipeline/linux_lane/lane_tools
cd $A/HEADERS && hs=$(find . -name '*.h' | sed 's#^\./##'); cd $W
python3 $T/lane_merge/pin_asserts.py $W/rebuild/include $A/HEADERS $hs | grep -v 'pinned 0$'
HDRCHECK_STUBS=$A/stubinc python3 $T/coordinator/hdrcheck2.py $A/HEADERS > $A/gen/hdrcheck_now.txt
python3 - <<'PY'
import re,glob,os
A="/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentDEF32"
mine=set()
for h in glob.glob(A+"/HEADERS/engine/*.h"):
    mine|=set(re.findall(r"#ifdef (FABLE_RETAIL_\w+)\n\s*//\s*Opt-in \((?:agent DEF|pilot)",open(h).read()))
bad=0
for l in open(A+"/gen/hdrcheck_now.txt"):
    for m in re.finditer(r"(\S+)=DIFF",l):
        if m.group(1) not in mine: print("GATE:",l.split()[1],m.group(1)); bad+=1
print("hdrgate: %d header(s), %d non-opt-in DIFF"%(sum(1 for _ in open(A+"/gen/hdrcheck_now.txt")),bad))
PY
