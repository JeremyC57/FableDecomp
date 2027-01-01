"""tab.py DIR : copies of DIR/own.txt that are not equal, with whether the row's strong functions or its data reach them"""
import os,sys,struct,collections
S=os.environ['S']; D=sys.argv[1]; src=open(S+'/keep/ED6/cmp3.py').read(); sys.argv=['x']; exec(src[:src.index('\nimport re')])
def dat(p):
    b=open(p,'rb').read(); m,ns,t,ps,nn,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; N={}; i=0
    while i<nn:
        o=ps+18*i; x=b[o:o+8]; N[i]=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); i+=1+b[o+17]
    out=set()
    for k in range(ns):
        q=20+oh+40*k
        if b[q:q+5]==b'.text' or b[q:q+6]==b'.debug': continue
        rr=struct.unpack_from('<I',b,q+24)[0]; nr=struct.unpack_from('<H',b,q+32)[0]; out|={N[struct.unpack_from('<I',b,rr+10*j+4)[0]] for j in range(nr)}
    return out
SELF={}
import re as _r
for l in open(S+'/wt_ed2/rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t'); SELF.setdefault(q[0],set()).add(q[1])
def leaf(a):   # the row's own function: self line, else its Leaf line
    import glob
    f=glob.glob(S+'/wt_ed2/rebuild/src/compiled/*/*/*_%s.cpp'%a); m=f and _r.search(r'^// Leaf:\s*(\S+)',open(f[0],encoding='latin1').read(),_r.M)
    return SELF.get(a,set())|({m[1]} if m else set())
C={}
for l in open(D+'/own.txt',encoding='latin1'):
    q=l.split()
    if 'EQUAL targets ok' in l and 'DIFFERS' not in l: continue
    if len(q)<5 or q[1]!='copy': print('##',l.rstrip()[:200]); continue
    a=q[0]; p=D+'/on/obj/%s.obj'%a
    if a not in C:
        F=funcs(p); fwd={k:{x for _,x in v[2]} for k,v in F.items()}
        def clo(R):
            s=set(R); t=list(R)
            while t:
                for y in fwd.get(t.pop(),()):
                    if y not in s: s.add(y); t.append(y)
            return s
        st=[k for k in F if F[k][0]==1 or k in leaf(a)]; nor=[] if any(k in leaf(a) for k in F) else print('## no own function found',a); C[a]=(F,clo(st),clo(dat(p)))
    F,o,d=C[a]; n=[l.rstrip().split(' ')[-1]]; assert n[0] in F,l
    n=n[0]; w='own' if n in o else 'data' if n in d else 'unused'
    print('\t'.join((w,q[4],a,q[3],l[l.index(q[4])+9:].rstrip().replace(n,'')[:160],n)))
