#!/usr/bin/env bash
# dis.sh <hexaddr> <len>: retail disassembly to stdout (viewing only; never written to hand-back files)
S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad
a=$((16#$1)); objdump -d -M intel --no-show-raw-insn --start-address=$a --stop-address=$((a+$2)) "$S/dl/game/Fable The Lost Chapters/Fable.exe" | tail -n +8
