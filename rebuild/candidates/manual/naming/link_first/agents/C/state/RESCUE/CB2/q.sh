#!/bin/bash
# q.sh : builds the kits of $L/queue.txt one after the other (one line: KIT ROWS REN PAIRS PATCH [PKD], names relative to $L). The next line is always the first of the file; edit the file to change the order.
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2
while :; do
  l=$(flock $L/queue.lock bash -c "head -1 $L/queue.txt; sed -i 1d $L/queue.txt"); [ -n "$l" ] || { sleep 20; continue; }
  set -- $l; K=$1; [ "$K" = STOP ] || [ "$K" = STOP2 ] && { echo "queue stopped $(date +%T)" >> $L/q.log; exit; }
  shift; echo "$(date +%T) $K" >> $L/q.log
  if [ "$K" = PRE6 ]; then nice -n 5 bash $L/tools/p6now.sh $1 > /dev/null 2>&1 < /dev/null; continue; fi   # an installed, built kit again on the current head
  if [ "$K" = P5 ]; then nice -n 5 bash $L/tools/p5now.sh $* > /dev/null 2>&1 < /dev/null; continue; fi
  if [ "$K" = GO ]; then nice -n 5 bash $L/tools/go.sh $1 $2 build > $L/r/$1/go.out 2>&1 < /dev/null; continue; fi
  if [ "$K" = TRY ]; then nice -n 12 flock $L/heavy.lock bash $L/tools/try.sh $1 $L/$2 > $L/try_$1.out 2>&1; echo "PASSED TRY $1" >> $L/q.out; continue; fi
  CB2_ENV=$L/e.sh bash $L/tools/bk.sh $K $(for x in "$@"; do echo $L/$x; done) > $L/bk_$K.out 2>&1 < /dev/null
done
