#!/bin/bash
# taken_ok.sh C_ONE_03 [OKFILE]: t/taken.py unchanged; goes on when it passes, or when its STOP lines are exactly the one line of TAKEN_OK.txt that main accepted for this kit (swarm/yes/C_ONE_03.txt, 30 Dec 00:11)
[ "$1" = C_ONE_03 ] || exit 1; F=${2:-/tmp/claude-0/s/912842151751/scratchpad/swarm/kitwork/C_ONE_03/TAKEN_OK.txt}
o=$(python3 $L/t/taken.py $1 2>&1); r=$?; echo "$o"; [ $r = 0 ] && exit 0
[ $r = 1 ] && [ "$(wc -l < $F)" = 1 ] && grep -q '^# .* 1 stop$' <<< "$o" && [ "$(grep '^STOP' <<< "$o" | LC_ALL=C sort)" = "$(LC_ALL=C sort $F)" ] && { echo "TAKEN_OK: the one line that main accepted"; exit 0; }
echo "TAKEN: not the accepted lines"; exit 1
