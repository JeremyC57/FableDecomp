from db import *
import rtti
pe=L.PE(S+'/dl/game/Fable The Lost Chapters/Fable.exe')
T,st=rtti.tables(pe)
A=collections.defaultdict(list)
for n,a in T.items(): A[a].append(n)

def cls(a):
    # raw locator -> type descriptor name
    loc=pe.u32(a-4)
    if not loc or pe.region(loc) not in('.rdata','.data'): return None
    td=pe.u32(loc+12)
    if not td or pe.region(td)!='.data': return None
    try: s=pe.cstr(td+8)
    except Exception: return None
    return s if s.startswith('.?A') else None
if __name__=='__main__':
    seen=[]
    for l in open(ME+'/work/FACTS.tsv').read().split('\n')[1:-1]:
        q=l.split('\t')
        if q[2]=='tab' and q[3] not in seen: seen.append(q[3])
    for a in seen:
        v=int(a,16); sl=[]
        for k in range(4):
            w=pe.u32(v+4*k)
            if k and v+4*k in st: break
            if w is None or pe.region(w)!='.text': break
            sl.append('%08x=%s'%(w,selfn.get('%08x'%w,'?')))
        print(a,cls(v),A.get(v),'|',names.get(a,['?'])[0],'|',' '.join(sl)[:330])
