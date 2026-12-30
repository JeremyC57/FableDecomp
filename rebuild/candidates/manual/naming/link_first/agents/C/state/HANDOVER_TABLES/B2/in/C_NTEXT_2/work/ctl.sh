# ctl.sh [ROW..]: the controls of all own tests, the lock given back between groups; log ctl.log, end word CTLDONE
S=SCRATCH; cd $S/lanes/CD2/nt2; . ./env.sh; : > ctl.log; R=${*:-$(ls tests | sed 's/.cpp//' | grep -F -f own.lst)}
echo $R | xargs -n 6 | while read l; do echo "== $l" >> ctl.log; flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19 timeout 900 python3 ctl2.py $l </dev/null >> ctl.log 2>&1; sleep 2; done; echo CTLDONE >> ctl.log
