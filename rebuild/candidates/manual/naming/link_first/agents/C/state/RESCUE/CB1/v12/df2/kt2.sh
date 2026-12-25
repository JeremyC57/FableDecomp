source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=C_DISKFILE_2; F=$L/v12/df2; cd $W
while ! grep -q KTEND $F/kt.out; do sleep 5; done
python3 $L/t/gone1.py $N $L/v12/$N.lst; bash $L/t/kitname.sh $N $L/v12/$N.lst; cat $L/$N.usedcopies.trial.log | cut -c1-300
S=$S python3 $S/research/access.py $N $L/v12/kt/obj/$N; python3 $L/t/selscan.py $N $L/v12/$N.lst $F/obj; flock $S/lanes/trial.lock nice -n 19 python3 $L/t/trial6b.py $N $L/v12/$N.lst $F/src $F/obj; echo KT2END
