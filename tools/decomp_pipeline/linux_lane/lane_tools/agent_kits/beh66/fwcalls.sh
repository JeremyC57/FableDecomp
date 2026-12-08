#!/bin/bash
# fwcalls.sh <va> <len>: FableWin.exe debug function's calls in order, ILT thunks resolved, PDB names
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; F="$S/pdb/debug tlc/FableWin.exe"; G=$S/w23/wt_BEH66/ghidra_out
objdump -d -M intel --no-show-raw-insn --start-address=0x$1 --stop-address=$((0x$1+$2)) "$F" | grep -E "call" | while read ad x t rest; do
 case $t in 0x*) tg=$(objdump -d -M intel --no-show-raw-insn --start-address=$t --stop-address=$(($t+5)) "$F" | tail -1 | awk '{print $NF}'); h=$(printf '%08x' $((tg))); n=$(awk -F'\t' -v h=$h 'tolower($1)==h{print $2;exit}' $G/fablewin_pdb_names.tsv); echo "$ad $h $n";; *) echo "$ad $t";; esac; done
