#!/bin/bash
# cmpev.sh <obj> <symbol> <addr hex> <len dec> <out>: side-by-side retail v obj (mnemonic + operands; call/jump targets and relocated
# absolute operands masked to <reloc>), one line per instruction, "same"/"DIFF" prefix; header line with the counts
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
e=$(printf "0x%x" $((0x$3 + $4))); t=$(mktemp -d -p $S/w23/agentDEF32/x)
objdump -d -M intel --no-show-raw-insn --disassemble="$2" $1 | grep -P '^\s+[0-9a-f]+:' | sed 's/^\s*[0-9a-f]*:\s*//' | tr -s ' \t' ' ' | sed -E 's/ $//; s/^(call|j[a-z]+) [0-9a-f].*/\1/; s/ds:0x0\b/<reloc>/; s/,0x0$/,<z>/' > $t/n
objdump -d -M intel --no-show-raw-insn --start-address=0x$3 --stop-address=$e "$FABLE_EXE" | grep -P '^\s+[0-9a-f]+:' | sed 's/^\s*[0-9a-f]*:\s*//' | tr -s ' \t' ' ' | sed -E 's/ $//; s/^(call|j[a-z]+) [0-9a-f].*/\1/; s/ds:0x1[23][0-9a-f]{5}\b/<reloc>/; s/(mov eax,)0x13b8a98/\1<reloc>/; s/,0x0$/,<z>/' > $t/r
sed -i -E 's/(mov eax,)ds:<reloc>/\1<reloc>/; s/DWORD PTR <reloc>/DWORD PTR <reloc>/' $t/r $t/n
echo "# 0x$3 retail (left) v the port (right), mnemonic + operands, branch/call targets and relocated operands masked; $(wc -l < $t/r) v $(wc -l < $t/n) instructions" > $5
paste -d'|' $t/r $t/n | awk -F'|' '{print ($1==$2?"same ":"DIFF ") $1 " | " $2}' >> $5; rm -rf $t
grep -c '^DIFF' $5
