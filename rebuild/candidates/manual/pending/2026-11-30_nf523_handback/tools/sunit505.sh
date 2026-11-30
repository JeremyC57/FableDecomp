#!/usr/bin/env bash
# sunit505.sh (NF506: SU_OBJDIR) = sunit503.sh <b>: s_unit_check (repo copy, unchanged) over sandboxes holding batch <b>'s owner AND thin texts, --objdir = the NEW owner
# objects; then the planted control: the same sandbox with each thin row's Leaf changed to the absent `_$E9` (must FAIL "leaf not defined").
: ${S:?}; W=$S/w22/agentNF523; b=$1; cd $W; R=/home/user/FableDecomp
for v in real plant; do
python3 - $b $v <<'PY'
import sys, os, re
sys.path.insert(0, "/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF523/tools")
from vthelp503 import sandbox, catalog
b, v = sys.argv[1:3]; W = "/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF523"
ent = catalog(); files = {}
for a in open(f"{W}/batches/{b}/rows.txt").read().split():
    t = open(f"{W}/batches/{b}/rows/{a}.cpp").read()
    if v == "plant" and "#include \"../src/compiled/" in t: t = t.replace("// Leaf: _$E2", "// Leaf: _$E9")
    files[ent[a]["Source"]] = t
sandbox(f"{W}/work/su_{b}_{v}/root", files)
PY
python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/s_unit_check.py $W/work/su_${b}_$v/root --objdir ${SU_OBJDIR:-$W/work/th_$b/pn/wd} > work/su_${b}_$v.out 2>&1
done
