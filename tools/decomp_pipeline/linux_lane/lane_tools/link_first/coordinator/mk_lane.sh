#!/bin/bash
# mk_lane.sh AGENT WORKTREE: a builder's lane: sparse worktree $S/WORKTREE (without pending (except pass 32, whose RESERVED.tsv gate step 9 reads), batches, wip; 1.8 GB), $S/lanes/AGENT.env, $S/lanes/AGENT, $S/keep/AGENT (its rescue folder, see save_keep.sh)
set -e
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; a=${1:?agent}; w=${2:?worktree name}; cd /home/user/FableDecomp; mkdir -p $S/lanes/$a $S/keep/$a
[ -d $S/$w ] || { git worktree add -q --no-checkout --detach $S/$w HEAD; git -C $S/$w sparse-checkout set --no-cone '/*' '!/rebuild/candidates/manual/pending/' '/rebuild/candidates/manual/pending/2026-12-10_codex_pass32/' '!/rebuild/candidates/manual/batches/' '!/rebuild/candidates/manual/wip/'; git -C $S/$w checkout -q; }
cat > $S/lanes/$a.env <<X
# source this, never through a pipe
source $S/wine/env.sh
export W=$S/$w FABLE_ROOT=$S/$w FABLE_REPO=$S/$w GEN4_WT=$S/$w LANDVERIFY_WORK=$S/lanes/$a/lv CENSUS_CACHE=$S/census/cache CENSUS_OVERRIDE=$S/census/ovr.json PYTHONDONTWRITEBYTECODE=1
export L=$S/lanes/$a KEEP=$S/keep/$a KITS=$S/codex_review/kits; mkdir -p \$L \$KEEP \$LANDVERIFY_WORK; cd \$W
X
echo "lane $a: $S/lanes/$a.env, worktree $S/$w"
