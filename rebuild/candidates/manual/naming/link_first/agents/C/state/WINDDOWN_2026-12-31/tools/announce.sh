#!/bin/bash
# announce.sh KIT ["1. extra text for A"] : compares the file count in git with the disk, writes the READY entry to A and pushes. Run after store.sh ended with a commit.
S=/tmp/claude-0/s/912842151751/scratchpad; K=$1; cd $S/wt_coord || exit 1
P=rebuild/candidates/manual/naming/link_first/agents/C/kits/$K; g=$(git ls-tree -r --name-only HEAD $P | wc -l); [ "$g" -gt 0 ] || { echo "STOP: $K not in git"; exit 1; }
sha=$(grep -oE '^rc 0 stage [0-9a-f]{40}' $S/research/rd_$K/exe.out | tail -1 | cut -d' ' -f4); now=$(KITS=$S/codex_review/kits bash $S/lanes/CB1/t/stagesha.sh $K | head -1); [ -n "$sha" ] && [ "$sha" = "$now" ] || { echo "STOP: sha $sha $now"; exit 1; }
r=$(awk -F'\t' -v k=$K '$1==k{x=$4} END{print x}' $S/swarm/READY.tsv); gt=$(grep -ohE 'PASS[A-Z]* on [0-9a-f]{10}|full gate passed on FullDecomp-C [0-9a-f]{10}|FULL END[^0-9a-f]*[0-9a-f]{10}' $S/codex_review/kits/$K/README.md | tail -1 | grep -oE '[0-9a-f]{10}$'); [ -n "$gt" ] || gt=$(head -1 $S/codex_review/kits/$K/logs/GATED_AT.txt 2>/dev/null | cut -c1-10); c=$(git log -1 --format=%h -- $P); T=$(date -u +%H:%M)
{ echo; echo "## $(date -u +%F) $T UTC C: $K is stored for the queue (C->A)"; echo "READY KIT $K ($r rows, stage $sha, $(tail -1 $S/codex_review/kits/$K/logs/land_check.log | grep -q BUILDER_PASS && echo 'builder check LAND_BUILDER=1' || echo 'full gate') at $gt, stored $c, $g files)"; [ -n "$2" ] && printf "%s\n" "${@:2}"; } >> docs/journal/2026-11/COORDINATION_LOG.md
[ -n "$gt" ] && [ -n "$r" ] || { echo "STOP: no gate commit in the README or no line in READY.tsv"; git checkout docs/journal; exit 1; }
git add docs/journal; bash $S/research/cpush.sh "docs: C hands over $K" 2>&1 | tail -1; tail -5 docs/journal/2026-11/COORDINATION_LOG.md
# the stage beside rd_KIT, so that landed.sh knows the kit as ours (29 Dec 13:13)
[ -d $S/research/rd_$K/stage ] || cp -r $S/codex_review/kits/$K/stage $S/research/rd_$K/stage
