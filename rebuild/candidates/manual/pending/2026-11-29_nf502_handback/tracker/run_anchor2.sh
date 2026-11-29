#!/usr/bin/env bash
# run_anchor2.sh: the final anchor + chain patches on one tree, back to back: no-list control; anchor list; wrong-object control; the hard
# control (a real object holding the proc for a name in two objects); then the chain list, its control, on top of the anchor list.
: ${S:?}; W=$S/w22/agentNF502; cd $W
bash tracker/run_trk.sh anc2_nolist "" $W/tracker/ns502_anchor.py
for n in anc2 anc2_plant anc2_hard; do bash tracker/run_trk.sh $n $W/work/ovl_$n $W/tracker/ns502_anchor.py; done
for n in chain2_none chain2 chain2_plant; do bash tracker/run_trk.sh $n $W/work/ovl_$n $W/tracker/ns502_chain.py; done
for n in anc2 anc2_plant anc2_hard; do python3 tracker/trkcmp.py work/trk_anc2_nolist/rec.json work/trk_$n/rec.json > tracker/compare/trkcmp_$n.txt; done
for n in chain2 chain2_plant; do python3 tracker/trkcmp.py work/trk_chain2_none/rec.json work/trk_$n/rec.json > tracker/compare/trkcmp_$n.txt; done
python3 tracker/trkcmp.py work/trk_anc2_nolist/rec.json work/trk_chain2_none/rec.json > tracker/compare/trkcmp_chain2_none_vs_anc2.txt
echo done > work/run_anchor2.done
