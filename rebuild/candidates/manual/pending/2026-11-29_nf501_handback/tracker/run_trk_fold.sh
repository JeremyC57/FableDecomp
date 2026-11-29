#!/usr/bin/env bash
# fold dry run: overlay work/ovl_fold/rebuild/oracles/fold_list.tsv = tracker/fold_list.tsv, then tracker/ns501_fold.py; compare with work/trk_pre
: ${S:?}; W=$S/w22/agentNF501; export PYTHONDONTWRITEBYTECODE=1
mkdir -p $W/work/ovl_fold/rebuild/oracles $W/work/trk_fold; cp $W/tracker/fold_list.tsv $W/work/ovl_fold/rebuild/oracles/fold_list.tsv
timeout 1800 env NS_ROOT=/home/user/FableDecomp NS_OVERLAY=$W/work/ovl_fold python3 $W/tracker/ns501_fold.py --out $W/work/trk_fold --dump-rec $W/work/trk_fold/rec.json > $W/work/trk_fold/log 2>&1
python3 $W/tracker/trkcmp.py $W/work/trk_pre/rec.json $W/work/trk_fold/rec.json > $W/work/trkcmp_fold.txt; echo done > $W/work/trk_fold/done
