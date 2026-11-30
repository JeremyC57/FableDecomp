#!/usr/bin/env bash
# base512.sh: NF515 (base510 copy, ns512.py) tracker preamble (queue1_507's): sandbox oracle refresh, git-free tracker copy (mkns502 -> ns510.py), base run
# (work/trk_base0/rec.json). Tracker job: never beside a compile. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF523; cd $W; export S PYTHONDONTWRITEBYTECODE=1; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
python3 $CLEAN $W $W/work/rsroot/rebuild/oracles $W/work/trk/rebuild/oracles > work/refresh.log 2>&1
bash tools/setup489.sh >> work/refresh.log 2>&1
python3 tracker/mkns502.py tracker/ns512.py >> work/refresh.log 2>&1
python3 $CLEAN $W $W/work/trk_base0 > /dev/null 2>&1; bash tracker/run_trk.sh base0 "" $W/tracker/ns512.py
echo done > work/base512.done
