#!/bin/bash
# fn.sh <row.dis> <symbol-substring>: print one function's body compactly
awk -v s="$2" 'index($0,"<"s)&&/>:$/{p=1;print;next} p&&/>:$/{p=0} p' "$1" | grep -v "^$\|Disassembly" | awk '{$1=$1};1' | sed 's/^[0-9a-f]*: //' | cut -c1-90
