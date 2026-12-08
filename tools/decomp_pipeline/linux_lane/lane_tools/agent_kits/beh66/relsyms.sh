#!/bin/bash
# relsyms.sh <obj> [funcsym]: relocation-target symbols per defined function (objdump -dr; local $L labels ignored), optionally one function
objdump -dr "$1" | awk -v want="$2" '/^[0-9a-f]+ <[^$].*>:$/{f=$2; gsub(/[<>:]/,"",f); next} /^\t+[0-9a-f]+: (DISP32|DIR32|dir32|disp32)/{ if(want==""||f==want){ print f" -> "$NF } }' | awk '!s[$0]++'
