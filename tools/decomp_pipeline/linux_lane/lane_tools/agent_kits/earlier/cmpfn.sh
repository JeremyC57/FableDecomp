#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
# cmpfn.sh <obj> <symbol> <retail addr hex> <len dec>: normalized mnemonic diff of an object function vs retail (intel syntax)
obj=$1; sym=$2; a=$3; n=$4; d=$(dirname $obj)
objdump -d -M intel --no-show-raw-insn --disassemble="$sym" $obj | grep -P '^\s+[0-9a-f]+:' | sed 's/^\s*[0-9a-f]*:\s*//' | sed -E 's/ +/ /g; s/0x[0-9a-f]+//g; s/<[^>]*>//g; s/\s+$//; s/ +$//' > $d/new.n
e=$(printf "0x%x" $((0x$a + n)))
objdump -d -M intel --no-show-raw-insn --start-address=0x$a --stop-address=$e "$FABLE_EXE" | grep -P '^\s+[0-9a-f]+:' | sed 's/^\s*[0-9a-f]*:\s*//' | sed -E 's/ +/ /g; s/0x[0-9a-f]+//g; s/<[^>]*>//g; s/ds://g; s/\s+$//; s/ +$//' > $d/ret.n
sed -i 's/ds://g' $d/new.n
for f in $d/new.n $d/ret.n; do sed -i -E "s/^(j[a-z]+|call) [0-9a-f]+\s*$/\1/" $f; done
echo "new $(wc -l < $d/new.n) ret $(wc -l < $d/ret.n)"; diff $d/ret.n $d/new.n | head -${5:-30}
