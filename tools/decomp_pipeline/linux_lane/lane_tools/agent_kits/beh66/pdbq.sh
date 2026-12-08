#!/bin/bash
# pdbq.sh <symbol>...: which PDB name sets (Ego_r, FableWin, egod_carved) carry each exact symbol
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
G=$W/ghidra_out
for s in "$@"; do r=""; awk -F'\t' -v s="$s" '$2==s{f=1} END{exit !f}' $G/egor_pdb_names.tsv && r="$r Ego_r"; awk -F'\t' -v s="$s" '$2==s{f=1} END{exit !f}' $G/fablewin_pdb_names.tsv && r="$r FableWin"; awk -F'\t' -v s="$s" '$1==s{f=1} END{exit !f}' $G/egod_carved_names.tsv && r="$r Ego_d"; echo "$s:${r:- NONE}"; done
