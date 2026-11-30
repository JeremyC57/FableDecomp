#!/usr/bin/env bash
# trackdry505_anchor.sh: NF506 item 3 tracker-patch compares, back to back on one tree. A = tree tracker (ns505.py), B = patched (ns505p.py:
# tracker/anchor_thunk504.py applied), R0 = tree tracker + the T3 overlay (catalog lines first), R = patched + T3, N = patched + T3 + a
# negative plant (a thin `_$E2` row of the NON-anchored owner 0x01224290 with its einit line). trkcmp A->B (the rule alone: 0 moves),
# A->R (the rule plus the rows: exactly the 15 thunks), R0->R (the rule is what closes them), R->N (the planted thunk stays open).
: ${S:?}; W=$S/w22/agentNF512; cd $W; export PYTHONDONTWRITEBYTECODE=1
bash tracker/run_trk.sh an_A "" $W/tracker/ns505.py
bash tracker/run_trk.sh an_B "" $W/tracker/ns505p.py
bash tracker/run_trk.sh an_R0 $W/work/ovl_T3 $W/tracker/ns505.py
bash tracker/run_trk.sh an_R $W/work/ovl_T3 $W/tracker/ns505p.py
bash tracker/run_trk.sh an_N $W/work/ovl_T3N $W/tracker/ns505p.py
mkdir -p tracker/compare
python3 tracker/trkcmp.py work/trk_an_A/rec.json work/trk_an_B/rec.json > tracker/compare/trkcmp_T3_rule_alone.txt
python3 tracker/trkcmp.py work/trk_an_A/rec.json work/trk_an_R/rec.json > tracker/compare/trkcmp_T3_rule_plus_rows.txt
python3 tracker/trkcmp.py work/trk_an_R0/rec.json work/trk_an_R/rec.json > tracker/compare/trkcmp_T3_rows_nopatch_v_patch.txt
python3 tracker/trkcmp.py work/trk_an_R/rec.json work/trk_an_N/rec.json > tracker/compare/trkcmp_T3_negative_control.txt
python3 tracker/trkcmp.py work/trk_an_A/rec.json work/trk_an_R0/rec.json > tracker/compare/trkcmp_T3_rows_alone.txt
echo done > work/trackdry_anchor.done
