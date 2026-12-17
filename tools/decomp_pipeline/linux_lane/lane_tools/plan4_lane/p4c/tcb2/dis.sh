#!/bin/bash
# dis.sh OBJ SYM : disassembly of SYM
objdump -d -r --no-show-raw-insn -M intel "$1" | awk -v s="<$2>:" 'index($0,s){p=1;print;next} p&&/^[0-9a-f]+ <.*>:/{p=0} p'
