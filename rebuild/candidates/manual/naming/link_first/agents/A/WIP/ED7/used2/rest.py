"""rest.py : the other used copies against Fable.exe"""
import os,sys; sys.path.insert(0,os.environ['KEEP']+'/used2'); from deep import *
T={(l.split('\t')[2],l.split('\t')[3]):l.rstrip('\n').split('\t')[11] for l in open(os.environ['L']+'/helpers/diff.tsv')}; o=DATA+0x100; P=DATA+0x1000
def go(h,u,cases,note=''):
    n=T[h,u]
    for own in (False,True):
        c=Copy(u,n,own); z={}; 
        for j,(m,a,cx,dx) in enumerate(cases):
            x=run(int(h,16),{},m,a,cx,dx); y=run(c.entry,c.blob,m,a,cx,dx); d=diff(x,y)
            if x['err'] or not x['end']: print('   home run broken',j,x['err'],x['log'][-3:])
            if d: z[j]=(d,x['log'][-5:] if 'log' in d else '',y['log'][-5:] if 'log' in d else '',y['err'])
        print(h,u,'own' if own else 'link','| cases',len(cases),'| differ',len(z),'| nobody',[q[:90] for q in c.nobody],'|',next(iter(z.values()),''))
pad=b'\xAA'*64
com=lambda r:{r:W4(r+0x40),r+0x40:W4(FN0,FN0+4,FN1+8,FN0+12)}
surf=[({o:W4(0x122f84c,p,0x1234)+pad,**com(DATA+0x400)},[f],o,0) for f in(0,1,3) for p in(0,DATA+0x400)]
for u in('009f37e0','009f3da0','009f4590','0066ccc0'): go('0041c9c0',u,surf)
lst=lambda h,k:{h:W4(h+0x20 if k else h,h+0x20*k if k else h,0),**{h+0x20*i:W4(h+0x20*((i+1)%(k+1)),h+0x20*(i-1),i*77) for i in range(1,k+1)}}
go('00437020','00436fb0',[({o:W4(0x1231584,DATA+0x400,v,v,v)+pad,DATA+0x3000:pad,**lst(DATA+0x400,k)},[f],o,0) for f in(0,1) for v in(0,DATA+0x3000) for k in(0,1,3)])
go('0042ab73','00ac8540',[({o:W4(DATA+0x400)+pad,**lst(DATA+0x400,k)},[],o,0) for k in(0,1,2,5)])
R=random.Random(5); vec=[]
for n in(0,1,4,9):
    for pos in sorted({0,n//2,n}):
        for k in(0,1,3,20):
            for end in(0,1): vec.append(({o:W4(P,P+4*n,P+4*n)+pad,P:W4(*[R.randrange(1<<32) for _ in range(n)])+pad,DATA+0x800:W4(R.randrange(1<<32))},[P+4*pos,DATA+0x800,0,k,end],o,0))
vec0=[({o:W4(0,0,0)+pad,DATA+0x800:W4(77)},[0,DATA+0x800,0,k,1],o,0) for k in(1,3)]
go('00464ace','00b67ec0',vec); go('00464ace','00b67ec0',vec0)
vf=0x1238c6c
def ptrs(at,n,items): return {at:b''.join(W4(vf,it) for it in items[:n])+pad}
things=[DATA+0x5000+0x100*i for i in range(3)]; TH={t:W4(FN0,0,0,0)+b'\0'*0x40 for t in things}; its=[things[0],0,things[1],things[2],things[0]]
go('004aa140','006562e7',[({**TH,**ptrs(P,5,its),DATA+0x2000:pad*2},[dst,0],P,P+8*n) for n in(0,1,3,5) for dst in(DATA+0x2000,)])
go('004aa190','006562e7',[({**TH,**ptrs(P,1,[it]),DATA+0x2000:pad*2},[P,0],DATA+0x2000,n) for n in(0,1,3,5) for it in(0,things[1])])
for h,u in(('004e1cfc','004f932c'),('0053cb9b','0053cef6'),('007d14b0','007d2260'),('00a14b40','00a148d0'),('00dfa080','00df5c90')): c=Copy(u,T[h,u],True); print(h,u,'nobody',[q[:140] for q in c.nobody])
