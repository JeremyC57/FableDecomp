#!/bin/bash
# save.sh "subject": copies the swarm's rules, plan and state files (paths made neutral) to B2/swarm, commits and pushes
S=SCRATCH; R=/home/user/FableDecomp; B=$R/rebuild/candidates/manual/naming/link_first/agents/C/state/HANDOVER_TABLES/B2; mkdir -p $B/swarm/state
cp $S/swarm/{RULES.md,PLAN_FINAL.md,PLAN_FINAL.tsv,DEPS.md,MACHINE.md,TIMES.md,moveheads.sh} $B/swarm/; cp $S/swarm/{mkargs.py,args_all.json,args_prep.json,show.py,wake.sh} $B/swarm/; cp $S/swarm/kits2.js $B/swarm/kits_workflow.txt; cp $S/swarm/prep_run.js $B/swarm/prep_workflow.txt; cp $S/swarm/aftergate.sh $S/swarm/args_build.json $B/swarm/; cp $S/swarm/build_run.js $B/swarm/build_workflow.txt; cp $S/swarm/localdefs.py $B/swarm/; cp $S/swarm/OVERLAPS.tsv $B/swarm/; cp $S/lanes/CB3/{HOWTO_D1,STATE_KITS_D1}.md $S/lanes/CD2/{HOWTO_D4,STATE_KITS_D4}.md $B/swarm/
cp $S/swarm/copiesonly.py $B/swarm/; mkdir -p $B/swarm/copiesonly_test; cp $S/swarm/retail/n1.tsv $B/swarm/C_NSOUND_1.retail.tsv; cp $S/swarm/copiesonly_test/{plant.py,run.sh,result.txt} $B/swarm/copiesonly_test/
mkdir -p $B/swarm/yes; cp $S/swarm/yes/*.txt $B/swarm/yes/
for f in $S/swarm/state/*.md; do [ -f $f ] && cp $f $B/swarm/state/; done; [ -f $S/swarm/BUILT.tsv ] && cp $S/swarm/BUILT.tsv $B/swarm/
mkdir -p $B/swarm/orders; cp $S/swarm/orders/*.md $B/swarm/orders/
find $B/swarm -type f | xargs sed -i -E 's#/tmp/claud[e]-0/s/[0-9]{9,}/scratchpad#SCRATCH#g; s#/[0-9]{12}/#/NNN/#g'
cd $R; if grep -rlE '/tmp/claud[e]|/s/[0-9]{9,}|rubi[k]s|session[_]0|drive[.]google' $B/swarm $B/STATE.md; then echo "STOP private text"; exit 1; fi
git add $B; git diff --cached --quiet && { echo "nothing new"; exit 0; }
git commit -q -m "$1" -m "Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/SESSION"; git push -q -u origin FullDecomp-B && git log --oneline -1
