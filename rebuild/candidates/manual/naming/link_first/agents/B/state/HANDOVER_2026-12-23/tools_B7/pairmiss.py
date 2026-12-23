# pairmiss.py KDIR.. : relocation names of each row's own function, HEAD (hh) against new (no), by order; pairs that differ and have no HAND line. Only when both have the same count.
import sys,re,os
B='LANEROOT/p9_b7/'
exec(open(B+'tools/objdiff.py').read().split('(a,ua)')[0])
S={l.split('\t')[0]:l.split('\t')[1] for l in open('LANEROOT/p9_b7/wt2/rebuild/oracles/self_symbols.tsv',encoding='utf-8') if '\t' in l}
A0=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
for k in sys.argv[1:]:
    H={}
    for l in open(B+k+'/HAND.tsv').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>3: H.setdefault(q[0],{})[A0(q[1])]=A0(q[2]); H.setdefault(q[0]+'t',{})[A0(q[2])]=q[3]
    n=0
    for a in open(B+k+'/A.txt').read().split():
        if not (os.path.exists(B+k+'/hh/%s.obj'%a) and os.path.exists(B+k+'/no/%s.obj'%a)): print(k,a,'no object'); continue
        t=open(B+k+'/p/%s.cpp'%a).read(); z=re.search(r'^\s*// Leaf: (\S+)',t,re.M); lf=A0(z[1]) if z else S.get(a,''); h,_=rd(B+k+'/hh/%s.obj'%a); o,_=rd(B+k+'/no/%s.obj'%a)
        h={A0(x):v for x,v in h.items()}; o={A0(x):v for x,v in o.items()}; m=H.get(a,{}); inv={v:x for x,v in m.items()}; old=inv.get(lf,lf)
        x=o.get(lf); y=h.get(old)
        if not x or not y: print(k,a,'leaf not found',bool(x),bool(y),old[:80]); continue
        rx=[A0(r[1]) for r in x[2]]; ry=[A0(r[1]) for r in y[2]]
        if len(rx)!=len(ry): print(k,a,'count',len(ry),len(rx)); continue
        for p,q in zip(ry,rx):
            if p!=q and m.get(p)!=q and not re.match(r'\$|__real|\?\?_C|__ehhandler|\?\?_7|\?\?_R',p): print(k,a,p[:200],'->',q[:200]); n+=1
    print(k,'pairs without a line',n)
