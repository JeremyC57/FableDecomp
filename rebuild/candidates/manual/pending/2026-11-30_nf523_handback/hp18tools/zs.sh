#!/usr/bin/env bash
# zs.sh <log> <root> <file> [flags...]: VC7.1 syntax-only compile (/Zs) of one file against FABLE_ROOT=<root>; appends ZS_PASS|ZS_FAIL.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
W=$S/w22/agentNF523; log=$1; export FABLE_ROOT=$2; f=$3; shift 3; cd /home/user/FableDecomp
o=$(timeout 900 python3 -I -B $W/tools/ccl.py $f $W/work/zs_dummy.obj /Zs "$@" 2>&1)
if echo "$o" | grep -q "^rc 0"; then echo "ZS_PASS $f" >> $log; else echo "ZS_FAIL $f $(echo "$o" | grep -i error | head -2 | tr '\n' ' ' | head -c 300)" >> $log; fi
