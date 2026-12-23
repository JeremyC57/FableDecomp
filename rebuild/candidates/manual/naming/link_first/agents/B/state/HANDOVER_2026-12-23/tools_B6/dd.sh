#!/bin/bash
# dd.sh OBJ SYM ADDR LEN : normalized diff of our function vs retail
T=$(dirname $0)
norm() { sed 's/ <.*//; s/0x[0-9a-f]\{5,\}/X/g; s/ds:0x0$/ds:X/; s/call .*/call/; s/^j\([a-z]*\) .*/j\1/'; }
objdump -d -M intel --no-show-raw-insn "--disassemble=$2" "$1" | awk 'f;/^[0-9a-f]+ </{f=1}' | sed 's/^ *[0-9a-f]*:\t//' | grep -v '^\s*$' | norm > $S/p9_b6/.o.s
bash $T/rdis.sh $3 $4 | cut -f3 | grep -v '^\s*$' | norm > $S/p9_b6/.r.s
diff $S/p9_b6/.r.s $S/p9_b6/.o.s
