S=SCRATCH; N=$S/lanes/CB3/nc6; cd $N/tst; rm -f ctl.log
until grep -q VT3END $N/vtpre3.out; do sleep 3; done
ls tests | cut -c1-8 | xargs -n 6 | while read g; do bash $S/swarm/trial.sh bash env.sh python3 ctl.py $g >> ctl.log 2>&1 < /dev/null; done
echo CTLALLEND >> ctl.log
