#!/bin/bash
# sigrun.sh FOLDER KIT : on a clean tree at origin/FullDecomp: edit, pin, trial (HEAD objects are reused), names, KIT tables and the name checks. The edits stay in the worktree. Last line SIGDONE
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED4.env; cd $W; D=$KEEP/$1
[ -z "$(git status --short -uno)" ] || { echo "tree not clean"; exit 1; }
python3 $D/edit.py . $3 || exit 1; bash $L/tools/pin.sh $1 2>&1 | tail -3
echo "## trial"; bash $L/tools/trial.sh $1 $2 2>&1 | grep -v Traceback | head -60
echo "## tests"; bash $L/tools/rowtest.sh $(cat $D/rows.txt) | grep -vE " (MATCH|RELOCATION_MATCH) +PASS| WARN " ; grep -cE "^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH) +PASS" $L/rowtest/out.txt
echo "## names"; python3 $L/tools/bycode.py $D $L/hobj_$2 --leaf > $L/bycode_$2.log 2>&1; grep -vE "^leaf|^OWN" $L/bycode_$2.log | cut -c1-260; python3 $L/tools/mksig.py $D $2 $L/bycode_$2.log
echo "## checks"; python3 $S/lfc/pdb_sig_check.py $D/HAND.tsv | cut -c1-230; python3 $L/tools/modck.py $D | tail -12 | cut -c1-230; python3 $L/tools/selfck.py $D | tail -8 | cut -c1-230; python3 $L/tools/testnames.py $D | tail -12 | cut -c1-200; bash $L/tools/localmodels.sh 2>&1 | tail -8 | cut -c1-200
echo "## landed objects outside that define a new own name"; bash $L/tools/newdef.sh $1 $2 | cut -c1-230
echo SIGDONE
