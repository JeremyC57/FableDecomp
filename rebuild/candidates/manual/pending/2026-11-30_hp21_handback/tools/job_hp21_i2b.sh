#!/usr/bin/env bash
# job_hp21_i2b.sh (HP21 item 2): equiv_check over NPlayerGui_CDrawHealth.h's includer closure for the waiting ctor opt-in (HEAD v HEAD+opt-in,
# HEAD v token), then the tracker pair for the unit (spec_i2.json). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP21
cd /home/user/FableDecomp; export PYTHONDONTWRITEBYTECODE=1
E=tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py
S=$A timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_gatehdr $A/evidence/i2/equiv_real.tsv $A/work/clos_i2.txt > $A/evidence/i2/equiv_real.log 2>&1
S=$A timeout 900 python3 -I -B $E $A/work/inc_head $A/work/inc_tok2 $A/evidence/i2/equiv_tok.tsv $A/work/clos_i2.txt > $A/evidence/i2/equiv_tok.log 2>&1
bash $A/tools/trkpair.sh i2 $A/work/spec_i2.json
echo JOBDONE > $A/work/job_i2b.done
