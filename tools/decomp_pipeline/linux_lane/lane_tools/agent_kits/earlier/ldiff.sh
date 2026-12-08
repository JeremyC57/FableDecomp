#!/bin/bash
# ldiff.sh <obj> <leaf> <addr> <len>: leaf mnemonic diff vs retail (operands normalised)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wine/env.sh >/dev/null 2>&1
D=$(dirname $1)
llvm-objdump -d --no-show-raw-insn --x86-asm-syntax=intel --disassemble-symbols="$2" $1 | grep -P "^\s+[0-9a-f]+:" | sed -E 's/^\s+[0-9a-f]+:\s+//; s/0x[0-9a-f]+ <[^>]*>/T/; s/\s+/ /g' > $D/ours.txt
objdump -d -M intel --no-show-raw-insn --start-address=0x$3 --stop-address=$((0x$3+$4)) "$FABLE_EXE" | grep -P "^\s+[0-9a-f]+:" | sed -E 's/^\s+[0-9a-f]+:\s+//; s/0x[0-9a-f]+$/T/; s/DWORD PTR/dword ptr/g; s/BYTE PTR/byte ptr/g; s/WORD PTR/word ptr/g; s/\s+/ /g' > $D/ret.txt
echo "insns ours $(wc -l < $D/ours.txt) retail $(wc -l < $D/ret.txt); diff lines $(diff <(awk '{print $1}' $D/ours.txt) <(awk '{print $1}' $D/ret.txt) | grep -c '^[<>]')"
