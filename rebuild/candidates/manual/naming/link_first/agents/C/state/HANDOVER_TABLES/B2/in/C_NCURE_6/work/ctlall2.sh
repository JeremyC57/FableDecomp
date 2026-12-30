S=SCRATCH; N=$S/lanes/CB3/nc6; cd $N/tst
until grep -q ALLDONE all2.log; do sleep 3; done
bash $S/swarm/trial.sh bash env.sh python3 all.py > all3.log 2>&1
rm -f ctl.log
ls tests | cut -c1-8 | xargs -n 8 | while read g; do bash $S/swarm/trial.sh bash env.sh python3 ctl.py $g >> ctl.log 2>&1 < /dev/null; done
echo CTLALLEND >> ctl.log
