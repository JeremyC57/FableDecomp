#!/usr/bin/env bash
# dismn.sh <obj> <symbol>: the symbol's disassembly, mnemonics + operands only (no addresses, no bytes), relocation lines dropped.
objdump -d -M intel --no-show-raw-insn "$1" | awk -v s="<$2>:" 'index($0,s){f=1;next} f&&/^[0-9a-f]+ </{f=0} f' | sed -E 's/^ *[0-9a-f]+:\t//' | grep -v '^\s*$'
