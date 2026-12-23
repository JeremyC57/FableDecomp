#!/bin/bash
# sd.sh KIT [n] [KDIR] : step 5 (B6's step5.sh, when KDIR is given), then gate step 6b alone, on the objects of proof.py (run that first), in $W with the kit laid over it; takes orphan.lock itself; $W is reset at the end
source /opt/fable_lane/p9_b4.env; K=$1; N=$S/codex_review/kits/$K; O=$S/p9_b4/pf/$K; D=$O/sdo; rm -rf $D; mkdir -p $D/lv $D/own_head
for a in $(cat $N/rows.txt); do L=$D/lv/${a:0:2}/${a:2:2}/$a; mkdir -p $L; cp $O/o/$a.n.obj $L/$a.obj; cp $O/o/$a.h.obj $D/own_head/$a.obj; done
cd $W; export FABLE_ROOT=$W; [ -z "$(git status --short | head -1)" ] || { echo "W not clean"; exit 3; }
cp -r $N/stage/rebuild/. $W/rebuild/
if [ -n "$3" ]; then bash $S/p9_b6/tools/step5.sh $S/p9_b4.env $3 $K > $D/step5.log 2>&1; tail -12 $D/step5.log | cut -c1-400; sed -e "s#$S/#\$S/#g" $D/step5.log > $N/logs/step5.log; fi
python3 $S/p9_b4/k_le/tabs.py $N
CENSUS_CACHE=$S/census/cache flock /opt/fable_lane/orphan.lock nice -n 10 python3 $LT/coordinator/kit/strongdef_check.py $N $D $(cat $N/rows.txt) > $D/sd.log 2>&1; echo "rc=$?"; tail -${2:-12} $D/sd.log | cut -c1-400
sed -e "s#$W#\$W#g" -e "s#$S/#\$S/#g" $D/sd.log > $N/logs/strongdef.log
git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming; echo SD_DONE
