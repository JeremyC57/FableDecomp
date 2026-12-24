#!/bin/bash
# thinof_kit.sh KITDIR [REV]: landed rows that include (Option S, also through another row) a row source that the kit replaces and that are not rows of the kit. REV default origin/FullDecomp. Reads only.
T=$(mktemp); (cat "$1/rows.txt" 2>/dev/null; find "$1/stage/rebuild/src/compiled" -name '*.cpp' | sed -E 's/.*_([0-9a-f]{8})\.cpp/\1/') | sort -u > $T
cd /home/user/FableDecomp && python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/thinof.py "${2:-origin/FullDecomp}" $T | sed "s#^[^ ]* #$(basename "$1") #"; rm -f -- "$T"
