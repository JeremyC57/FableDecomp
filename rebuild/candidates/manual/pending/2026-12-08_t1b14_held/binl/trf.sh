#!/bin/bash
# trf.sh <src> <tag> <func-substr> [flags]: c2 inline-decision trace with force (BINLF_CFG env json: {"func":..,"force":[..],"sites":{..}}); obj -> $B/<tag>.obj
source /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentT1B14/t2/env.sh >/dev/null 2>&1; unset TMPDIR TMP
B=$A/binl; src=$(readlink -f $1); t=$2; f=$3; shift 3
[ -z "$(pgrep -x wineserver32)" ] && wine cmd /c exit </dev/null >/dev/null 2>&1
export C2PRIO_RUNS=$B/runs FABLE_HDR_OVERLAY=${OVL:-$A/HEADERS} FABLE_ROOT=$W PYTHONDONTWRITEBYTECODE=1 OBJ_OUT=$B/$t.obj
export BINLF_CFG="${BINLF_CFG:-{\}}"
timeout 1600 python3 $B/hostf.py $src $B/$t.json /D_USE_ANSI_CPP "$@" > $B/$t.out 2>&1; echo "rc $?" >> $B/$t.out
python3 $B/an.py $B/$t.json "$f" > $B/$t.txt 2>&1
