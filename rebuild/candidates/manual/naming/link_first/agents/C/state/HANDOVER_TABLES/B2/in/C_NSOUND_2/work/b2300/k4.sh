# k4.sh: error controls of the two new rows as in k1.log (up to six places), and of 00c47f10 with its better test. End word K4DONE
S=SCRATCH; cd $S/lanes/CD2/n2; H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"
until grep -q '^== joined' r9.log; do sleep 10; done
$H $K env NPL=6 python3 objmut.py 00c4bb00 00c4be80 > k4.log 2>&1 </dev/null; cat k4.log >> k1.log; $H $K env NPL=12 python3 objmut.py 00c47f10 > k5.log 2>&1 </dev/null; echo K4DONE >> k5.log
