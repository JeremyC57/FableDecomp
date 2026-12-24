S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_HDRDECL_4
while [ ! -s $L/r/C_LODINFO_1/iproof.log ] || pgrep -f "inclproof.sh $L/r/" >/dev/null; do sleep 15; done
nice -n 10 bash $L/tools/iproof.sh $R/more.patch $R/iproof_vq engine/CCreatureAction_PlayerInteractionViewQuests.h > $R/iproof_vq.log 2>&1; echo DONE >> $R/iproof_vq.log
