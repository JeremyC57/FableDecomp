# controls: ctlx.py row by row for the rows whose test links the row's object (the trial lock is given back after every four rows) -> ctl.log; then ctls.py for the 8 rows whose test compiles the source -> ctls.log
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh >/dev/null; export S=SCRATCH L=SCRATCH/lanes/CD2 FABLE_EXE; cd $L/x24; : > ctl.log
grep -L 'The source of the row is compiled here' tests/*.cpp | sed 's#tests/##; s#.cpp##' | grep -v ^00f3 | xargs -n 60 > ctl.lst; grep -L 'The source of the row is compiled here' tests/*.cpp | sed 's#tests/##; s#.cpp##' | grep ^00f3 | xargs -n 2 >> ctl.lst
while read l; do flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19 env NPL=12 python3 ctlx.py $l </dev/null >> ctl.log 2>&1; sleep 1; done < ctl.lst; echo CTLDONE >> ctl.log
flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19 python3 ctls.py </dev/null > ctls.log 2>&1; echo CTLSALLDONE >> ctls.log
