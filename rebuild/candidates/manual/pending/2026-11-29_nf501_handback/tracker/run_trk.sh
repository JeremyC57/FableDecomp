#!/usr/bin/env bash
# run_trk.sh <tag> [overlay]: git-free tracker run (tracker/ns501.py) on the working tree (NS_ROOT = repo, read only), optional overlay dir
: ${S:?}; W=$S/w22/agentNF501; export PYTHONDONTWRITEBYTECODE=1
mkdir -p $W/work/trk_$1
timeout 1800 env NS_ROOT=/home/user/FableDecomp NS_OVERLAY=${2:-} python3 $W/tracker/ns501.py --out $W/work/trk_$1 --dump-rec $W/work/trk_$1/rec.json > $W/work/trk_$1/log 2>&1
echo done > $W/work/trk_$1/done
