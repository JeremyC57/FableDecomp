#!/bin/bash
# b2pull.sh : takes machine 2's results (files only) to cp/b2 and adds its new CURES / HEADERS lines to the shared lists
S=/tmp/claude-0/s/912842151751/scratchpad; cd $S/wt_coord; git fetch -q origin FullDecomp-B FullDecomp; P=rebuild/candidates/manual/naming/link_first/agents/C/state/HANDOVER_TABLES/B2/copies
git archive origin/FullDecomp-B $P | tar x -C $S/tmp1/cp/b2 --strip-components=11; cd $S/tmp1/cp
for n in CURES HEADERS; do [ -e b2/${n}_NEW.tsv ] && grep -vxFf out/$n.tsv b2/${n}_NEW.tsv > b2/.add; cat b2/.add >> out/$n.tsv; echo "$n +$(wc -l < b2/.add)"; done
for f in b2/*.jsonl; do echo "$(basename $f) $(wc -l < $f)"; done | tr '\n' ' '; ls b2/drafts | wc -l
