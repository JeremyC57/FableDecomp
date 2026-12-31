"""align.py STAGE ROWSFILE: alignment and size of the own function's section, HEAD's object (STAGE/oh/obj) against the new one (STAGE/on/obj). Prints rows where they differ (leafeq would stop)."""
import sys,os,struct; d=sys.argv[1].rstrip('/'); rows=open(sys.argv[2]).read().split(); sys.path.insert(0,'.')
def coff(p):
    b=open(p,'rb').read(); m,n,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; S=[]
    for i in range(n):
        o=20+oh+40*i; S.append((struct.unpack_from('<I',b,o+16)[0],struct.unpack_from('<I',b,o+36)[0]))
    y={}; i=0
    while i<ns:
        o=ps+18*i; nm=b[o:o+8]; nm=nm.rstrip(b'\0') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',nm,4)[0]:].split(b'\0',1)[0]
        v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8)
        if s>0 and c==2 and ty==0x20: y[nm.decode('latin1')]=(s,v)
        i+=1+a
    return S,y
import re
hand={}
for l in open(d+'/tab/HAND.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]==q[3]: hand[q[0]]=(q[1],q[2])
P={}
for l in open('leaf.tsv') if os.path.exists('leaf.tsv') else []: pass
n=0
for a in rows:
    H=coff('%s/oh/obj/%s.obj'%(d,a)); N=coff('%s/on/obj/%s.obj'%(d,a))
    if a in hand: h,w=hand[a]
    else:
        L=os.environ['W'].rstrip('/')+'/rebuild/oracles/self_symbols.tsv'; P=P or {q[0].lower().replace('0x',''):q[1] for q in (l.rstrip('\n').split('\t') for l in open(L)) if len(q)>1}; h=w=P.get(a)
    if not h: # no line in self_symbols.tsv: the binding of the address that both objects define
        B=globals().setdefault('B',{}); 
        if not B:
            for l in open(os.environ['W'].rstrip('/')+'/rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):
                q=l.rstrip('\n').split('\t')
                for i in (0,1):
                    if len(q)>1 and re.fullmatch(r'(0x)?[0-9a-fA-F]{8}',q[i]): B.setdefault(q[i].lower().replace('0x',''),[]).append(q[1-i])
        c=[s for s in B.get(a,[]) if s in H[1] and s in N[1]]
        if not c: c=[s for s in H[1] if s in N[1]] if len([s for s in H[1] if s in N[1]])==1 else []
        h=w=c[0] if c else None
    z=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
    def f(O,s):
        for k,v in O[1].items():
            if s and z(k)==z(s): return O[0][v[0]-1]
    x,y=f(H,h),f(N,w)
    if not x or not y: print(a,'symbol?',str(h)[:60],str(w)[:60],bool(x),bool(y)); continue
    ax,ay=(x[1]>>20)&15,(y[1]>>20)&15; n+=1
    if ax!=ay or x[0]!=y[0]: print(a,'align',1<<(ax-1) if ax else 0,1<<(ay-1) if ay else 0,'section size',x[0],y[0],'address multiple of 16' if int(a,16)%16==0 else '')
print(n,'compared')
