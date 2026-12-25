#!/bin/bash
# sdq.sh KIT...: compile what is missing in qk/KIT/c, then clash.py and sd6b.py for each kit, under the trial lock kit by kit
export S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4
source $L/e.sh; cd $S/wt_coord; export FABLE_ROOT=$S/wt_coord FABLE_EXE
for K in "$@"; do
 M=$(for a in $(cat $L/in/$K/rows.txt); do [ -f $L/in/$K/src/$a.cpp ] && { [ $L/qk/$K/c/$a.n.obj -nt $L/in/$K/src/$a.cpp ] || echo $a; }; done)
 [ -n "$M" ] && { echo "== $K compile" $M; bash $L/r/qkw.sh $K $M | cut -c1-260; }
 echo "== $K clash"; flock $S/lanes/trial.lock nice -n 19 python3 $L/r/clash.py $K 2>&1 | tail -25 | cut -c1-260
 flock $S/lanes/trial.lock nice -n 19 python3 $L/r/sd6b.py $K 2>&1
done
echo SDQDONE
