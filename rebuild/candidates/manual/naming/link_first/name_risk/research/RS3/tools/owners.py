"""owners.py: for every row whose name is wrong (NAMES_ALL.tsv): an object that already emits a function with the right name and retail's bytes at that address (address fields masked, targets by name).
Such a row can be written as a thin row (`// TU:` + #include of that source). -> work/owners.pkl {address: (owner row, 'landed' | 'edited', targets ok)}"""
import sys; sys.path.insert(0,'/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/research/RS3/tools')
from prove import *; import collections as C
N={q['retail_address'][2:].lower():q['new'] for q in R(ME+'NAMES_ALL.tsv')}
want={n.encode():a for a,n in N.items()}; rx=re.compile(rb'\?[\x21-\x7e]{6,}'); has=C.defaultdict(list)
good={q['row'] for f in ('PROVEN.tsv','for_c/PROVEN.tsv','work/PROVEN_chunk.tsv') for q in R(ME+f) if q['verdict'].startswith('proven')}
for kind,D in (('edited',ME+'rows/'),('landed',LP+'obj/')):
    for f in sorted(os.listdir(D)):
        if not f.endswith('.obj') or (kind=='edited' and f[:8] not in good): continue
        for s in set(rx.findall(open(D+f,'rb').read())):
            if s in want: has[want[s]].append((f[:8],kind,D+f))
def check(a,n,path):
    F=funcs(path); k=L.blank(n)
    if k not in F: return None
    d,rel=F[k]; r=pe.read(int(a,16),len(d))
    if not d or mask(d,rel)!=mask(r,rel): return 'bytes'
    for p,t,w in rel:
        if p+4>len(d): continue
        v=int.from_bytes(r[p:p+4],'little'); add=int.from_bytes(d[p:p+4],'little'); tgt=(int(a,16)+p+4+v)&0xffffffff if t==20 else (v-add)&0xffffffff; h='%08x'%tgt; w2=L.blank(w)
        if not(tgt in tabaddr(w) or pdbat.get(w2)==h or h in byname.get(w2,()) or slotok(w,h) or w2 in('??3@YAXPAX@Z','_free') or (re.match(r'\?\?1.*?@@',w2) and (slf.get(h) or '').startswith(re.match(r'\?\?1.*?@@',w2).group(0)))): return 'target '+w
    return 'equal'
if __name__=='__main__':
    out={}; k=C.Counter()
    for a,n in N.items():
        best=None
        for o,kind,p in sorted(has.get(a,[]),key=lambda x:(x[1]!='landed',x[0]))[:12]:
            if o==a and kind=='landed': continue
            c=check(a,n,p)
            if c=='equal': best=(o,kind); break
            if c: best=best or (o,c)
        out[a]=best; k['none' if not best else best[1] if best[1] in('landed','edited') else 'differs']+=1
    pickle.dump(out,open(ME+'work/owners.pkl','wb')); print(k)
