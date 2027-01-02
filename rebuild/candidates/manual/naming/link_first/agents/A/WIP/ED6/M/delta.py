"""delta.py BASE OUTDIR : what landed since BASE: units whose own text, flags or read headers changed -> w/M/delta.rows; units.tsv: these point to OUTDIR, new rows are added, rows that became thin follow their unit"""
import sys; BASE,OD=sys.argv[1:3]; exec(open('w/M/need2.py').read().split("SETS=[]")[0]); base=BASE; ch=changed(base); fl=flags('HEAD'); f0=flags(base)
own=re.compile(r'^(?:#\s*include\s+"[^"]*src/compiled/[^"]*\.cpp"\s*)$'); order=set(open(W+'rebuild/oracles/link_order.txt').read().split())
U=[l.rstrip('\n').split('\t') for l in open('w/M/units.tsv')]; M={x[0]:x for x in U}; todo=[]
for a,p in P.items():
    if a not in M: M[a]=[a,'compile','new row']
    k=M[a]
    if p in ch and a in TH:
        t=re.sub(r'//[^\n]*|/\*.*?\*/','',tx(p).decode('latin1'),flags=re.S); L=[x.strip() for x in t.split('\n') if x.strip() and not x.strip().startswith(('#define','#undef','#pragma'))]
        if len(L)==1: k[1:]=['thin',TH[a]]; continue
    if k[1]=='thin': continue
    r=reads(p); D=set().union(defs(p),*(defs(f) for f in r))
    if p in ch or fl.get(a)!=f0.get(a) or any(not holds(base,h,D) for h in r&ch): todo.append(a); k[1:]=['have',OD+'/%s.obj'%a]
    elif k[1]=='compile': k[1:]=['have','w/M/new/%s.obj'%a]
open('w/M/units.tsv','w').write(''.join('\t'.join(M[a])+'\n' for a in sorted(M) if a in P)); open('w/M/delta.rows','w').write('\n'.join(todo)+'\n'); print('compile',len(todo),todo[:12],'rows',len(P),collections.Counter(M[a][1] for a in P))
