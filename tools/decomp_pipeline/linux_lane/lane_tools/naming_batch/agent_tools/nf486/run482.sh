#!/usr/bin/env bash
# NF483: run480.sh with gate482.py (self renames from selfren.tsv) in place of gate438.py.
# run482.sh <batch>: one heavy chain per batch, run in the background (nohup) by the caller; every grade / compile / link step has
# `timeout 900` on its own line. 1. definer HEAD objects (defobj.py, the renames' targets; prechecks passed earlier in pre.log)
# 2. runpair480.sh (vland HEAD v new, one LANDVERIFY_WORK path)  3. objgate (gate438), name_gate (namegate438), pk (pkgate438),
# /FORCE link (linkgate438) + a planted duplicate control, xrcheck438. Writes work/run_<b>.done.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w22/agentNF486; b=$1
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
cd $W
cut -f4 batches/$b/renames.tsv | sort -u > work/${b}_tg.txt
todo=""; for t in $(cat work/${b}_tg.txt); do [ -f work/g/${t}_D/$t.obj ] || todo="$todo $t"; done
[ -n "$todo" ] && timeout 900 python3 tools/defobj.py $todo > work/defobj_$b.out 2>&1
echo DEFOBJ_DONE > work/run_$b.step
BATCH=$b bash tools/runpair480.sh $b $(cat batches/$b/rows.txt)
echo RUNPAIR_DONE > work/run_$b.step
timeout 900 python3 tools/gate482.py $b $b > work/og_$b.out 2>&1
timeout 900 python3 tools/namegate438.py $b > work/ng_$b.out 2>&1
timeout 900 python3 tools/pkgate438.py $b $b > work/pk_$b.out 2>&1
timeout 900 python3 tools/linkgate438.py $b $b $(cat work/${b}_tg.txt) > work/lk_$b.out 2>&1
timeout 900 python3 tools/xrcheck438.py $b > work/xr_$b.out 2>&1
echo done > work/run_$b.done
