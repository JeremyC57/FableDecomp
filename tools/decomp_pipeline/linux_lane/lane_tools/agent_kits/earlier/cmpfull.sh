#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
# cmpfull.sh <obj> <symbol> <addr hex> <len dec>: diff with immediates (relocated operands masked)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
d=$(dirname $1); e=$(printf "0x%x" $((0x$3 + $4)))
objdump -d -M intel --no-show-raw-insn --disassemble="$2" $1 | grep -P '^\s+[0-9a-f]+:' | sed 's/^\s*[0-9a-f]*:\s*//' | tr -s ' \t' ' ' | sed -E 's/ $//; s/^(call|j[a-z]+) .*/\1/' > $d/nf.txt
objdump -d -M intel --no-show-raw-insn --start-address=0x$3 --stop-address=$e "$FABLE_EXE" | grep -P '^\s+[0-9a-f]+:' | sed 's/^\s*[0-9a-f]*:\s*//' | tr -s ' \t' ' ' | sed -E 's/ds://; s/ $//; s/^(call|j[a-z]+) .*/\1/' > $d/rf.txt
diff $d/rf.txt $d/nf.txt | grep '^[<>]' | grep -vE '0x1[23][0-9a-f]{5}\b|0x0\]?$|0x0$' | head -${5:-20}
