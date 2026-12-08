#!/bin/bash
# tr.sh <src> <tag> <func-substr> [flags]: c2 budget+heuristic inline-decision trace (diagnostic only; account B's binl kit)
source /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentT1B13/t2/env.sh >/dev/null 2>&1; unset TMPDIR TMP
B=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentT1B13/binl; src=$(readlink -f $1); t=$2; f=$3; shift 3
export C2PRIO_RUNS=$B/runs FABLE_HDR_OVERLAY=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentT1B13/HEADERS FABLE_ROOT=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/wt_T1B2 PYTHONDONTWRITEBYTECODE=1
timeout 900 python3 $B/host.py $src $B/$t.json /D_USE_ANSI_CPP "$@" > $B/$t.out 2>&1; echo "rc $?" >> $B/$t.out
python3 $B/an.py $B/$t.json "$f" > $B/$t.txt 2>&1
