#!/usr/bin/env bash
# job_g2.sh: new payloads for the three A1 rows with rewritten self-contained tests, strict vland new; HEAD grade_src of 0x004431C0 with its
# mangled HEAD leaf (built sha1 v the new leaf). Sequential.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; A=$S/w22/agentNF530; W=$A/work
P=""; for a in 0046ef6b 0046f483 0046f760; do P="$P $a=$A/batches/A1/rows/$a.cpp,$A/batches/A1/tests/${a}_test.cpp"; done
timeout 900 python3 -I -B $A/hptools/mkpair.py $W/payt $P > $W/mkpair_t.log 2>&1
ROOTDIR=$W/root_head bash $A/hptools/grade.sh $W/payt/new $W/gt/new 0046ef6b 0046f483 0046f760
bash $A/hptools/job_gsrc.sh h3 004431c0 $(ls rebuild/src/compiled/00/44/*_004431c0.cpp) '??1CRecordWithEntryList@@QAE@XZ'
bash $A/hptools/job_gsrc.sh h3 00443c10 $(ls rebuild/src/compiled/00/44/*_00443c10.cpp) '?CGuiControlTreePane_Destructor_3@GuiControlTreePaneOverlay@@QAEPAU1@E@Z'
echo JOBDONE > $W/g2.done
