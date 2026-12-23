#!/bin/bash
set -e
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; R=/home/user/FableDecomp; P=rebuild/candidates/manual/pending/2026-12-17_codex_plan5; A=rebuild/candidates/manual/pending/2026-12-18_autoport
bash $S/wait_idle.sh 2400 || exit 1
cd $R; git pull -q --ff-only origin FullDecomp; [ -z "$(git status --porcelain)" ] || { echo DIRTY; exit 1; }
for k in P3_DABFWD P1_DECL_BH_1 P1_DECL_UPM_1; do K=$S/codex_review/kits/$k; [ -z "$(find $K -size +400k)" ] || { echo BIG $k; exit 1; }; [ -z "$(find $K -type d -name _work)" ] || { echo WORK $k; exit 1; }; ! grep -rlq /tmp/claude $K/README.md $K/stage || { echo SCRATCH $k; exit 1; }; cp -r $K $A/; done
for v in 02 03 04; do for k in $S/codex_in/p6_$v/$P/CX*; do cp -r $k $P/; done; cp $S/codex_in/p6_$v/$P/STATUS.md $P/STATUS_PLAN6_$v.md; done
[ -z "$(find $P $A -size +400k)" ] || { echo BIG; exit 1; }
git add $P $A
git commit -q -m "land: Codex PLAN6 packages 02-04 (9 gated kits, 12 decisions-only folders) and kits P3_DABFWD, P1_DECL_BH_1, P1_DECL_UPM_1, all queued" -m "Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01BuaLu9xVTMM9F5GsEcYsw2"
git push -q origin FullDecomp; git log --oneline -1
git -C $S/wt_coord checkout -q --detach "$(git rev-parse HEAD)"
for k in P3_DABFWD P1_DECL_UPM_1 P1_DECL_BH_1; do QK_DIR=$A QK_TAG=ap QK_PLAN=PLAN6 python3 $S/queue_kit.py $k | tail -1; done
for k in CX_D8_PKCTRList_2 CX_D8_PKCTRIndexes_1 CX_D9_CASyncDecoder_1 CX_C8_AmbientCallbacks_1 CX_D8_PKCTRVisitors_1 CX_D9_DirectShowBase_3 CX_D9_AmbientLists_2 CX_D8_PKCTRListTransfers_1 CX_D8_PKCTRMorphable_1; do QK_DIR=$P QK_TAG=cx QK_PLAN="PLAN6 Codex" python3 $S/queue_kit.py $k | tail -1; done
echo INTAKE_DONE
