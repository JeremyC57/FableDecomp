#!/usr/bin/env bash
# trackdry504_anchor.sh: NF504 item 4 tracker patch compare, back to back on one tree: A = tree tracker (ns504.py), B = patched (ns504p.py),
# P0 = tree tracker + positive plant (work/ovl_p4), P = patched + positive plant, N = patched + negative plant (work/ovl_n4: thunk of a
# NON-anchored owner). trkcmp A->B (must be 0 moves), P0->P (the plant closes only with the patch), A->N (the negative plant stays open).
: ${S:?}; W=$S/w22/agentNF513; cd $W; export PYTHONDONTWRITEBYTECODE=1
bash tracker/run_trk.sh an_A "" $W/tracker/ns504.py
bash tracker/run_trk.sh an_B "" $W/tracker/ns504p.py
bash tracker/run_trk.sh an_P0 $W/work/ovl_p4 $W/tracker/ns504.py
bash tracker/run_trk.sh an_P $W/work/ovl_p4 $W/tracker/ns504p.py
bash tracker/run_trk.sh an_N $W/work/ovl_n4 $W/tracker/ns504p.py
mkdir -p tracker/compare
python3 tracker/trkcmp.py work/trk_an_A/rec.json work/trk_an_B/rec.json > tracker/compare/trkcmp_anchor_nopatch_v_patch.txt
python3 tracker/trkcmp.py work/trk_an_P0/rec.json work/trk_an_P/rec.json > tracker/compare/trkcmp_anchor_plant_nopatch_v_patch.txt
python3 tracker/trkcmp.py work/trk_an_A/rec.json work/trk_an_N/rec.json > tracker/compare/trkcmp_anchor_negative_control.txt
echo done > work/trackdry_anchor.done
