#!/bin/bash
# alln.sh SUBSTR... : names in the 3 PDB sets containing all substrings (fixed)
source /opt/fable_lane/p9_b4.env; cd $W/ghidra_out
for f in egor_pdb_names.tsv fablewin_pdb_names.tsv egod_carved_names.tsv; do r=$(cat $f); for s in "$@"; do r=$(grep -F -- "$s" <<<"$r"); done; [ -n "$r" ] && sed "s/^/${f%%_*} /" <<<"$r" | cut -c1-330 | head -${MAX:-12}; done
