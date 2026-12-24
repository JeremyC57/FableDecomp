"""lib: sweep(row, axes) ; axes = list of lists of edits, an edit = '' | '+MACRO' | (old,new) | list of those. Prints the combinations by distance (own bytes)."""
import os,sys,itertools,difflib
sys.path.insert(0,os.environ['KEEP']); sys.argv[1:]=[]; import lostcopies as LC, curetable as C
def sweep(a,axes,stop=True,top=8):
    kv=C.ent[a]; hs=C.text(kv); f=C.own(a,hs); D=os.environ['L']+'/gsd/'; x=D+'h/%s.obj'%a; y=D+'n/%s_sw.obj'%a
    if not os.path.exists(x): C.comptext(hs,x,kv)
    H=C.read(x)[0][f]; base=open(os.environ['L']+'/'+os.environ.get('VIEW','view')+'/draft/%s.cpp'%a).read(); res=[]
    for cb in itertools.product(*axes):
        s=base; bad=0
        for e in cb:
            for q in (e if isinstance(e,list) else [e]):
                if not q: continue
                if isinstance(q,str): s=s.replace('#define ','#define FABLE_RETAIL_%s\n#define '%q[1:],1)
                else:
                    if q[0] not in s: bad=1
                    s=s.replace(q[0],q[1])
        if bad: continue
        if C.comptext(s,y,kv) is not True: res.append((999,cb,'FAIL')); continue
        F=C.read(y)[0]; N=F.get(f) or next(iter([v for k,v in F.items() if v[2]==1 and k.split('@')[0]==f.split('@')[0]]),None)
        if not N: res.append((998,cb,'no own')); continue
        d=0 if N[0]==H[0] else 1+int(1000*(1-difflib.SequenceMatcher(None,H[0],N[0],autojunk=False).ratio()))
        res.append((d,cb,len(N[0])))
        if d==0 and stop: break
    for r in sorted(res,key=lambda r:r[0])[:top]: print(r[0],r[2],[ (q if isinstance(q,str) else q[1][:60] if isinstance(q,tuple) else [z if isinstance(z,str) else z[1][:40] for z in q]) for q in r[1]])
