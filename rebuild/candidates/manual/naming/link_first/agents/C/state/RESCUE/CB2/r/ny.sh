S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=C_NYMPH_1; X=$S/codex_review/kits/$K; O=$L/tmp/ny
KEEP=1 bash $S/research/stagecheck.sh $K 9 | tail -3; cp $S/research/gs/stage_$K/*.obj $O/a/
for h in IntoLimbo OutOfLimbo; do for p in $X/stage/rebuild/include/engine $L/r/$K/inc/engine; do sed -i '4s/, 81 slots\./, 82 slots./' $p/CCreatureAction_NymphTeleport$h.h; grep -c "82 slots" $p/CCreatureAction_NymphTeleport$h.h; done; done
KEEP=1 bash $S/research/stagecheck.sh $K 9 | tail -3; cp $S/research/gs/stage_$K/*.obj $O/b/
for f in $O/a/*.obj; do echo "$(basename $f) $(python3 $S/research/objcmp.py $f $O/b/$(basename $f) | tr '\n' ' ')"; done; rm -rf "$S/research/gs/stage_C_NYMPH_1"
echo NY_DONE
