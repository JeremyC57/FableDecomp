#!/bin/bash
# wpcmp.sh SRC : q2d then normalized diff (targets masked)
cd $FABLE_P5_WORK
CODE=${CODE:-0x41a} python3 tools/q2d.py 0x009a5b60 $1 '?WinProcedure@CSystemManager@@CGJPAUHWND__@@IIJ@Z' --len 1382 $QF | head -1
n(){ cut -d' ' -f2- $1 | sed -E 's/\[0\]/[X]/g; s/0x[0-9a-f]+\]/X]/g; s/^(j[a-z]+|call) 0x[0-9a-f]+/\1 T/; s/(\[[a-z]+\*4) \+ X\]/\1]/; s/byte ptr \[eax \+ X\]/byte ptr [eax]/; s/0x[0-9a-f]{6,}/X/g'; }
diff <(n q/009a5b60/r.lst) <(n q/009a5b60/b.lst) > q/009a5b60/nd.txt; echo "ndiff $(grep -c '^[<>]' q/009a5b60/nd.txt)"
