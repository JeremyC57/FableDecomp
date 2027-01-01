"""hlforms.py NEWOBJDIR ROW.. : every function of the new objects that the head's object did not have: 'home' = equal to its home; else its form among the landed objects (bytes without references)"""
import sys,os,collections; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
OB=S+'/lanes/LK2/lp5/obj/'
def sig(o,f):
    d,rr,*_=o.code(f); m=bytearray(d)
    for p,*_ in rr: m[p:p+4]=b'\0'*4
    while m and m[-1] in(0xCC,0x90): m.pop()
    return bytes(m)
N=collections.defaultdict(list); hc=collections.Counter()
for a in A[1:]:
    n,o=Ob('%s/%s.obj'%(A[0],a)),Ob(OB+a+'.obj')
    for f in n.fn:
        if f in o.fn: continue
        if T.get(f):
            r=compare(n,f,min(T[f]))[0]; hc[r]+=1; 
            if r!='equal': print('HOME DIFFERS',a,f[:110],min(T[f]))
        else: N[f].append((a,sig(n,f)))
print('with a home:',dict(hc),'| without an address:',len(N)); F=collections.defaultdict(collections.Counter)
for e in os.scandir(OB):
    b=open(e.path,'rb').read(); h=[f for f in N if f.encode()+b'\0' in b]
    if h and e.name[:-4] not in A[1:]:
        o=Ob(e.path)
        for f in h:
            if f in o.fn: F[f][sig(o,f)]+=1
for f,v in sorted(N.items()):
    for s in {s for a,s in v}: print('%-100s | %d bytes | same form in %d landed objects, other forms %s | %s'%(f[:100],len(s),F[f][s],[(len(k),c) for k,c in F[f].items() if k!=s],' '.join(a for a,t in v if t==s)))
