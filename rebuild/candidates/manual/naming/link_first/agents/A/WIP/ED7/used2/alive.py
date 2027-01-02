"""alive.py : ??_GCIsThingAlive in each unit of the list against Fable.exe 0x00CDF160, with the link's ~CIsThingAlive and with the object's own; -> alive.tsv"""
import os,sys; sys.path.insert(0,os.environ['KEEP']+'/used2'); from deep import *; import hashlib,collections,re
N='??_GCIsThingAlive@NScript@@UAEPAXI@Z'; D1='??1CIsThingAlive@NScript@@UAE@XZ'; o=DATA+0x100; rc=DATA+0x200; cases=[]
for fl in (0,1,3):
    for cnt in (None,1,2,5): cases.append(({o:W4(0x12c32f0,0x1238c8c,DATA+0x300,rc if cnt else 0)+b'\xAA'*64, rc:W4(cnt or 7,FN0,DATA+0x380,9)},[fl]))
home=[run(0xcdf160,{},m,a,o) for m,a in cases]; print('home',[h['log'] for h in home][:6],[h['err'] for h in home if h['err']]); out=[]; C=collections.Counter()
for l in open(os.environ['L']+'/helpers/diff.tsv'):
    q=l.split('\t')
    if q[2]!='00cdf160': continue
    u=q[3]; r={}; ow=OWN(u); f=''
    for own in (False,True):
        c=Copy(u,N,own); z=set()
        for (m,a),h in zip(cases,home): z|=set(diff(h,run(c.entry,c.blob,m,a,o)))
        r[own]=','.join(sorted(z)) or 'same'; 
        if c.nobody: r[own]+=' NOBODY '+c.nobody[0]
    if D1 in ow: d=dis(u,D1); f='%d instr '%len(d)+hashlib.sha1('\n'.join(d).encode()).hexdigest()[:8]
    me=next((1 for x in dis(u,N) if D1 in x),0); k=(me,'own ~ '+f if f else 'no own ~',r[False],r[True]); C[k]+=1; out.append((u,*map(str,k)))
open(os.environ['L']+'/used2/alive.tsv','w').write(''.join('\t'.join(x)+'\n' for x in out)); [print(v,k) for k,v in C.most_common()]
