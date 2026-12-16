#!/bin/bash
# build4.sh : P4B_STL4 respell_batch flow at the tip (reset, prep --auto, assemble ports, build)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; cd $S/wt_p4b8
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b8 W=$S/wt_p4b8; echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
D=$S/p4b/stl4; rm -rf $D/out
python3 tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py prep $D/STL4.tsv $D/out --auto 2>&1 | tail -3
python3 $D/assemble4.py
f=$(ls rebuild/src/compiled/00/88/*_00884830.cpp); python3 - "$f" <<'PY'
import sys
f=sys.argv[1]; t=open(f,encoding='utf-8',newline='').read()
old='    iterator _M_insert(_Base_ptr __x, _Base_ptr __y, const value_type& __v, _Base_ptr __w = 0);\n'
assert t.count(old)==1
t=t.replace(old,'private:                                               // STLport 4.6.2 _tree.h: _M_insert is private (P4B_STL4, R7 port class)\n'+old+'public:\n')
t=t.replace('\n// Callees (this instantiation)','\n// Respelt (P4B_STL4): _M_insert takes STLport 4.6.2\'s private access letter (Q -> A), as its widened self 0x008843F0 is spelt.\n// Callees (this instantiation)',1)
open(f,'w',encoding='utf-8',newline='').write(t)
PY
python3 tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py build $D/STL4.tsv $D/out --kit-id P4B_STL4 > $D/build.log 2>&1; tail -4 $D/build.log
git status --short | wc -l
