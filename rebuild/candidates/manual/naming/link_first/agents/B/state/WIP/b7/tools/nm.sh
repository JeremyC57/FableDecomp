#!/bin/bash
# nm.sh SPELLING... : grep -F each full spelling in the three PDB name sets
source /opt/fable_lane/p9_b7.env; cd $W/ghidra_out
for s in "$@"; do echo "== $s"; for f in egor_pdb_names fablewin_pdb_names egod_carved_names; do grep -F -n -- "$s" $f.tsv | head -${N:-3} | cut -c1-260 | sed "s/^/$f:/"; done; done
