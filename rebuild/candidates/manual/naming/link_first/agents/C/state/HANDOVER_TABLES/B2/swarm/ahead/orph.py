# orph.py KIT : names that lose their last address through the kit, against the newest symbol-cache entry of every landed row outside the kit (no compile); rows whose newest entry was made from an older text are marked by nothing here
import json,sys,os,re,subprocess,collections
S='@S@/'; A=S+'lanes/ahead/'; T=A+'t/'; K=sys.argv[1]; D=T+'rebuild/candidates/manual/naming/link_first/agents/C/kits/'+K+'/'; N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
selfs=json.load(open(A+f'kit_{K}.selfs.json'))['self']; dele=json.load(open(A+f'kit_{K}.deletes.json')); rows=set(open(D+'rows.txt').read().split())
tab=collections.defaultdict(set)
for l in open(T+'rebuild/oracles/reloc_bindings.tsv',errors='replace').read().splitlines()[1:]:
    q=l.split('\t'); tab[N(q[0])].add(q[1])
sf=collections.defaultdict(set)
for l in open(T+'rebuild/oracles/self_symbols.tsv',errors='replace').read().splitlines()[1:]:
    q=l.split('\t'); sf[N(q[1])].add(q[0])
for c in dele: tab[N(c[1])].discard(c[2])
for l in open(D+'TABLE_CHANGES.tsv').read().splitlines()[1:]:
    q=l.split('\t'); q[0]=='add' and tab[N(q[1])].add(q[2])
for o,(a,b) in selfs.items(): sf[N(a)].discard(o)
for o,(a,b) in selfs.items(): sf[N(b)].add(o)
import pickle; PP=pickle.load(open(A+'P.pkl','rb'))[0]; live={N(v) for r,v in PP.items() if r.endswith('#self') and r[:8] not in rows and v}
gone=sorted({c[1] for c in dele if not tab[N(c[1])] and not sf[N(c[1])]}|{a for a,b in selfs.values() if not tab[N(a)] and not sf[N(a)]}); gone=[g for g in gone if N(g) not in live and '?A0x' not in g and not g.startswith('_$')]
hits=collections.defaultdict(set); pat=''.join(f'D\t{s}\nU\t{s}\n' for s in gone)
for C in (S+'lanes/CD2/orphan_cache',S+'lanes/CB3/d1/orphan_cache'):
    new={}
    for e in os.scandir(C):
        if e.name.endswith('.tsv'):
            m=e.stat().st_mtime; r=e.name[:8]
            if r not in new or m>new[r][0]: new[r]=(m,e.name)
    if not pat: break
    r=subprocess.run(['grep','-raxsF','--null','-f','-',C],input=pat,capture_output=True,text=True,errors='replace')
    for l in r.stdout.splitlines():
        f,_,d=l.partition('\0'); b=os.path.basename(f)
        if b[:8] not in rows and new.get(b[:8],(0,0))[1]==b: hits[d[2:]].add((b[:8],d[0]))
tg={}
for c in dele: tg.setdefault(c[1],set()).add(c[2])
for o,(a,b) in selfs.items(): tg.setdefault(a,set()).add(o)
for s_ in list(hits):   # the census of the present text binds this address by another name: the cache entry is of an older text
    hits[s_]={h for h in hits[s_] if not(h[1]=='U' and any(t in tg.get(s_,()) and x!=s_ for x,t in PP.get(h[0],[])) and s_ not in {x for x,t in PP.get(h[0],[])})}
    if not hits[s_]: del hits[s_]
print(K,'names without an address after the kit',len(gone),'with a landed user outside the kit',len(hits))
kept=[]
for s in sorted(hits):
    t=[c[2] for c in dele if c[1]==s] or [o for o,(a,b) in selfs.items() if a==s]; print('  ',s[:200],t,sorted(hits[s])[:8]); kept+=[(c[1],c[2]) for c in dele if c[1]==s]
json.dump(kept,open(A+f'kit_{K}.kept.json','w'))
