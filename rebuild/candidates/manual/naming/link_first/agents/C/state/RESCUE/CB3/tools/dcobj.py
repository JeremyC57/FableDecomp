# dcobj.pairs(KIT): changed relocation names of the kit's built rows: {(owner, offset, old, new)} from b/KIT/_work/obj/ROW.{head,new}.obj, functions paired by equal size and relocation offsets
import sys,os,glob
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
def fn(p):
    s,y=DC.read(p); r=[]
    for k,i in DC._key(s).items():
        if s[i].get('raw') and s[i]['rel'] and '.text' in str(k): r.append((str(k[2]),s[i]['raw'],[(o,y[j]['name'] if isinstance(y[j],dict) else y[j][0]) for o,j,t in s[i]['rel']]))
    return r
def pairs(K):
    D=f"{os.environ['L']}/b/{K}/_work/obj/"; C=set()
    for p in glob.glob(D+'*.new.obj'):
        a=os.path.basename(p)[:8]; h=D+a+'.head.obj'
        if not os.path.exists(h): continue
        H={}
        for n,r,l in fn(h): H.setdefault((len(r),tuple(o for o,_ in l)),[]).append((n,l))
        for n,r,l in fn(p):
            q=H.get((len(r),tuple(o for o,_ in l)),[])
            m=[x for x in q if x[0]==n] or (q if len(q)==1 else [])
            for x in m[:1]:
                if x[0]!=n: C.add((a,'self',x[0],n))
                for (o,u),(_,v) in zip(x[1],l):
                    if u!=v and u[:2]!='$S' and v[:2]!='$S' and u[:2]!='$L': C.add((a,hex(o),u,v))
    return C
