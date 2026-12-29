"""tableonly.py KIT OUT : the table-only addresses of KIT (kind T): for each the lines of reloc_bindings.tsv whose spelling is not the one name; proof that no landed object binds the address by that
spelling and that the row itself (if there is one) does not carry it. Writes OUT/TABLE_ADD.tsv (delete, symbol, target, owner, reason) and OUT/TABLEONLY.tsv (address, kept name, landed rows that bind it,
lines that go, lines that stay)."""
import sys
from grade import *
kit,out=sys.argv[1:3]; AD=[r for r in rd(HERE+'ADDR.tsv') if r['kit']==kit and r['kind']=='T']; A={r['address']:r['name that stays'] for r in AD}
use=collections.defaultdict(lambda:collections.defaultdict(set))
for k,v in P.items():
    if k.endswith('#self'): continue
    for z in v:
        if z[1] in A: use[z[1]][z[0]].add(k)
L=collections.defaultdict(list)
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2:
        t=q[1].lower().replace('0x','').zfill(8)
        if t in A: L[t].append(q)
bad=[];go=[];rep=[]
for a,w in A.items():
    s=P.get(a+'#self','') or ''; g=[q for q in L[a] if nn(q[0])!=nn(w)]; st=[q for q in L[a] if nn(q[0])==nn(w)]
    for q in g:
        u=[r for n,rs in use[a].items() if nn(n)==nn(q[0]) for r in rs]
        if u: bad.append((a,'bound by '+' '.join(sorted(u)[:5]),q[0]))
        elif s and nn(s)==nn(q[0]): bad.append((a,'the row itself has it',q[0]))
        else: go.append(('delete',q[0],q[1],q[2],'%s: dead line; every landed object that calls 0x%s names it %s'%(kit,a.upper(),w)))
    oth=[n for n in use[a] if nn(n)!=nn(w)]
    if oth: bad.append((a,'objects hold another name',' '.join(oth)))
    if s and nn(s)!=nn(w): bad.append((a,'own name is',s))
    rep.append((a,w,' '.join(sorted({r for rs in use[a].values() for r in rs})[:6]) or '-',len({r for rs in use[a].values() for r in rs}),len(g),len(st),'row' if a in ent else 'no row'))
W_=lambda n,h,X:open(out+'/'+n,'w').write(''.join('\t'.join(map(str,x))+'\n' for x in ([h] if h else [])+X))
os.makedirs(out,exist_ok=True); W_('TABLE_ADD.tsv',None,go); W_('TABLEONLY.tsv',('address','name that stays','landed rows that bind it (first six)','count','lines that go','lines that stay','row at the address'),rep)
print('addresses',len(A),'delete lines',len(go),'no line to delete',[r[0] for r in rep if not r[4]],'no line stays',len([r for r in rep if not r[5]]),'unbound',len([r for r in rep if not r[3]]),'bad',len(bad)); [print('  ',*b) for b in bad[:30]]
