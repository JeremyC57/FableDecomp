#!/usr/bin/env bash
# run_anchor.sh: the anchor rule's compare (patched tracker + the proposed list), its planted control (one line in a wrong object) and the
# no-list control (patched tracker, no list = baseline), serially; then trkcmp of each against work/trk_pre.
: ${S:?}; W=$S/w22/agentNF502; cd $W
bash tracker/run_trk.sh anc $W/work/ovl_anc $W/tracker/ns502_anchor.py
bash tracker/run_trk.sh anc_plant $W/work/ovl_anc_plant $W/tracker/ns502_anchor.py
bash tracker/run_trk.sh anc_nolist "" $W/tracker/ns502_anchor.py
mkdir -p tracker/compare
for n in anc anc_plant anc_nolist; do python3 tracker/trkcmp.py work/trk_pre/rec.json work/trk_$n/rec.json > tracker/compare/trkcmp_$n.txt; done
echo done > work/run_anchor.done
