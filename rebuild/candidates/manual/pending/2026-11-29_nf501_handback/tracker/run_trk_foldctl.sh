#!/usr/bin/env bash
# control: the fold tracker with NO fold list (no overlay) must equal the baseline tracker exactly
: ${S:?}; W=$S/w22/agentNF501; export PYTHONDONTWRITEBYTECODE=1; mkdir -p $W/work/trk_foldctl
timeout 1800 env NS_ROOT=/home/user/FableDecomp python3 $W/tracker/ns501_fold.py --out $W/work/trk_foldctl --dump-rec $W/work/trk_foldctl/rec.json > $W/work/trk_foldctl/log 2>&1
python3 $W/tracker/trkcmp.py $W/work/trk_pre/rec.json $W/work/trk_foldctl/rec.json > $W/work/trkcmp_foldctl.txt; echo done > $W/work/trk_foldctl/done
