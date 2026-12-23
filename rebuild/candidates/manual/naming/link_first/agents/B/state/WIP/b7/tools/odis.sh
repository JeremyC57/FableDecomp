#!/bin/bash
# odis.sh OBJ SYMBOL : disassemble one function of a COFF object (instructions only)
objdump -d -r -M intel --no-show-raw-insn "--disassemble=$2" "$1" | awk 'f;/^[0-9a-f]+ </{f=1}' | sed 's/^ *[0-9a-f]*:\t//'
