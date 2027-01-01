"""reach.py : who refers to the 17 copies of DIFFCOPY_REF.tsv inside their object, step by step up, and whether the row's own (not pick-any) functions or a class table reach them"""
import os
S=os.environ['S']; s=open('w/q4.py').read(); exec(s[:s.index("Y='??0")]); E=os.environ['S']+'/lanes/ED2/kit_C_ONE_LEFT3/extra/DIFFCOPY_REF.tsv'
def allrefs(p):   # every section that is not .text: names its address fields hold
    b=open(p,'rb').read(); m,ns,t,ps,nn,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; N={}; i=0
    while i<nn:
        o=ps+18*i; x=b[o:o+8]; N[i]=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); i+=1+b[o+17]
    out=set()
    for k in range(ns):
        q=20+oh+40*k
        if b[q:q+5]==b'.text' or b[q:q+6]==b'.debug': continue
        rr=struct.unpack_from('<I',b,q+24)[0]; nr=struct.unpack_from('<H',b,q+32)[0]; out|={N[struct.unpack_from('<I',b,rr+10*j+4)[0]] for j in range(nr)}
    return out
for l in open(E).read().splitlines()[1:]:
    h,a,y,_=l.split('\t'); p='w/h4o/on/obj/%s.obj'%a; F=funcs(p); dat=allrefs(p); own=open(__import__('glob').glob(S+'/wt_ed2/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin1').read(); import re; lf=re.search(r'^// Leaf:\s*(\S+)',own,re.M); lf=lf and lf[1]
    seen={y}; todo=[y]
    while todo:
        k=todo.pop()
        for f,v in F.items():
            if f not in seen and any(e[1]==k for e in v[2]): seen.add(f); todo.append(f)
    print(a,'v',h,'| reached from: '+', '.join(x[:60] for x in sorted(seen-{y})),'| own function','REACHES IT' if lf in seen or any(F[x][0]!=2 for x in seen) else 'does not' if lf in F else 'not found by its Leaf line (%s); no function that is not pick-any reaches it'%lf,'| from data:',[x[:50] for x in seen&dat] or 'none')
