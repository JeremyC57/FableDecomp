import json,re,sys,glob,collections,os
S=os.environ['S']; d=json.load(open(sys.argv[1]))
cache=collections.defaultdict(list)
for f in os.listdir(f'{S}/census/cache'): cache[f[:8]].append(f)
rb=collections.defaultdict(set)
for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>=3: rb[(q[0],q[1])].add(q[2])
DATA=re.compile(r"^\?[^@]+@(?:[^@]+@)*@[0-4]")
c=collections.Counter(); outs=[]
for a,r in sorted(d.items()):
    if r.get('status')!='standin' or not re.match(r'^_\$E\d+$',r.get('self_leaf') or ''): continue
    fs=cache.get(a)
    if not fs: c['nocache']+=1; continue
    syms=[l.split('\t') for l in open(f'{S}/census/cache/'+sorted(fs)[-1]).read().splitlines()[1:]]
    ds=[(s,t) for s,t in syms if DATA.match(s) or (s.startswith('_') and not s.startswith('_$') and s not in('_atexit',) and t>='01200000' and not s.startswith('__'))]
    ds=[(s,t) for s,t in ds if t>='01200000']
    if not ds: c['nodatum']+=1; continue
    ok=all(d.get(t,{}).get('status')=='agree_pdb' and d.get(t,{}).get('pdb_spelling')==s for s,t in ds)
    fsd=any(not DATA.match(s) for s,t in ds)
    wit=all(a in rb.get((s,t),()) for s,t in ds)
    k=('pdb' if ok else 'notpdb')+('_filestatic' if fsd else '')+('_witnessed' if wit else '_rewitness')
    c[k]+=1
    if ok: outs.append((k,a,ds,[sorted(rb.get((s,t),())) for s,t in ds]))
print(c)
for o in outs:
    if 'filestatic' not in o[0]: print(*o)
