"""pairs.py ADDR... : (old objects $L/fa/ADDR.o.obj, new $L/fa/ADDR.n.obj) relocation names that differ, in the leaf's section and in every .text$x section, taken in order.
Prints ADDR  leaf|x  old  new. Leaves: $L/fa/ADDR.leaf holds 'old new' when the leaf's own name changes, else the // Leaf: line of the new source is used for both."""
import os,sys,struct,glob,re
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
F=os.environ['L']+'/fa/'; A=open(os.environ['L']+'/treeA.path').read().strip()
def rel(p,leaf):
    s,y=coff(p); v=[x for x in y.values() if x['name']==leaf and x['sec']>0]; assert v,(p,leaf); k=v[0]['sec']-1; D=open(p,'rb').read()
    f=lambda i:[y[j]['name'] for ra,j,t in sorted(s[i]['rel'])]
    x=[i for i in range(len(s)) if D[20+40*i:20+40*i+8]==b'.text$x\0']; return f(k),[f(i) for i in x]
for a in sys.argv[1:]:
    q=F+a+'.leaf'
    if os.path.exists(q): o,n=open(q).read().split()
    else: o=n=re.search(r'^// Leaf: (\S+)',open(glob.glob(A+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read(),re.M)[1]
    (lo,xo),(ln,xn)=rel(F+a+'.o.obj',o),rel(F+a+'.n.obj',n)
    if len(lo)!=len(ln) or [len(i) for i in xo]!=[len(i) for i in xn]: print(a,'SHAPE',len(lo),len(ln),[len(i) for i in xo],[len(i) for i in xn])
    seen=set()
    for w,P in(('leaf',zip(lo,ln)),('x',[z for i,j in zip(xo,xn) for z in zip(i,j)])):
        for x,z in P:
            if x!=z and (w,x,z) not in seen: seen.add((w,x,z)); print(a,w,x,z,sep='\t')
