"""strong.py OBJDIR OUT : strong function definitions (COMDAT selection 1 or no COMDAT) in the objects of link_order.txt whose name belongs to another row that stands later in that order: row, home, selection in the row / in the home's object, equal or not, line in link_order_first.tsv, name"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
OR=[l.strip() for l in open(W+'rebuild/oracles/link_order.txt') if l.strip()]; P={a:i for i,a in enumerate(OR)}
FI={(q[1],q[0]) for q in (l.rstrip('\n').split('\t') for l in open(W+'rebuild/oracles/link_order_first.tsv')) if len(q)>2}
def defs(p):   # {name: selection (0 = no COMDAT)} of the functions defined with external linkage
    b=open(p,'rb').read(); m,ns,t,ps,nn,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; text={}; sel={}; r={}; i=0
    for s in range(ns):
        q=20+40*s
        if b[q:q+5]==b'.text': text[s+1]=struct.unpack_from('<I',b,q+36)[0]
    while i<nn:
        o=ps+18*i; v,s,ty,c,ax=struct.unpack_from('<IhHBB',b,o+8)
        if s in text:
            if c==3 and ax and v==0 and s not in sel: sel[s]=b[o+32] if text[s]&0x1000 else 0
            elif c==2:
                x=b[o:o+8]; n=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); r[n]=sel.get(s,0)
        i+=1+ax
    return r
out=open(A[1],'w'); n=t=0
for a in OR:
    p=A[0]+'/%s.obj'%a
    if not os.path.exists(p): n+=1; continue
    for f,s in defs(p).items():
        if s not in(0,1): continue
        H=[h for h in T.get(ah(f),()) if h!=a and h in P]
        if not H or a in T.get(ah(f),()): continue
        for h in H:
            if P[h]<P[a]: continue
            t+=1; o=Ob(p); q=A[0]+'/%s.obj'%h; d=defs(q) if os.path.exists(q) else {}; hs=next((x for k,x in d.items() if h in T.get(ah(k),())),'-')
            try: st,why=compare(o,ah(f) if ah(f) in o.fn else f,h)
            except Exception as e: st,why='?',repr(e)[:80]
            out.write('\t'.join((a,h,str(s),str(hs),st,'line' if (a,h) in FI else '-',f,why[:200]))+'\n'); out.flush()
print('objects',len(OR)-n,'missing',n,'strong definitions before their home',t)
