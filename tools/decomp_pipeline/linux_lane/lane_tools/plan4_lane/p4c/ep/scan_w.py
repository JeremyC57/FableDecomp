import json,re,sys,collections
d=json.load(open(sys.argv[1]))
wit=set(l.split('\t')[0] for l in open('rebuild/oracles/datum_witnesses.tsv').read().splitlines()[1:])
res=collections.Counter(); out=[]
for a,r in d.items():
    if r.get('status')!='standin' or not re.match(r'^_\$E\d+$',r.get('self_leaf') or ''): continue
    try: t=open('rebuild/src/compiled/'+r['source'],errors='replace').read()
    except Exception: res['nosrc']+=1; continue
    m=re.search(r'Retail bytes:(.*)',t); rb=m.group(1) if m else ''
    hx=sorted(set(h[2:].zfill(8) for h in re.findall(r'0x[0-9a-f]+',rb)))
    hx=[h for h in hx if 0x1300000<int(h,16)<0x1500000]
    st=[(h,d.get(h,{}).get('status'),d.get(h,{}).get('pdb_spelling')) for h in hx]
    k='nodatum' if not st else ('allpdb' if all(s=='agree_pdb' for _,s,_ in st) else 'other')
    res[k]+=1
    if k=='allpdb': out.append((a,r['self_leaf'],a in wit,st))
print(res)
for o in out: print(*o)
