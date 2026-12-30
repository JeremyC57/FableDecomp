# k3.sh [ROW..]: error controls (mut2.py on the programs in rt/p; compiles nothing), one log per row in kk/ (written anew); k1.log is their sum
S=SCRATCH; L=$S/lanes/CD2; cd $L/n3
while [ ! -f rt/p/done ]; do sleep 5; done
for r in ${*:-$(ls tests | sed s/.cpp//)}; do nice -n 19 bash m.sh $r; done
for r in $(ls tests | sed s/.cpp//); do cat kk/$r.log; done > k1.log; echo K1DONE >> k1.log
