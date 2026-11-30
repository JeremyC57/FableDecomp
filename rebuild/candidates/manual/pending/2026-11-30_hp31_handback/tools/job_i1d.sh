#!/usr/bin/env bash
# job_i1d.sh: item 1 HEAD-side grade_src (slots of HEAD's own ??_7), then a fresh HEAD tracker baseline (no compile beside it), then
# witness501s derive of the HEAD and new grades on a copy of the current table.
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP31
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; R=rebuild/src/compiled
$B/tools/job_gsrc.sh i1h 0064f659 $R/00/64/NPlayerGuiCDrawQuestInfo_CDrawQuestInfo_0064f659.cpp '??0CDrawQuestInfo@NPlayerGui@@QAE@PAVCPlayerGui@@PAX@Z'
$B/tools/job_gsrc.sh i1h 00655b33 $R/00/65/global_stdlistallocatesentinel0x10_00655b33.cpp '?std_list_allocate_sentinel_0x10@@YIPAPAXPAPAXPAX1@Z'
cp rebuild/oracles/reloc_bindings.tsv $B/work/rb_head.tsv
bash $B/tools/job_trk.sh base1 -
export RV_A=$B/rv W501_OWNER=HP31 W501_COMPILE_ONLY=1; REC=$B/work/trk/base1/status/rec.json
for t in i1h i1n; do
  timeout 900 python3 -I -B $B/tools/witness501s.py derive $t $REC --out $B/evidence/i1/derive_$t --table $B/work/rb_head.tsv > $B/evidence/i1/derive_$t.log 2>&1
  timeout 900 python3 -I -B $B/tools/witness501s.py control $t $REC --table $B/work/rb_head.tsv > $B/evidence/i1/control_${t}_headtable.txt 2>&1
done
echo JOBDONE > $B/work/i1d.done
