#!/bin/bash
# cmp.sh ADDR LEAF [MAP] : compile HEAD's row and the edited row (edits/<same path>) with the row's catalog flags; comdat_cmp the leaf
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; cd $S/wt_p4b6
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b6 W=$S/wt_p4b6
a=$1; src=$(python3 -c "
import re;ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
for b in re.findall(r\"\[pscustomobject\]@\{(.*?)\n    \}\",ps,re.S):
  kv=dict(re.findall(r\"(\w+) = '([^']*)'\",b))
  if kv.get('Address','').lower()=='$a': print(kv['Source'])")
O=$S/p4b/ep8/obj; python3 $S/p4b/ep8/syms.py $a | cut -c1-300; mv $O/$a.obj $O/$a.head.obj
SRC=$S/p4b/ep8/edits/rebuild/src/compiled/$src python3 $S/p4b/ep8/syms.py $a | cut -c1-300
M=""; [ -n "$3" ] && M="--map=$3"
python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py "$2" $O/$a.head.obj $O/$a.obj $M | tail -4
