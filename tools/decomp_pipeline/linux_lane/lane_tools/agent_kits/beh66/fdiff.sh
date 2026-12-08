#!/bin/bash
# fdiff.sh <obj1> <sym1> <obj2> <sym2>: diff the two functions' disassembly (relocs shown, addresses stripped)
d(){ llvm-objdump -d -r --no-show-raw-insn "$1" --disassemble-symbols="$2" 2>/dev/null | tail -n +7 | sed -E 's/^ *[0-9a-f]+:\s*//; s/^\s+//; s/<[^>]*>/<>/' | grep -v "^$"; }
diff <(d "$1" "$2") <(d "$3" "$4") > /tmp/fd.$$; echo "lines $(d "$1" "$2" | wc -l) vs $(d "$3" "$4" | wc -l), difflines $(grep -c '^[<>]' /tmp/fd.$$)"; head -${N:-30} /tmp/fd.$$; rm -f /tmp/fd.$$
