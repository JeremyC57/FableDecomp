"""dc2.py <gen> <lists...> -- <find_addresses arguments>: who still uses the listed symbols in the finished objects, and does anything reach the user?"""
import sys,collections,os; sys.path.insert(0,sys.argv[1]); sys.dont_write_bytecode=True
import lkcommon as K, find_addresses as F
i=sys.argv.index("--"); want=[]
for f in sys.argv[2:i]:
    for l in open(f).read().splitlines()[1:]:
        q=l.split("\t"); want.append((q[0].lower(),q[1].lower(),q[2]))
a=F.arguments(sys.argv[i+1:]+["--out","/dev/null"]); paths,known,seen,ctx=F.prepare(a)
P={os.path.basename(p)[:-4]:p for p in paths}
def users(o,names):
    ob=K.Obj(open(P[o],"rb").read()); lead={}
    for s in ob.syms.values():
        if s[1]>0 and s[2]==0 and s[4]: lead.setdefault(s[1],s[0])
    out=[]
    for k in range(1,len(ob.secs)+1):
        if ob.secs[k-1][0].startswith(b".debug"): continue
        for ra,si,_ in ob.relocs(k):
            s=ob.syms[si]; x=ob.weak.get(si,s[0])
            if x in names: out.append((lead.get(k,"section %d"%k)[:70],"own copy" if s[1]>0 else "outside", "reached" if (o,k) in seen else "not reached"))
    for s in ob.syms.values():
        if s[0] in names and s[1]>0: out.append(("definition, %d bytes"%len(ob.data(s[1])),"storage %d"%s[3],"reached" if (o,s[1]) in seen else "not reached"))
    return out
for h,r,n in want:
    print(h,r,n[:60]); print("   ","no object of its own in the link" if r not in P else users(r,{n}))
tot=collections.Counter()
for n in {w[2] for w in want}:
    for o,p in P.items():
        if n.encode() in open(p,"rb").read():
            for u in users(o,{n}):
                tot[(n[:50],)+(u[0].split(",")[0] if u[0].startswith("definition") else "use",)+u[1:]]+=1
for k,v in sorted(tot.items()): print(v,k)
