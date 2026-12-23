#!/bin/bash
# start.sh KDIR KIT [args]
K=$(readlink -f $1); set -- $K "${@:2}"; B=LANEROOT/p9_b7; pgrep -f "tools2/full.sh|orph.sh LANEROOT/p9_b7/" >/dev/null && { echo "a build runs"; exit 1; }
if [ -s $K/KIT.tsv ]; then W=$(bash -c "source $B/env2; echo \$W"); python3 LANEROOT/sr/kitlists.py $W $K/HAND.tsv $K/KIT.tsv > $K/kitlists.out; r=$?; grep -E "^(FORMAT|PAIR|EH|LOOK|kitlists)" $K/kitlists.out | cut -c1-200 | tail -6; [ $r != 1 ] || { echo "not started: lists"; exit 1; }; fi
(setsid nohup env -u STAY -u PAIRS -u FABLE_ROOT bash $B/tools2/full.sh "$@" > $K/full.out 2>&1 < /dev/null &); echo started
