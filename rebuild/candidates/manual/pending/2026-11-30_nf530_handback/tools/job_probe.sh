#!/usr/bin/env bash
# job_probe.sh <tag> <rowsdir> <addr...>: compile-only HEAD + new objects (job_obj.sh, one at a time, timeout 900 each), then objcmp on the
# new leaf (the row's // Leaf: line) and pk_all --leaf --addrs on the new object. Sequential.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; A=$S/w22/agentNF530; W=$A/work; R=rebuild/src/compiled
t=$1; RD=$2; shift 2; V=$W/probe/$t; mkdir -p $V
HA=""; NA=""; for a in "$@"; do HA="$HA $a=$(ls $R/*/*/*_$a.cpp | head -1)"; NA="$NA $a=$RD/$a.cpp"; done
bash $A/hptools/job_obj.sh $V/obj_h - $HA
bash $A/hptools/job_obj.sh $V/obj_n - $NA
for a in "$@"; do g=$(grep -m1 -oP '^//\s*Leaf:\s*\K\S+' $RD/$a.cpp)
  timeout 900 python3 -I -B $A/hptools/objcmp.py $V/obj_h/$a.obj $V/obj_n/$a.obj "$g" > $V/objcmp_$a.txt 2>&1
  timeout 900 python3 -I -B $A/hptools/pk_all.py $V/obj_n/$a.obj $a "--leaf=$g" --addrs=$W/addrs.tsv > $V/pk_n_$a.txt 2>&1; done
echo JOBDONE > $V/done
