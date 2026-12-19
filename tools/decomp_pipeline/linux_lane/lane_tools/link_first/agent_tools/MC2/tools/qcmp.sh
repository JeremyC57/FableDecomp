#!/bin/bash
# qcmp.sh ADDR LEN LEAF SRC [CODE]: q2d + normalized diff to q/ADDR/nd.txt
cd $FABLE_P5_WORK; A=$1
CODE=${5:-0} python3 tools/q2d.py 0x$A $4 "$3" --len $2 $QF | head -1
n(){ cut -d' ' -f2- $1 | sed -E 's/\[0\]/[X]/g; s/^(j[a-z]+|call) 0x[0-9a-f]+/\1 T/; s/0x[0-9a-f]{6,}/X/g; s/^push X$/push 0/'; }
diff <(n q/$A/r.lst) <(n q/$A/b.lst) > q/$A/nd.txt; echo "ndiff $(grep -c '^[<>]' q/$A/nd.txt)"
