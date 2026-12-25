source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/pk1
for a in $(cat $D/all.lst); do [ $D/obj/$a.obj -nt $D/src/$a.cpp ] || ERR=3 bash $D/comp.sh $a | grep -v "ok \["; python3 $D/own.py $a | cut -c1-260; bash $D/vt.sh $a | grep -v "OK notes" | head -9; done; echo ALLEND
