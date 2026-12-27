#!/bin/bash
# patchfresh.sh KIT...: which files of k/KIT.patch have another text on origin/FullDecomp-C than the patch's own "before" blob (index line); files that a waiting kit of $KITS stages are printed as WAITS
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $W
for N in "$@"; do awk '/^diff --git/{f=substr($3,3)} /^index /{split($2,a,"\\.\\."); print f, a[1]}' $L/k/$N.patch | while read f b; do h=$(git rev-parse -q --verify ${BASEREF:-origin/FullDecomp-C}:$f 2>/dev/null || echo 0000000000); case "$h" in $b*) ;; *) [ "${b//0/}" = "" ] && [ "$h" = 0000000000 ] && continue; w=$(grep -l "^$f	" $KITS/*/FILES.tsv 2>/dev/null | sed 's/.*kits\///; s/\/FILES.tsv//' | tr '\n' ' '); echo "$N $f before=$b origin=${h:0:10} in: $w";; esac; done; echo "$N done"; done
