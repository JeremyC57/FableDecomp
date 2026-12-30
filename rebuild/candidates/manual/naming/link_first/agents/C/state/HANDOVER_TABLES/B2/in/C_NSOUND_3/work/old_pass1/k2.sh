# k2.sh [ROW..]: error controls (mut2.py), one log per row in kk/, the lock given back after each eight rows; k1.log is their sum
S=SCRATCH; L=$S/lanes/CD2; cd $L/n3; Q="flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19"; R="${*:-$(ls tests | sed s/.cpp//)}"
echo $R | xargs -n 8 | while read -r a; do $Q bash m.sh $a </dev/null; done; for r in $(ls tests | sed s/.cpp//); do cat kk/$r.log; done > k1.log; echo K1DONE >> k1.log
