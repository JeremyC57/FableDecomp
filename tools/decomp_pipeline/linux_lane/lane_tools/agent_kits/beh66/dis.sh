#!/bin/bash
# dis.sh <hexaddr> <len>: retail disassembly, compact
objdump -d -M intel --no-show-raw-insn --start-address=0x$1 --stop-address=$(printf '0x%x' $((0x$1+$2))) "$FABLE_EXE" | tail -n +8 | sed 's/^ *//'
