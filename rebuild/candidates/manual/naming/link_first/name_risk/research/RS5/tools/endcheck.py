"""endcheck.py: applies ready patches to a copy, compiles the result and compares the row's own function with retail (end to end)"""
import sys; sys.argv=['x']
from ccrow import *
import subprocess,random,time,proof
random.seed(11); P=sorted(os.listdir(ME+'/patches')); random.shuffle(P)
RN={l.split('\t')[5]:l.split('\t')[4] for l in open(ME+'/EDITS.tsv').read().split('\n')[1:] if l and l.split('\t')[9].endswith('shared.diff')}
t0=time.time(); c=collections.Counter()
for p in P:
    if time.time()-t0>int(os.environ.get("LIM","100")): break
    a=p[:8]; f=ME+'/work/final_%s.cpp'%a
    open(f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(open(src[a],encoding='utf-8',errors='surrogateescape',newline='').read())
    r=subprocess.run(['patch','-s','-f',f,ME+'/patches/'+p],capture_output=True,text=True)
    t=open(f,encoding='utf-8',errors='surrogateescape').read(); os.unlink(f)
    o,e=compile(a,t,'final')
    if not o: c['not compiled '+str(e)[:40]]+=1; print(a,p,e[:1]); continue
    nm=RN.get(a,selfn[a]); v=proof.check(a,o,nm); c[v[:14]]+=1
    if v!='equal': print(p,nm[:80],v[:160])
print(c)
