# k1.sh [ROW..]: error controls, one log per row in kk/, the lock given back after each twelve rows; k1.log is their sum
S=SCRATCH; L=$S/lanes/CD2; cd $L/n3; mkdir -p kk; Q="flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19"; R="${*:-$(ls tests | sed s/.cpp//)}"
echo $R | xargs -n 12 | while read -r a; do $Q bash -c "cd $L/n3; for r in $a; do NPL=6 python3 objmut.py \$r > kk/\$r.log 2>&1; done" </dev/null; done; for r in $(ls tests | sed s/.cpp//); do cat kk/$r.log; done > k1.log; echo K1DONE >> k1.log
