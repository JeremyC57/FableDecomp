S=/opt/fable_lane; cd /home/user/FableDecomp; . $S/sr/gitsafe.sh; sync_main
N=$S/codex_review/kits/B_TREEITER_2; D=rebuild/candidates/manual/naming/link_first/agents/B/kits/B_TREEITER_2
diff -rq $N $D; diff -rq $N/stage $D/stage && echo stage-same; tail -2 $N/logs/land_check.log | cut -c1-200; cat $N/logs/GATED_AT.txt
grep -q KIT_B_TREEITER_2_GATES_PASS $N/logs/land_check.log || { echo "STOP no pass"; exit 1; }
cp -r $N/. $D/; git add -f $D; git status --short | head
git commit -qm "docs: B_TREEITER_2 gated again under its new name

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01DmCq73urckuRBBgX9jt4K1"; push_b; git log origin/FullDecomp-B --oneline -1; echo "dirty $(git status --short | wc -l)"
