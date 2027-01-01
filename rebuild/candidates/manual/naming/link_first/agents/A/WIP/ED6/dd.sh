#!/bin/bash
# dd.sh OBJ_OLD OBJ_NEW FUNCTION_SUBSTRING : diff of one function in two objects
f(){ llvm-objdump -d -r --no-show-raw-insn --no-leading-addr -M intel $1 | awk -v p="$2" '/^</{on=index($0,p)>0} on' | sed 's/<.*+0x/<+0x/' | cut -c1-120; }
diff <(f $1 "$3") <(f $2 "$3")
