import sys;sys.path.insert(0,'tools')
from names import *; from src import *; from hdr import H; from model import RVT; import synth
T={t['table']:t for t in R('TABLES.tsv')}
VQ=[q for q in R(O+'vft/vft_copies.tsv') if q['table'] in T and q['verdict']!='right']
def pdbcls(a):
    if a in synth.ADDR: return synth.ADDR[a]
    c=chain(a)
    if not c or c[1]: return None
    n=cxx(c[0])
    if n not in VT['Ego_r']: return None
    return n if len(VT['Ego_r'][n])==len(retail(a)) or RVT(n) else None      # RVT leaves the PDB's debug-only slots out
def localdefs(p):
    """{class: (start,brace,end,bases)} in the row's own text"""
    t=clean(p);o={}
    for m in re.finditer(r'\b(class|struct)\s+(?:__declspec\([^)]*\)\s*)?(\w+)\b(?!\s*<)([^;{}()=]*)\{',t):
        i=m.end();d=1
        while i<len(t) and d: d+=(t[i]=='{')-(t[i]=='}');i+=1
        o[m.group(2)]=(m.start(),m.end()-1,i,m.group(3).strip())
    return o
if __name__=='__main__':
    k=C.Counter();ex=C.defaultdict(list);miss=C.Counter()
    for q in VQ:
        a=[int(x,16) for x in q['retail'].split()]
        if q['object'] not in SRC: continue
        if len(a)!=1: k['multi']+=1;continue
        n=pdbcls(a[0])
        if not n: k['no pdb class']+=1;continue
        cn=q['table'][4:].split('@@6B')[0].split('@')[0]
        D=localdefs(SRC[q['object']])
        if cn not in D: k['X not local']+=1;continue
        own={it[1].split('::')[-1] for it in VT['Ego_r'][n] if it and not it[4]}
        own.discard(n.split('::')[-1])
        lack=own-set(D)
        inc={f for x in lack for p in closure(SRC[q['object']])[1:] if body(clean(p),x) for f in [x]}
        z='all owners local' if not lack else 'owners local or included' if lack==inc else 'lacks owners'
        k[z]+=1; ex[z].append((cn,q['object']));
        for x in lack-inc: miss[x]+=1
    print(k);print(miss.most_common(60))
