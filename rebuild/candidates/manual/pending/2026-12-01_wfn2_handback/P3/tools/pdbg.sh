#!/bin/bash
# grep the three PDB name sets for a regex
cd /home/user/FableDecomp
for f in ghidra_out/egor_pdb_names.tsv ghidra_out/fablewin_pdb_names.tsv ghidra_out/egod_carved_names.tsv; do grep -E -- "$1" $f | sed "s|^|$(basename $f .tsv): |" | head -${2:-20}; done
