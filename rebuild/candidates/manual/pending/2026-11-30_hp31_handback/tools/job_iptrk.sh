#!/usr/bin/env bash
# job_iptrk.sh: HEAD-source grade_src of the 15 CIntelligentPointer rows (tag iph; relpairs_old), the unit dir, the spec, then the tracker
# dry runs (HEAD baseline base29, unit ipu) and trkdiff. Sequential; no compile beside the tracker.
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP31
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$B/work; U=$B/UNITS/hp29_ip_unit
for a in $(cut -f2 $B/ip_pairs.tsv); do
  src=$(awk -F'\t' -v a=$a '$1=="row" && $2==a{print $3}' $W/ip_srcs.tsv)
  old=$(grep -oP '^void\* __fastcall \K\w+' $src)
  if grep -q 'void\* pointer' $src; then sym="?${old}@@YIPAXPAXHI@Z"; else sym="?${old}@@YIPAXPAUCIntelligentPointer@@HI@Z"; fi
  bash $B/tools/job_gsrc.sh iph $a $src "$sym"
done
python3 -I -B $B/tools/mkunit.py $U $W/pay_ip $B/rows/ip $(cut -f2 $B/ip_pairs.tsv) > $W/mkunit_ip.log 2>&1
python3 -I -B $B/tools/mkspec.py $U iph pilot $W/spec_ip.json > $W/mkspec_ip.log 2>&1
bash $B/tools/job_trk.sh base29 -
bash $B/tools/job_trk.sh ipu $W/spec_ip.json
python3 -I -B $B/tools/trkdiff.py $W/trk/base29/status/rec.json $W/trk/ipu/status/rec.json $W/spec_ip.json $B/evidence/ip/trkdiff_ip.tsv > $B/evidence/ip/trkdiff_ip.txt 2>&1
echo JOBDONE > $W/iptrk.done
