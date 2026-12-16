#!/bin/bash
# build3.sh : P4B_STL3 respell_batch flow at the tip (reset, prep --auto, hand edits, assemble ports, build)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; cd $S/wt_p4b7
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b7 W=$S/wt_p4b7; echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
D=$S/p4b/stl3; rm -rf $D/out
python3 tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py prep $D/STL3.tsv $D/out --auto 2>&1 | tail -3
f=$(ls rebuild/src/compiled/00/42/*_0042aeb5.cpp); python3 - "$f" <<'PY'
import sys,re
f=sys.argv[1]; t=open(f,encoding='utf-8',newline='').read()
old='    _Base_ptr _M_upper_bound(const _Key& __k) const;\n};'
assert t.count(old)==1
t=t.replace(old,'private:                                               // STLport 4.6.2 _tree.h: _M_upper_bound is private (P4B_STL3, R7 port class)\n'+old)
t=re.sub(r'^(// Leaf: \S*?)QBEPAU_Rb_tree_node_base','\\1ABEPAU_Rb_tree_node_base',t,count=1,flags=re.M)
assert 'ABEPAU_Rb_tree_node_base' in t.split('\n')[1]
t=t.replace('\n// Identity (proven)','\n// Respelt (P4B_STL3): access letter Q -> A; the shared stlport/fable_map.h port of the caller 0x0042C058 calls the private\n//   STLport member, as the landed sibling self 0x0042AE90 is already spelt.\n// Identity (proven)',1)
open(f,'w',encoding='utf-8',newline='').write(t)
PY
python3 $D/assemble.py
python3 tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py build $D/STL3.tsv $D/out --kit-id P4B_STL3 > $D/build.log 2>&1; tail -2 $D/build.log
git status --short | wc -l
