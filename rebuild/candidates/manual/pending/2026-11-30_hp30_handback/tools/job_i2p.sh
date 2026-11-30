#!/usr/bin/env bash
# job_i2p.sh: item 2 probes, sequential (one VC7.1 compile at a time, each under timeout 900).
# Expectations stated before the run (evidence/i2/EXPECT_probe.txt): binders RELOCATION_MATCH at 38 / 46 / 46 / 67 / 67 bytes;
# 0x0043B570 new leaf RELOCATION_MATCH 3661 as HEAD; pk_all new: the four DeleteData copies EQ (HEAD NEQ 8 v 52/52/60/60), the gained
# stat-bar ??1 / ??_G copies EQ at their addrs.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP30
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$A/work; R=rebuild/src/compiled
OV=$A/HEADERS/rebuild/include
for a in 00443190 004431f0 00443220 00443c50 00443ca0; do
  g=$(grep -m1 '^// Leaf:' $A/rows/b/$a.cpp | awk '{print $3}')
  bash $A/tools/job_gsrc.sh bn $a $A/rows/b/$a.cpp "$g"
done
bash $A/tools/job_gsrc.sh i2n 0043b570 $A/rows/i2/0043b570.cpp '??0CPlayerGui@@QAE@ABVCMainGameComponent@@AAVCWorld@@AAVCGamePlayerInterface@@AAVCPlayerManager@@ABVCGraphicDataBank@@@Z' $OV
$A/tools/job_obj.sh $W/obj_i2h - 0043b570=$R/00/43/CPlayerGui_CPlayerGui_0043b570.cpp
$A/tools/job_obj.sh $W/obj_i2n $OV 0043b570=$A/rows/i2/0043b570.cpp
$A/tools/job_obj.sh $W/obj_bn - 00443190=$A/rows/b/00443190.cpp 004431f0=$A/rows/b/004431f0.cpp 00443220=$A/rows/b/00443220.cpp 00443c50=$A/rows/b/00443c50.cpp 00443ca0=$A/rows/b/00443ca0.cpp
L='??0CPlayerGui@@QAE@ABVCMainGameComponent@@AAVCWorld@@AAVCGamePlayerInterface@@AAVCPlayerManager@@ABVCGraphicDataBank@@@Z'
mkdir -p $A/evidence/i2
for s in h n; do
  timeout 900 python3 -I -B $A/tools/pk_all.py $W/obj_i2$s/0043b570.obj 0043b570 "--leaf=$L" --addrs=$W/addrs_i2.tsv > $A/evidence/i2/pk_0043b570_$s.txt 2>&1
done
echo JOBDONE > $W/i2p.done
