#!/bin/bash
# afterpre.sh KIT: the checks before a sha that the pre-check does not make: ready.sh, stagecheck, local_models, catmod, hdreq, stage against FILES.tsv
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; K=$KITS/$N; cd $W
echo "== ready"; bash $L/v12/one03/t/ready.sh $N 2>&1 | cut -c1-300
echo "== stagecheck"; S=$S bash $S/research/stagecheck.sh $N 1 2>&1 | tail -3 | cut -c1-300
echo "== local_models"; python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py $K 2>&1 | grep "STOP\|REVIEW\|new models" | cut -c1-300
echo "== catmod"; python3 $S/research/catmod.py $N 2>&1 | tail -3 | cut -c1-300
echo "== hdreq"; nice -n 12 python3 $S/research/hdreq.py $N 2>&1 | grep "HDREQ\|rc" | cut -c1-300
echo "== stage v FILES"; diff <(cd $K/stage && find . -type f | sed 's#^\./##' | sort) <(awk -F'\t' 'NR>1 && $1!="delete"' $K/FILES.tsv | tr '\t' '\n' | grep "^rebuild/\|^ghidra_out/\|^docs/" | sort -u) | head -5
echo AFTERPRE_END
