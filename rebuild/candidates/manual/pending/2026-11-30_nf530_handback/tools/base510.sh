#!/usr/bin/env bash
# base510.sh: NF510 (base509 copy) tracker preamble (queue1_507's): sandbox oracle refresh, git-free tracker copy (mkns502 -> ns510.py), base run
# (work/trk_base0/rec.json). Tracker job: never beside a compile. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF530; cd $W; export S PYTHONDONTWRITEBYTECODE=1; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
python3 $CLEAN $W $W/work/rsroot/rebuild/oracles $W/work/trk/rebuild/oracles > work/refresh.log 2>&1
bash tools/setup489.sh >> work/refresh.log 2>&1
python3 tracker/mkns502.py tracker/ns511.py >> work/refresh.log 2>&1
python3 $CLEAN $W $W/work/trk_base0 > /dev/null 2>&1; bash tracker/run_trk.sh base0 "" $W/tracker/ns511.py
echo done > work/base510.done
