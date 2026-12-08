#!/bin/bash
# dd.sh <obj> <leaf> <hexaddr> <len>: normalized instruction diff (ours vs retail), numbers stripped
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
o=$1; l=$2; a=$3; n=$4
norm(){ sed -E 's/<[^>]*>//g; s/0x[0-9a-f]+//g; s/\b[0-9]+\b//g; s/(byte|dword|word|qword) ptr/\1/gi; s/ds://g; s/[ \t]+/ /g; s/ ?\+ ?/+/g; s/ ,/,/g; s/, /,/g' | tr 'A-Z' 'a-z'; }
llvm-objdump -d --no-show-raw-insn -M intel --disassemble-symbols="$l" $o | grep -E '^ +[0-9a-f]+:' | cut -f2- | norm > $A/scratch/ours.txt
objdump -d -M intel --no-show-raw-insn --start-address=0x$a --stop-address=$(printf '0x%x' $((0x$a+n))) "$FABLE_EXE" | grep -E '^ +[0-9a-f]+:' | cut -f2- | norm > $A/scratch/ret.txt
echo "ours $(wc -l < $A/scratch/ours.txt) retail $(wc -l < $A/scratch/ret.txt)"; diff $A/scratch/ret.txt $A/scratch/ours.txt
