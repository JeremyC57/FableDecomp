#!/bin/bash
# part2.sh: the two lists of the landing gate, then the full build with 4 workers
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/LK2/chainenv.sh
export LP=$L/lp1 FABLE_ROOT=$L/root CENSUS; unset BUILD_ORDER
one() { local n=$1 w=$2; shift 2; "$@" python3 $T/probe/build_objs.py $w $S/warm/todo$n.txt; local rc=$?; date -u; echo "list $n rc $rc"; [ $rc = 0 ] || { echo "part2.sh FAILED at list $n"; exit 1; }
  for a in $(cat $S/warm/todo$n.txt); do [ -e $LP/obj/$a.obj ] || awk -F'\t' -v a=$a '$1 "" == a "" {print "no object: " $1 " " $2}' $LP/rows.tsv; done
  echo done > $S/warm/todo$n.done; echo "list $n done"; }
one 2 6 env
one 3 4 nice -n 5
echo "full build"; exec bash $L/snap10.sh 4 >> $L/snap2.log 2>&1
