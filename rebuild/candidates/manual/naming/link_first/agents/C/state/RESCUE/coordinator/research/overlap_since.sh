#!/bin/bash
# overlap_since.sh BASE : files changed in rebuild/{src,include,tests} since BASE that a kit not yet shipped also stages
cd /home/user/FableDecomp; S=/tmp/claude-0/s/912842151751/scratchpad; git diff --name-only $1 HEAD -- rebuild/src rebuild/include rebuild/tests | sort > $S/research/chg_s.txt; echo "changed files: $(wc -l < $S/research/chg_s.txt)"
for k in $S/codex_review/kits/*/; do n=$(basename $k); [ -d rebuild/candidates/manual/naming/link_first/agents/C/kits/$n ] && continue; [ -d $k/stage ] || continue; c=$( (cd $k/stage && find rebuild -type f) | sort | comm -12 - $S/research/chg_s.txt | tr '\n' ' '); [ -n "$c" ] && echo "OVERLAP $n: $c"; done; true
