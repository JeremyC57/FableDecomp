"""pairs.py ROW[:OWNER,...] ... : names that only the inside of an object uses, old / new, from the relocations of the functions and tables both objects define in the same order (map-only HAND lines)"""
import os,sys
W=os.environ['W']; T3=os.environ['L']+'/t3'; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
lab=lambda s: s[:2] in ('$L','$T') or s[:1]=='.'
def view(p):
    secs,sy=coff(p); d=[]
    for k,s in enumerate(secs):
        if s['name'][:5]=='.drec' or s['name']=='.sxdata' or s['name'][:6]=='.debug': continue
        names=[v['name'] for v in sy.values() if v['sec']==k+1 and not lab(v['name'])]; d.append((s['name'],s['size'],sorted(names),[(a,sy[i]['name'],t) for a,i,t in s['rel']],bytes(s['raw'])))
    return d
for spec in sys.argv[1:]:
    r,_,ow=spec.partition(':'); x,y=view('%s/old/%s.o.obj'%(T3,r)),view('%s/%s.n.obj'%(T3,r)); P={}
    if [(a[0],a[1],len(a[2])) for a in x]!=[(a[0],a[1],len(a[2])) for a in y]: print('#',r,'sections differ',len(x),len(y),[(a[0],a[1],a[2]) for a in x if (a[0],a[1]) not in [(b[0],b[1]) for b in y]],[(a[0],a[1],a[2]) for a in y if (a[0],a[1]) not in [(b[0],b[1]) for b in x]],file=sys.stderr); continue
    for a,b in zip(x,y):
        assert [q[0::2] for q in a[3]]==[q[0::2] for q in b[3]] and a[4]==b[4],(r,a[0],a[2])
        for p,q in list(zip(a[2],b[2]))+[(m[1],n[1]) for m,n in zip(a[3],b[3])]:
            if not lab(p) and p!=q: P.setdefault(p,set()).add(q)
    for o in (ow or r).split(','):
        for p,q in sorted(P.items()): print(o,p,'|'.join(sorted(q)),'-',sep='\t')
