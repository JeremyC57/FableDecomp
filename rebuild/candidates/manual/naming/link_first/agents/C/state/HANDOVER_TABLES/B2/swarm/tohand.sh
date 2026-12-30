#!/bin/bash
# tohand.sh KIT SHA: copies a finished kit to B2/in for the coordinator (without _work, paths made neutral), commits and pushes
S=SCRATCH; K=${1:?}; cd /home/user/FableDecomp || exit 1; B=rebuild/candidates/manual/naming/link_first/agents/C/state/HANDOVER_TABLES/B2
[ "$(KITS=$S/codex_review/kits bash $S/lanes/CB1/t/stagesha.sh $K)" = "$2" ] || { echo "STOP sha"; exit 1; }
rm -rf $B/in/$K; cp -r $S/codex_review/kits/$K $B/in/; rm -rf $B/in/$K/_work; [ -f $S/swarm/state/$K.readaid.txt ] && cp $S/swarm/state/$K.readaid.txt $B/in/$K.readaid.txt
grep -rlE '/tmp/claud[e]' $B/in/$K* | xargs -r sed -i -E 's#/tmp/claud[e]-0/s/[0-9]{9,}/scratchpad#SCRATCH#g'; grep -rlE '/tmp/claud[e]|/s/[0-9]{9,}|rubi[k]s|session[_]0|drive[.]google' $B/in/$K* && { echo "STOP private text"; exit 1; }
[ "$(KITS=$PWD/$B/in bash $S/lanes/CB1/t/stagesha.sh $K)" = "$2" ] || { echo "STOP sha of the copy"; exit 1; }
bash $S/swarm/save.sh "docs: $K built, for reading"
