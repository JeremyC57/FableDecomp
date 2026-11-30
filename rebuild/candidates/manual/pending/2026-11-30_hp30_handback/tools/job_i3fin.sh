#!/usr/bin/env bash
# job_i3fin.sh <tag>: item 3 output over the batches done (no compile): a fresh tracker rec dump (HEAD baseline), witness501s derive on it,
# slot_classify, apply_table --dry of SLOT_SELF_SAME on a table copy, and the sandbox tracker with SELF_SAME added (0-move check) and with
# SLOT_OTHER added (before / after figure for HANDOFF). Sequential; run only when no batch compile is alive.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP30; t=$1
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PYTHONDONTWRITEBYTECODE=1 RV_A=$A/rv; cd /home/user/FableDecomp; E=$A/evidence/i3/$t; mkdir -p $E
$A/tools/job_trk.sh base_$t -
REC=$A/work/trk/base_$t/status/rec.json; TB=$A/work/trk/base_$t/rebuild/oracles/reloc_bindings.tsv
timeout 900 python3 -I -B $A/tools/witness501s.py derive i3 $REC --table $TB --out $E/derive > $E/derive.log 2>&1
timeout 900 python3 -I -B $A/tools/slot_classify.py $E/derive/PAIRS.tsv $REC $E /home/user/FableDecomp/rebuild/candidates/manual/pending/2026-11-30_hp25_handback/evidence/i3/SLOT_CANDIDATES.tsv > $E/classify.log 2>&1
FABLE_ROOT=$A/work/trk/base_$t timeout 900 python3 -I -B $A/tools/apply_table.py $E/SLOT_SELF_SAME.tsv --dry > $E/apply_table_dry_self_same.txt 2>&1
python3 -c "
L=open('$E/SLOT_OTHER.tsv').read().splitlines()[1:]
o=open('$E/SLOT_OTHER_ADD.tsv','w'); o.write('action\tsymbol\ttarget\twitness\tnote\n')
[o.write('add\t%s\t%s\t%s\tHP27 slot (sandbox only): %s\n'%(q[0],q[1],q[2],q[6])) for q in (l.split('\t') for l in L)]; o.close()
# 3-column (symbol, target, witness) copies: trk_sandbox25's table_add_file reads columns 0..2 after a header line
for a,b in (('SLOT_SELF_SAME.tsv','tadd_self_same.tsv'),('SLOT_OTHER_ADD.tsv','tadd_other.tsv')):
    L=open('$E/'+a).read().splitlines()[1:]; o=open('$E/'+b,'w'); o.write('symbol\ttarget\twitness\n')
    [o.write('\t'.join(l.split('\t')[1:4])+'\n') for l in L]
"
echo '{"table_add_file": "'$E/tadd_self_same.tsv'"}' > $E/spec_self_same.json; echo '{"table_add_file": "'$E/tadd_other.tsv'"}' > $E/spec_other.json
$A/tools/job_trk.sh ss_$t $E/spec_self_same.json
$A/tools/job_trk.sh ot_$t $E/spec_other.json
for k in ss ot; do timeout 900 python3 -I -B $A/tools/trkdiff.py $REC $A/work/trk/${k}_$t/status/rec.json $E/spec_self_same.json $E/trkdiff_$k.tsv > $E/trkdiff_$k.txt 2>&1; done
echo JOBDONE > $E/fin.done
