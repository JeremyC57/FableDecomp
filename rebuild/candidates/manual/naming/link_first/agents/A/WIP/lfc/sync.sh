#!/bin/bash
# sync.sh : FullDecomp first, then C's branch, then push
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/wt_coord || exit 1
# (2026-12-30) a merge blocked by index.lock leaves MERGE_HEAD and nothing else; a later commit would then be an empty merge: abort it, the loop tries again
unfin() { git rev-parse -q --verify MERGE_HEAD >/dev/null || return 1; [ -z "$(git diff --name-only --diff-filter=U)" ] || { echo "CONFLICT: resolve by hand"; exit 2; }; git merge --abort; sleep 2; }
for i in 1 2 3; do git fetch -q; git merge -q --no-edit origin/FullDecomp || { unfin && continue; exit 2; }; bash tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/merge_c.sh >$S/mc.log 2>&1 || { grep -m1 -E "REFUSED|CONFLICT|rror" $S/mc.log; unfin && continue; }; git push -q origin HEAD:FullDecomp && break; done
git status -sb | head -2; echo "C ahead: $(git log HEAD..origin/FullDecomp-C --oneline | wc -l), ours ahead: $(git log origin/FullDecomp..HEAD --oneline | wc -l)"
