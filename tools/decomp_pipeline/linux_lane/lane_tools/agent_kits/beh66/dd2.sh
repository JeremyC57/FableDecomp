#!/bin/bash
# dd2.sh [n]: diff scratch/o.bin vs r.bin as disassembly (call/jump targets blanked), after rc.py
cd /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/scratch
for f in o r; do objdump -D -b binary -mi386 -M intel --no-show-raw-insn $f.bin | tail -n +8 | sed 's/^ *[0-9a-f]*:\s*//; s/^\(call\|j[a-z]*\) .*/\1/' > $f.s; done; diff o.s r.s | head -${1:-40}
