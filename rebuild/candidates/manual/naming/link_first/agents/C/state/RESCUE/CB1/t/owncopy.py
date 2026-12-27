#!/usr/bin/env python3
"""owncopy.py KIT...: unwind rows of a kit whose test, with the kit applied, runs none of the kit's code (no include of a row file or of another test) while the parent is an edited row; main, 26 Dec: such a test holds a copy of the old function"""
import os,re,sys,subprocess,glob
L=os.environ['L'];T=os.environ['S']+'/wt_coord'
sh=lambda *a:subprocess.run(a,cwd=T,capture_output=True).stdout.decode('latin-1')
tests={p[-17:-9]:p for p in sh('git','ls-files','rebuild/tests').split() if p.endswith('_test.cpp')}
src={p[-12:-4]:p for p in sh('git','ls-files','rebuild/src/compiled').split()}
for k in sys.argv[1:]:
    P={}
    for b in open(f'{L}/k/{k}/base.lst').read().split()+[k] if os.path.exists(f'{L}/k/{k}/base.lst') else [k]:
        for q in re.split(r'(?m)^(?=diff --git )',open(f'{L}/k/{b}.patch',encoding='latin-1',newline='').read()):
            m=re.match(r'diff --git a/(\S+)',q)
            if m: P[m[1]]=(b,q)
    mine={m for m,(b,q) in P.items() if b==k}; ed={re.search(r'_([0-9a-f]{8})\.cpp$',f)[1] for f in mine if '/src/' in f}
    out=[]
    for a in open(f'{L}/pm/pt_{k}.lst').read().split():
        if a<'012' or a not in tests: continue
        h=sh('git','show','HEAD:'+src[a])[:4000]; m=re.search(r'parent @ 0x([0-9A-Fa-f]{8})',h); par=m[1].lower() if m else '?'
        f=tests[a]; t=sh('git','show','HEAD:'+f)
        if f in P: t='\n'.join(l[1:] for l in P[f][1].split('\n') if l[:1] in '+ ')
        if re.search(r'#\s*include "[^"]*(src/compiled|tests)/',t): continue
        if par in ed: out.append((a,par,len(t.split('\n'))))
    print(k,'tests with a copy of their own',len(out)); [print('  ',*o) for o in out]
