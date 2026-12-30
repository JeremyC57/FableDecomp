#!/bin/bash
# builderrun.sh KIT LANE(CB3|CD2): the ONE check of a built kit before the hand-over (EXTRA_RULES "once per kit", extended 30 Dec 2026): pre-check (LAND_PRE=1) and LAND_BUILDER=1 of the
# head's unchanged land_check.sh, in the gate tree at origin/FullDecomp-C; logs into the kit (precheck.log, land_check.log); the objects stay as the lane's st4b_KIT. Last line BUILDERRUN KIT ok|STOP ..
S=SCRATCH; K=$1; X=$S/lanes/$2; [ -d "$X/st4b_$K" -o -d $X ] || exit 1; exec 9>$S/swarm/builderrun.lock; flock 9
q=$(bash $S/swarm/stubcheck.sh $K); echo "$q"; case "$q" in *"STUBS 0") ;; *) echo "BUILDERRUN $K STOP stub"; exit 1;; esac
while pgrep -f census/drv.py >/dev/null; do sleep 5; done
env -i HOME=$HOME PATH=$PATH K=$K X=$X bash <<'P'
source SCRATCH/lanes/GATE/cb.sh; cd $W || exit 1; end(){ git checkout -q -- .; git clean -fdq rebuild tools ghidra_out; echo "BUILDERRUN $K $1"; exit; }
git checkout -q -- .; git clean -fdq rebuild tools ghidra_out; git checkout -q --detach origin/FullDecomp-C; H=$(git rev-parse HEAD)
s=$(bash $L/tools/fresh.sh $K); echo "$s" | grep -q STALE && end "STOP $s"; o=$(bash $L/tools/ovl.sh $K); echo "$o" | tail -3; echo "$o" | grep -q OVERLAP_OK || end "STOP overlap"
sed -i -E "s/([Gg])ated at (GATEDSHA|[0-9a-f]{10})/\1ated at ${H:0:10}/" $KITS/$K/README.md; mkdir -p $KITS/$K/logs; echo $H > $KITS/$K/logs/GATED_AT.txt
D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K; OUT=$L/run_$K
one(){ git checkout -q -- .; git clean -fdq rebuild tools ghidra_out; rm -rf $D $OUT; mkdir -p $D; (cd $KITS/$K && tar cf - --exclude=./_work .) | tar xf - -C $D; env $1 nice -n 10 bash $D/land_check.sh $OUT > $L/$K.$2 2>&1; tail -1 $L/$K.$2; sed -E "s#/tmp/claud[e]-0/s/[0-9]+/scratchpad#\$S#g" $L/$K.$2 > $KITS/$K/logs/$2; }
one LAND_PRE=1 precheck.log; tail -1 $L/$K.precheck.log | grep -q PRECHECK_PASS || end "STOP pre-check"
one LAND_BUILDER=1 land_check.log; r=$(tail -1 $L/$K.land_check.log); rm -rf $X/st4b_$K; mkdir -p $X/keep_$K; cp $OUT/OUTSIDE_COPIES.txt $X/keep_$K/ 2>/dev/null; mv $OUT $X/st4b_$K
case "$r" in KIT_${K^^}_BUILDER_PASS*) [ "${r##* }" = "$(tail -n +2 $KITS/$K/FILES.tsv | cut -f1,2 | sha1sum | cut -c1-40)" ] && end ok || end "STOP fingerprint";; *) end "STOP builder run";; esac
P
