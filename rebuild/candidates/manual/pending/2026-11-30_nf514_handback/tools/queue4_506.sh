#!/usr/bin/env bash
# queue4_506.sh: NF506 after queue3: the F3 census remainder; compile the F2 owners 0x00B761D0 / 0x00B751F0 at HEAD (tcensus504 f2own, no locks), then rerun F2's
# definer link with the owners on the HEAD side (deflink506). Launch with nohup.
: ${S:?}; W=$S/w22/agentNF514; cd $W; export S PYTHONDONTWRITEBYTECODE=1
bash tools/tcensus504.sh f2own 00b761d0 00b751f0 > work/tc_f2own.out 2>&1
# the F3 census rows that tc_f3 left uncompiled (its one vland hit timeout 900): compile them in a second census
miss=$(awk '$2=="NO_OBJ"{print $1}' work/tc_f3/HITS.tsv | sort -u | tr '\n' ' ')
cp work/tc_f3.syms work/tc_f3b.syms; [ -n "$miss" ] && bash tools/tcensus504.sh f3b $miss > work/tc_f3b.out 2>&1
unset DL_WATCH
python3 tools/deflink506.py F2 00b761d0 00b751f0 > work/deflink506_F2.out 2>&1
bash tools/deflink504.sh F2 "$(head -1 work/deflink_F2.args)" $(tail -n +2 work/deflink_F2.args | tr '\n' ' ') > work/deflink_F2.out 2>&1
mv evidence/link_F2_def.txt evidence/link_F2_plant.txt batches/F2/evidence/ 2>/dev/null
export DL_WATCH="_vorbis_ftoi@8|_FtoL@8"
python3 tools/deflink506.py F3 $(cat work/f3_definers.txt 2>/dev/null) > work/deflink506_F3.out 2>&1
bash tools/deflink504.sh F3 "$(head -1 work/deflink_F3.args)" $(tail -n +2 work/deflink_F3.args | tr '\n' ' ') > work/deflink_F3.out 2>&1
mv evidence/link_F3_def.txt evidence/link_F3_plant.txt batches/F3/evidence/ 2>/dev/null
echo done > work/queue4.done
