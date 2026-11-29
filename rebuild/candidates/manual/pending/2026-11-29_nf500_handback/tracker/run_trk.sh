#!/usr/bin/env bash
# run_trk.sh <tag> <tracker.py> [overlay]: git-free tracker run on the working tree (NS_ROOT = repo, read only), optional overlay dir
: ${S:?}; W=$S/w22/agentNF500; export PYTHONDONTWRITEBYTECODE=1
mkdir -p $W/work/trk_$1
timeout 1800 env NS_ROOT=/home/user/FableDecomp NS_OVERLAY=${3:-} python3 $2 --out $W/work/trk_$1 --dump-rec $W/work/trk_$1/rec.json > $W/work/trk_$1/log 2>&1
echo done > $W/work/trk_$1/done
