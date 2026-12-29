S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; while ! grep -q "SZRUN A_SIZE_4 done" $S/oc/szrun.log || pgrep -f "oc/szrun.sh" >/dev/null; do sleep 5; done
[ -d $S/codex_review/kits/A_SIZE_3 ] && mv $S/codex_review/kits/A_SIZE_3 $S/oc/A_SIZE_3_first; bash $S/oc/szrun.sh A_SIZE_3 >> $S/oc/szrun.log 2>&1
