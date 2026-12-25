#!/bin/bash
# pairdtor.sh KIT: new names ~pair in HAND.tsv that no PDB name set has (EXTRA_RULES "~pair without a PDB record": the row keeps its landed name)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1
awk -F'\t' '$2!=$3{print $3}' $L/k/$1/HAND.tsv | grep '^??1?\$pair@' | sort -u | while read -r s; do grep -qF -- "$s" $W/ghidra_out/egor_obj_functions.tsv $W/ghidra_out/fablewin_obj_functions.tsv $W/ghidra_out/egod_carved_functions.tsv 2>/dev/null && echo "in a PDB: $s" || echo "NOT IN A PDB: $s"; done; echo "pairdtor $1 done"
