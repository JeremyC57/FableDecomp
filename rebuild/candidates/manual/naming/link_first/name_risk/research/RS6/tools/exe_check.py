"""exe_check.py [--break]: for every used name: does the reference in the caller's own function, read in Fable.exe at the caller's address, go to the landed row's address? -> work/exe.json"""
import sys; from load import *; import clproof as C, prove as P, random
db=json.load(open(ME+'/work/db.json')); slf=dict((r[0],r[1]) for r in tsv(LK+'/lp4/self.tsv',False)); by=collections.defaultdict(list)
for i,o in enumerate(db):
    for u in o['need']: by[u].append(i)
br='--break' in sys.argv; c=collections.Counter(); out={}; ex=[]
for u in sorted(by) if not br else sorted(by)[:400]:
    f=LK+'/lp4/obj/%s.obj'%u
    if not os.path.exists(f): continue
    fn=C.funcs(f)[0].get(C.nh(slf.get(u,'')))
    if not fn: c['caller own function not in the object']+=len(by[u]); continue
    va=int(u,16); R=collections.defaultdict(list)
    for o_,ty,n in fn[1]: R[n.split('+')[0]].append((o_,ty,int(n.split('+')[1],16) if '+' in n and ty==6 else 0))
    for i in by[u]:
        o=db[i]; L=R.get(C.nh(o['x']))
        if not L: c['used outside the own function (inline copy, table, handler)']+=1; continue
        for q,ty,ad in L:
            w=struct_=int.from_bytes(P.rd(va+q,4),'little'); t=(w+va+q+4)&0xffffffff if ty==20 else w-ad
            a=o['a'].split()[0] if o['a'] else ''
            if br: t+=16
            k='goes to the row' if a and t==int(a,16) else 'goes elsewhere'
            if k=='goes elsewhere' and not br and P.rd(t,1)==b'\xe9' and a and (int.from_bytes(P.rd(t+1,4),'little')+t+5)&0xffffffff==int(a,16): k='goes to a jump to the row'
            c[k]+=1; out.setdefault(o['x'],{}).setdefault(k,[]).append([u,'%08x'%(va+q),'%08x'%t]); ex.append((o['x'],u,'%08x'%(va+q),'%08x'%t,o['row'],o['a'],P.rd(va+q-2,7).hex()))
print(c)
if not br:
    json.dump(out,open(ME+'/work/exe.json','w')); random.seed(20)
    for e in random.sample(ex,20): print(*[z[:75] for z in e],sep=' | ')
    print([ (x,v['goes elsewhere'][:2]) for x,v in out.items() if 'goes elsewhere' in v][:12])
