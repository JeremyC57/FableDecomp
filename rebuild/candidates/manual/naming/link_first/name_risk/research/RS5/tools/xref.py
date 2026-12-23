"""xref.py ADDR...: what in retail refers to an address: callers (enclosing landed row) and table slots (table, slot, table names in the objects)"""
from db import *
import tabs,bisect,struct,pickle
pe=tabs.pe; STO=tabs.rtti.stored(pe)|set(tabs.st)
starts=sorted(int(a,16) for a in rows)
_p=ME+'/work/xref.pkl'
if os.path.exists(_p): CALL,ABS=pickle.load(open(_p,'rb'))
else:
    CALL=collections.defaultdict(list);ABS=collections.defaultdict(list)
    tset=set(starts)|{int(a,16) for a in names}
    for nm,lo,vs,rs,rp in pe.secs:
        b=pe.b[rp:rp+rs]
        if nm=='.text':
            for op in (0xe8,0xe9):
                i=b.find(bytes([op]))
                while i>=0 and i+5<=len(b):
                    t=(lo+i+5+struct.unpack_from('<i',b,i+1)[0])&0xffffffff
                    if t in tset: CALL[t].append((lo+i,op))
                    i=b.find(bytes([op]),i+1)
        step=1 if nm=='.text' else 4
        for i in range(0,len(b)-3,step):
            t=struct.unpack_from('<I',b,i)[0]
            if 0x401000<=t<0x122c000 and t in tset: ABS[t].append(lo+i)
    pickle.dump((dict(CALL),dict(ABS)),open(_p,'wb'))
TN=collections.defaultdict(set)
for l in open(OUT+'/vft/vft_names.tsv').read().split('\n')[1:-1]:
    q=l.split('\t')
    for a in q[1].split():
        TN[a].add(q[0])
def encl(v):
    i=bisect.bisect_right(starts,v)-1
    return '%08x'%starts[i]
def table(v):
    t=v
    for k in range(0,200):
        if t in STO: return t,k
        t-=4
        w=pe.u32(t)
        if w is None or pe.region(w)!='.text': return None
    return None
def xr(a):
    v=int(a,16)
    C=sorted({(encl(s),op) for s,op in CALL.get(v,())}); T=[]
    for s in ABS.get(v,()):
        if pe.region(s)=='.text': C.append((encl(s),0))
        else:
            t=table(s); T.append((s,)+(t if t else (None,0)))
    return C,T
def tname(t):
    k='%08x'%t; r=tabs.A.get(t)
    return (r[0] if r else '/'.join(sorted(TN.get(k,()))[:3])) or '?'
if __name__=='__main__':
    for a in sys.argv[1:]:
        C,T=xr(a); print(a,selfn.get(a))
        for c,op in C: print('   caller',c,{0xe8:'call',0xe9:'jmp',0:'abs'}[op],selfn.get(c,'?')[:120])
        for s,t,k in T: print('   slot %08x'%s,'table %08x slot %d %s'%(t,k,tname(t)) if t else 'no table')
