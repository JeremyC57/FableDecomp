#!/bin/bash
# evid.sh <run> <addr> <len>...: retail disassembly (address + mnemonic only) -> <run>/evidence/retail_<addr>.dis
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; shift; mkdir -p $R/evidence
while [ $# -ge 2 ]; do a=$1; n=$2; shift 2
objdump -d -M intel --no-show-raw-insn --start-address=0x$a --stop-address=$(printf '0x%x' $((0x$a+n))) "$FABLE_EXE" | grep -E '^ +[0-9a-f]+:' | sed 's/^ *//' > $R/evidence/retail_$a.dis; done
