S=SCRATCH; cd $S/lanes/CB3/nc6/tst; rm -f post.done ctl.raw reach.tsv garb.tsv ctlf.log why.out
ls tests | grep -v 005c9a95 | cut -c1-8 | xargs -n 6 | while read g; do bash $S/swarm/trial.sh bash env.sh python3 ctl.py $g < /dev/null; done > ctl.raw 2>&1
grep " size \| ERROR" ctl.raw > ctl.log
bash $S/swarm/trial.sh bash env.sh python3 ctlf.py > ctlf.out 2>&1
bash $S/swarm/trial.sh bash env.sh python3 reach.py > reach.log 2>&1
bash $S/swarm/trial.sh bash env.sh python3 garb.py > garb.log 2>&1
bash env.sh python3 why.py > why.out 2> why.err
echo ALL3 > post.done
