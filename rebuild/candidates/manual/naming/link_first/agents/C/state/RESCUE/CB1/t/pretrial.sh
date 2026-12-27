#!/bin/bash
# pretrial.sh KIT LST: every check on trial objects before a build, one after the other under trial.lock (plain folders, W is not touched): ktree, new headers, ktrial, kchecks, gone1, kitname, access, selscan, trial6b
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; LST=${2:?}; T=$L/v12/kt; F=$T/tf_$N; cd $W
bash $L/t/ktree.sh $N 2>&1 | tail -n 1; if [ -f $L/k/$N/newhdr.txt ]; then set -- $(cat $L/k/$N/newhdr.txt); R=$1; shift; for h in "$@"; do mkdir -p $(dirname $T/$N/rebuild/include/$h); cp --remove-destination $R/$h $T/$N/rebuild/include/$h; done; fi
flock $S/lanes/trial.lock nice -n 19 python3 $L/t/ktrial.py $N $LST; nice -n 19 bash $L/t/kchecks.sh $N $LST; python3 $L/t/gone1.py $N $LST; bash $L/t/kitname.sh $N $LST
rm -rf "${T:?}/tf_${N:?}"; mkdir -p $F/src $F/obj; for a in $(cat $LST); do ln -s $(ls $T/$N/rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp) $F/src/$a.cpp; ln -s $T/obj/$N/$a.n.obj $F/obj/$a.obj; done
S=$S python3 $S/research/access.py $N $F/obj/ | cut -c1-220; flock $S/lanes/trial.lock nice -n 19 python3 $L/t/trial6b.py $N $LST $F/src $F/obj; python3 $L/t/selscan.py $N $LST $F/obj; rm -r "${T:?}/${N:?}"; python3 $L/t/destroyschk.py $N; python3 $L/t/descunw.py $N; python3 $L/t/onegain.py $N $(cat $L/k/$N/base.lst 2>/dev/null); [ -s $L/k/$N/base.lst ] && bash $L/t/basejoin.sh $N; echo "PRETRIAL END $N"
