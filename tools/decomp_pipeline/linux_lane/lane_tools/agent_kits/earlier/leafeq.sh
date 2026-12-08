#!/bin/bash
# leafeq.sh <objA> <objB> <leaf>: same|DIFF of one function's disassembly (mnemonics, operands, relocation names; offsets dropped)
f(){ objdump -dr --no-show-raw-insn "$1" | awk -v s="<$2>:" 'index($0,s){p=1;next} p&&/>:$/{p=0} p' | sed -E 's/^ *[0-9a-f]+:\s*//; s/<[^>]*>//g; s/\b[0-9a-f]+ $//' | grep -v "^$"; }
a=$(f "$1" "$3" | md5sum); b=$(f "$2" "$3" | md5sum); n=$(f "$1" "$3" | wc -l)
[ "$a" == "$b" ] && [ $n -gt 0 ] && echo "same ($n lines)" || echo "DIFF ($n lines)"
