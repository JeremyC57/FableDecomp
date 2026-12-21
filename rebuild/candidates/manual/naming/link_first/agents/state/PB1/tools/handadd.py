#!/usr/bin/env python3
"""handadd.py PASS.tsv : for each row (addr, cand, X, grade): leafdiff of HEAD obj (try/h_<a>) vs candidate obj (try/<cand>) ->
HAND_ADD lines owner old new target (target from the row's census cache at HEAD sha; '-' if none). Prints LEAF status per row to stderr."""
import sys, os, glob, hashlib, re, subprocess
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; D=S+'/p9_pb1'; W=S+'/wt_mc1'; C=S+'/census/cache'
for l in open(sys.argv[1]):
    a, cand, x, g = l.rstrip('\n').split('\t')
    row=glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp' % a)[0]
    sha=hashlib.sha1(open(row,'rb').read()).hexdigest(); cf='%s/%s.%s.tsv' % (C,a,sha)
    tg={}; old=None
    if os.path.exists(cf):
        for q in open(cf):
            p=q.rstrip('\n').split('\t')
            if p[0]=='#': old=p[-1]; continue
            if len(p)>=2: tg[p[0]]=p[-1]
    if not old: sys.stderr.write('%s NO_CACHE_SELF\n' % a); continue
    ho=D+'/try/h_%s/%s.obj' % (a,a); no=D+'/try/%s/%s.obj' % (os.path.basename(cand)[:-4], a)
    r=subprocess.run(['python3',D+'/tools/leafdiff.py',ho,no,old,x],capture_output=True,text=True).stdout
    st=' '.join(s for s in r.splitlines() if not s.startswith('PAIR'))
    pairs=[s.split('\t')[1:] for s in r.splitlines() if s.startswith('PAIR')]
    sys.stderr.write('%s %s pairs=%d cache=%s\n' % (a, st, len(pairs), 'y' if tg else 'n'))
    for o,n in pairs: print('\t'.join([a,o,n,tg.get(o,'-')]))
