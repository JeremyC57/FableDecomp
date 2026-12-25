"""newany.py LST: pick-any functions of obj/ROW.obj that obj_old/ROW.obj lacks and that are the self name of a landed row outside the kit"""
import os,sys,struct,collections
D=os.environ['L']+'/v12/ui/'; R=open(sys.argv[1]).read().split()
def anyd(o):
    d=open(o,'rb').read(); ns,_,sp,n=struct.unpack_from('<HIII',d,2); st=sp+18*n; sel={}; i=0; Y=[]
    while i<n:
        r=d[sp+18*i:sp+18*i+18]; z,off=struct.unpack_from('<II',r,0); nm=(d[st+off:d.index(b'\0',st+off)] if z==0 else r[:8].rstrip(b'\0')).decode('latin-1')
        v,s,t,c,a=struct.unpack_from('<IhHBB',r,8)
        if c==3 and a and v==0 and s>0 and s not in sel: sel[s]=d[sp+18*(i+1)+14]
        Y.append((nm,s,c)); i+=1+a
    return {nm for nm,s,c in Y if c==2 and s>0 and sel.get(s,0)==2}
ss=collections.defaultdict(list)
for l in open(os.environ['W']+'/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: ss[q[1]].append(q[0])
A=collections.defaultdict(list)
for a in R:
    old=anyd(D+'obj_old/%s.obj'%a) if os.path.exists(D+'obj_old/%s.obj'%a) else set()
    for x in anyd(D+'obj/%s.obj'%a)-old:
        for h in ss.get(x,()):
            if h not in R: A[(h,x)].append(a)
for (h,x),r in sorted(A.items()): print(h,x[:90],len(r),*r[:12])
