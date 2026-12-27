"""wholeobj.py HEADPAT NEWPAT ROW.. (@ in a pattern stands for the row): the whole object files before and after -- every section in order (name, flags, bytes, selection, relocations with the
names of their targets) and every symbol (name, value, section, type, class, weak default). Only the header's time stamp, the .file symbol (path of the source) and the compiler's .debug$S record are left out; the digits of ?A0x........ (they follow the path of the source) too."""
import sys,struct,re
def read(p):
    d=open(p,'rb').read(); n=struct.unpack_from('<H',d,2)[0]; so,ns,oh=struct.unpack_from('<IIH',d,8); st=so+18*ns
    def nm(q):
        if q[:4]!=b'\0\0\0\0': return q.rstrip(b'\0').decode('latin-1')
        o=st+struct.unpack_from('<I',q,4)[0]; return re.sub(r'\?A0x[0-9a-f]{8}','?A0x',d[o:d.index(b'\0',o)].decode('latin-1'))
    N={}; Y=[]; i=0
    while i<ns:
        o=so+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',d,o+8); N[i]=nm(d[o:o+8]); Y.append([N[i],v,s,t,c,d[o+18:o+18+18*a],a]); i+=1+a
    X=[]
    for y in Y:
        if y[4]==105: y[5]=(N[struct.unpack_from('<I',y[5],0)[0]],y[5][4:8])      # weak: name of its default, not the index
    B=[]
    dbg=set()
    for k in range(n):
        o=20+oh+40*k; h=d[o:o+8].rstrip(b'\0').decode('latin-1'); vs,va,rs,rp,pr,pl,nr,nl,fl=struct.unpack_from('<IIIIIIHHI',d,o+8)
        if h.startswith('.debug'): dbg.add(k+1); continue
        body=d[rp:rp+rs] if rp else b'\0'*0; R=[struct.unpack_from('<IIH',d,pr+10*j) for j in range(nr)]; B.append((k+1,h,fl,rs,body,[(r,N[s],t) for r,s,t in R]))
    return B,[tuple(y[:6]) for y in Y if y[2] not in dbg]
bad=0
for a in sys.argv[3:]:
    P,Q=read(sys.argv[1].replace('@',a)),read(sys.argv[2].replace('@',a)); w=[]; P,Q=[(B,[s for s in Y if s[0]!='.file']) for B,Y in (P,Q)]
    if len(P[0])!=len(Q[0]): w.append('sections %d / %d'%(len(P[0]),len(Q[0])))
    for x,y in zip(P[0],Q[0]):
        if x!=y: w.append('section %d %s differs'%(x[0],x[1]))
    if P[1]!=Q[1]: w.append('symbols differ: '+' '.join(sorted({s[0] for s in set(P[1])^set(Q[1])})[:6]))
    bad+=bool(w); print('0x'+a.upper(),'%d sections, %d bytes, %d relocations, %d symbols:'%(len(P[0]),sum(b[3] for b in P[0]),sum(len(b[5]) for b in P[0]),len(P[1])),'; '.join(w) or 'the same')
print('WHOLEOBJ rows',len(sys.argv)-3,'different',bad); sys.exit(1 if bad else 0)
