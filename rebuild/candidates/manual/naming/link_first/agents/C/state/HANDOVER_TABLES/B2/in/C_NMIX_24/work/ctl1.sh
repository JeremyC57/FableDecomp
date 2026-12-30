# ctl1.sh ROW..: ctlx.py under the locks -> ctl1.log
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh >/dev/null; export S=SCRATCH L=SCRATCH/lanes/CD2 FABLE_EXE; cd $L/x24
flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19 env NPL=12 python3 ctlx.py $* </dev/null > ctl1.log 2>&1
