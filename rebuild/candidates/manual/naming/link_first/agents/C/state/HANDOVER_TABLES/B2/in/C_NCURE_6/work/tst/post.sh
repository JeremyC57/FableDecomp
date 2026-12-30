S=SCRATCH; cd $S/lanes/CB3/nc6/tst; rm -f post.done
until grep -q END ctl_c.log; do sleep 3; done
python3 - <<'P'
d={l[:8]:l for l in open('ctl.log')}
for l in open('ctl_c.log'):
    if ' size ' in l:d[l[:8]]=l
open('ctl.log','w').write(''.join(d[k] for k in sorted(d)))
P
rm -f reach.tsv garb.tsv ctlf.log
bash $S/swarm/trial.sh bash env.sh python3 ctlf.py > ctlf.out 2>&1
bash $S/swarm/trial.sh bash env.sh python3 reach.py > reach.log 2>&1
bash $S/swarm/trial.sh bash env.sh python3 garb.py > garb.log 2>&1
bash env.sh python3 why.py > why.out 2> why.err
echo ALL3 > post.done
