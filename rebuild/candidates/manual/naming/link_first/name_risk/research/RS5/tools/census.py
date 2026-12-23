"""CENSUS.tsv: every relocation of every object at a place whose retail address is known, where the name or the retail target is of interest.
symbol, object, inside (function), kind of place, retail target, defined here (U/static/pick/strong), use address"""
from db import *
import uses as U, rtti, multiprocessing as mp, struct
import tabs
G=U.G
C=tsv(ME+'/CALLS.tsv'); SH=tsv(ME+'/SHARED.tsv'); SV=tsv(ME+'/SPLIT_VARIABLES.tsv')
TG={r[3] for r in C if r[3]}|{a for r in SH for a in r[3].split()}|{r[0] for r in SV}
TG|={'%08x'%a for a,ns in tabs.A.items() for n in ns if 'CIntelligentPointer' in n}
NM={bl(r[1]) for r in C}|{bl(r[0]) for r in SH}
def one(o):
    ob=L.Obj(open(LP+'/obj/%s.obj'%o,'rb').read())
    got,rel=U.places(o,ob); out=[]
    fn=collections.defaultdict(list)
    for n,s,v,c,f in ob.syms.values():
        if s>0 and c in(2,3) and (f or ob.secs[s-1][9]&0x20==0) and n!=ob.secs[s-1][0].rstrip(b'\0').decode('latin-1'): fn[s].append((v,n))
    for v in fn.values(): v.sort()
    seen=set()
    for (sec,off),ps in got.items():
        data=None
        for end,va,kind,nm,bad in ps:
            for ra,si,rt in rel[sec]:
                if not(off<=ra<end) or rt not in(6,0x14): continue
                s=ob.syms.get(si)
                if not s: continue
                b=bl(s[0]); data=data or ob.data(sec)
                t=None
                if bad is None:
                    x=U.target(G['pe'],data,ra,rt,va+ra-off)
                    t='%08x'%x if x is not None else ''
                if (b in NM and (t is not None or 1)) or t in TG:
                    k=(sec,ra,t)
                    if k in seen: continue
                    seen.add(k)
                    d='U' if s[1]<=0 else 'static' if s[3]==3 else 'pick' if ob.secs[s[1]-1][9]&0x1000 else 'strong'
                    ins=[n for v,n in fn.get(sec,()) if v<=ra]
                    out.append((s[0],o,ins[-1] if ins else '?',kind,t or 'differs',d,'%08x'%(va+ra-off)))
    return out
if __name__=='__main__':
    objs=U.setup(LP+'/obj',LP+'/rows.tsv',LP+'/self.tsv',S+'/dl/game/Fable The Lost Chapters/Fable.exe',None)
    n=0
    with mp.get_context('fork').Pool(2) as pool,open(ME+'/work/CENSUS.tsv','w') as f:
        for r in pool.imap(one,objs,chunksize=200):
            for x in r: f.write('\t'.join(x)+'\n'); n+=1
    print(len(objs),n)
