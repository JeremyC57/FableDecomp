#!/bin/bash
S=/tmp/claude-0/s/912842151751/scratchpad
export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"
exec python3 -W ignore $S/research/callers.py "$@"
