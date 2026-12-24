#!/bin/bash
# cleanw.sh KIT: W back to its commit after a full gate
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; cd ${W:?} || exit 1
git checkout -q -- .; rm -f ghidra_out/labels_kits_${N}_*.tsv; rm -rf "$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$N"; git checkout -q -- . ; git status --porcelain | head
