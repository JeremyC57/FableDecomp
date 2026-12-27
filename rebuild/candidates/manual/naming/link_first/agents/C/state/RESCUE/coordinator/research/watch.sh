#!/bin/bash
# watch.sh SEENFILE A_SHA B_SHA : waits for new messages to C, claims on C's rows and landings of C's kits
cd /home/user/FableDecomp; S=/tmp/claude-0/s/912842151751/scratchpad; L=docs/journal/2026-11/COORDINATION_LOG.md; X=$1
g(){ git show $1:$L 2>/dev/null | grep -E '^(A|B)->.*\bC\b|^All: |^## .* (A|B): .*->C|account C' ; }; t(){ python3 $S/research/taken.py origin/FullDecomp origin/FullDecomp-B; }; k(){ git show $1:rebuild/candidates/manual/naming/link_first/agents/C/SHIPPED.tsv 2>/dev/null | sed 's/^/SHIPPED /'; }
{ g $2; g $3; t; k $2; k HEAD; } | sort -u > $X.start
ALL=$S/log_seen_all.txt; [ -s $ALL ] || cp $X.start $ALL; cp $ALL $X   # 2026-12-27: one list of everything seen, so that an entry written between two watchers is reported (14:31 was missed)
while :; do git fetch -q origin FullDecomp FullDecomp-B 2>/dev/null; n=$( { g origin/FullDecomp; g origin/FullDecomp-B; t; k origin/FullDecomp; } | sort -u | grep -vxFf $X ); [ -n "$n" ] && { echo "$n" | cut -c1-2500; echo "$n" >> $ALL; exit 0; }; sleep 240; done
