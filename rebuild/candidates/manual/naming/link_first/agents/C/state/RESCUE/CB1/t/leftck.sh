#!/bin/bash
# leftck.sh KIT: the lines of $KITS/KIT/LEFT.tsv that are not named, whole line for whole line, in k/KIT/LEFT_OK.txt (lines that main agreed to). Exit 1 when there is one.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; F=${LEFTFILE:-$KITS/$N/LEFT.tsv}; O=$L/k/$N/LEFT_OK.txt
[ -f "$F" ] || { echo "no LEFT.tsv"; exit 1; }
r=$(tail -n +2 "$F" | grep . | { if [ -s "$O" ]; then grep -vxF -f <(grep . "$O"); else cat; fi; }); [ -z "$r" ] || { echo "$r" | cut -c1-300; exit 1; }
