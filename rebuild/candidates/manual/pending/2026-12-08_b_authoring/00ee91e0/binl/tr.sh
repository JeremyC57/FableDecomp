#!/bin/bash
# tr.sh <src> <tag> [flags]: c2 budget+heuristic inline-decision trace (diagnostic, not a grade)
export S=/opt/fable_lane; source $S/wine/env.sh >/dev/null 2>&1; export S=/opt/fable_lane; unset TMPDIR TMP; cd /home/user/FableDecomp
W=/opt/fable_lane/w22/b1208/00ee91e0; B=$W/binl; src=$(readlink -f $1); t=$2; shift 2
mkdir -p $B/runs; export C2PRIO_RUNS=$B/runs FABLE_HDR_OVERLAY=$W/hdr PYTHONDONTWRITEBYTECODE=1
timeout 1500 python3 $B/host.py $src $B/$t.json "$@" > $B/$t.out 2>&1; echo "rc $?" >> $B/$t.out
python3 $B/an.py $B/$t.json 'Main@CGlobal_DebugCycleThroughSpeechScript' > $B/$t.txt 2>&1
