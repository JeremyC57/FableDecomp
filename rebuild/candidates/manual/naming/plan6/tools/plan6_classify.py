import csv,glob,gzip,collections,os,re,sys,json
csv.field_size_limit(10**9)
# usage: plan6_classify.py WORK_DIR REPO_ROOT SYMBOL_MAP_OUT_DIR   (the map is PDB-derived scratch, never committed)
S=sys.argv[1]; W=sys.argv[2]; MAPDIR=sys.argv[3]; N=W+'/rebuild/candidates/manual/naming'
names={r['address']:r for r in csv.DictReader(open(N+'/status/NAMES.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE)}
opn={r['target']:r for r in csv.DictReader(open(N+'/status/OPEN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE)}
m={}
for f in sorted(glob.glob(MAPDIR+'/map_part*.tsv.gz')):
    for r in csv.DictReader(gzip.open(f,'rt'),delimiter='\t',quoting=csv.QUOTE_NONE): m[r['address']]=r
hdr={os.path.basename(p)[:-2] for p in glob.glob(W+'/rebuild/include/engine/*.h')}
OPENS={'standin','split_unknown','split_fixable','rtti_identified','rtti_conflict','split_pdb_multi','unmeasured','catalog_standin'}
recs=[]
seen=set()
for lane in 'a b c codex parked'.split():
    for f in sorted(glob.glob(N+'/plan5/assign/%s/*.tsv'%lane)):
        for r in csv.DictReader(open(f,encoding='utf-8',errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE):
            a=r['address']
            if a in seen: continue
            seen.add(a)
            st=names.get(a,{}).get('status','gone')
            r['lane']=lane; r['now']=st; recs.append(r)
c=collections.Counter((r['lane'],r['now']) for r in recs)
print('assign records',len(recs))
for k,v in sorted(c.items()): print(k,v)
ina={r['address'] for r in recs}
miss=[a for a in opn if a not in ina]
print('OPEN.tsv',len(opn),'not in assign',len(miss),collections.Counter(opn[a]['status'] for a in miss))
def tail(s):
    i=s.find('@@'); return s[i+2:] if i>=0 else ''
PROV={'P3','P2','P1','LIB'}
def cls_of(sym):
    mm=re.match(r'\?+[^@]*@([A-Za-z_0-9]+)@@',sym or '')
    return mm.group(1) if mm else ''
out=[]
for r in recs:
    st=r['now']
    isopen = st in OPENS or (st=='agree_unverified')
    if not isopen: continue
    a=r['address']; x=m.get(a,{}); o=opn.get(a,{})
    tier=x.get('tier',''); mname=x.get('name','') if tier in PROV and not x.get('name','').startswith('static ') else ''
    tgt=mname or o.get('pdb_spelling','') or o.get('rtti','')
    cand = x.get('name','') if tier.startswith('CAND') else ''
    cur=r['self_symbol']; fam=r['family'].split('_')[0]; unit=r['unit'] or 'address:'+a
    nrows=len([t for t in re.split(r'[ ,;|]+',r['rows_touched']) if t])
    shape=''
    if tgt:
        shape='binders' if cur==tgt else 'token' if cur and tail(cur)==tail(tgt) else 'signature'
    tmpl = ('<' in unit) or ('?$' in (tgt or cur or '')) 
    cg = bool(re.match(r'\?\?_[GE]',tgt or '')) or fam in('E1','D4') 
    einit = fam in('C1','D1') or '$E' in cur
    data = x.get('kind')=='data' or fam in('C3','D3','B7','C2','D2')
    k=cls_of(tgt) if tgt else ''
    hashdr = k in hdr
    if fam in('R0','U0'): route='X'
    elif shape in('binders','token') and not cg: route='R'
    elif shape=='binders': route='R'
    elif cg: route='G'
    elif einit: route='E'
    elif tmpl or fam in('C5','C6','D5','D5b','D7','B8'): route='T'
    elif shape=='signature' and data: route='L'
    elif shape=='signature': route='A' if (hashdr and nrows<=1) else 'H' if hashdr else 'N'
    elif data: route='L'
    elif fam=='D6': route='S'
    else: route='D'
    out.append(dict(address=a,lane=r['lane'],family=fam,unit=unit,status=st,route=route,shape=shape,tier=tier,cand=bool(cand),nrows=nrows,cls=k,hashdr=hashdr,tmpl=tmpl,t3=r['t3'],tgtsrc='map' if mname else 'trk' if tgt else ''))
print('open recs',len(out))
import pickle; pickle.dump(out,open(S+'/open.pkl','wb'))
for key in ('route','status'):
    print(key,sorted(collections.Counter(r[key] for r in out).items()))
t=collections.Counter((r['route'],r['lane']) for r in out)
lanes='a b c codex parked'.split()
print('route',*lanes,sep='\t')
for ro in 'R A H N T G E L S D X'.split(): print(ro,*[t[(ro,l)] for l in lanes],sum(t[(ro,l)] for l in lanes),sep='\t')
print('route x status')
t=collections.Counter((r['route'],r['status']) for r in out)
sts=sorted({r['status'] for r in out}); print('',*sts,sep='\t')
for ro in 'R A H N T G E L S D X'.split(): print(ro,*[t[(ro,s)] for s in sts],sep='\t')
print('route x family')
t=collections.defaultdict(collections.Counter)
for r in out: t[r['route']][r['family']]+=1
for ro in t: print(ro,dict(t[ro].most_common()))
print('route x shape/tier')
t=collections.defaultdict(collections.Counter)
for r in out: t[r['route']][(r['shape'],r['tier'][:2],r['cand'])]+=1
for ro in t: print(ro,dict(t[ro].most_common(8)))
