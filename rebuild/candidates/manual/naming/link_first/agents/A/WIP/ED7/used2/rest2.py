"""rest2.py : the cures of 0x00B67EC0 and 0x004F932C (trial objects) against Fable.exe; vector functions: the result register is not compared (void)"""
import os,sys; sys.path.insert(0,os.environ['KEEP']+'/used2'); import show; real=show.obj; U_={'00b67ec0','004f932c'}
import names,deep; from deep import *
def tr(a): return os.environ['L']+'/used2/try/%s.obj'%a if a in U_ and MODE=='cure' else real(a)
deep.obj=tr; T={(l.split('\t')[2],l.split('\t')[3]):l.rstrip('\n').split('\t')[11] for l in open(os.environ['L']+'/helpers/diff.tsv')}; o=DATA+0x100; P=DATA+0x1000; pad=b'\xAA'*64; R=random.Random(5)
vec=[({o:W4(P,P+4*n,P+4*n)+pad,P:W4(*[R.randrange(1<<32) for _ in range(n)])+pad,DATA+0x800:W4(R.randrange(1<<32))},[P+4*pos,DATA+0x800,0,k,e],o) for n in(0,1,4,9) for pos in sorted({0,n//2,n}) for k in(0,1,3,20) for e in(0,1)]+[({o:W4(0,0,0)+pad,DATA+0x800:W4(77)},[0,DATA+0x800,0,k,1],o) for k in(0,1,3)]
com=[({o:W4(p,p+8 if p else 0,p+16 if p else 0,0x3f800000)+pad,P:pad},[f],o) for p in(0,P) for f in(0,1)]
for MODE in('landed','cure'):
    for h,u,cs,void in(('00464ace','00b67ec0',vec,1),('004e1cfc','004f932c',com,0)):
        c=Copy(u,T[h,u],False); n=0; ex=''
        for m,a,cx in cs:
            x=run(int(h,16),{},m,a,cx); y=run(c.entry,c.blob,m,a,cx); d=[z for z in diff(x,y) if not(void and z=='eax')]
            if d: n+=1; ex=ex or (d,x['log'],y['log'],a)
        print(MODE,u,'cases',len(cs),'differ',n,ex,c.nobody)
