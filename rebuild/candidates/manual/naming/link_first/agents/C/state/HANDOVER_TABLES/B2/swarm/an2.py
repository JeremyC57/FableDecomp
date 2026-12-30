from deps import *
D={}
for f in sorted(glob.glob(S+'cr/tmp1/ws/out/[BS]*.jsonl')):
    for l in open(f,errors='replace'):
        if l.strip():
            d=json.loads(l);D[d['a']]=d
W=C.defaultdict(list)
for f in glob.glob(S+'cr/tmp1/cp/out/*.jsonl')+glob.glob(S+'cr/tmp1/cp/b2/*.jsonl'):
    for l in open(f,errors='replace'):
        if l.strip():
            try:d=json.loads(l)
            except ValueError:continue
            if 'row' in d:W[d['row']].append(d)
IT=C.defaultdict(list)
for r in tsv(O+'KIT_ITEMS.tsv'):IT[r['kit']].append((r['kind'],r['item']))
INK={i:k for k in ORD if ORD[k]['kind'] in('open kit','header switches') for t,i in IT[k]}
TH=C.defaultdict(set)
for l in open(S+'cr/tmp1/cp/THIN_HOSTS.tsv'):
    q=l.split()
    if len(q)>1:TH[q[1]].add(q[0]);TH[q[0]].add(q[1])
FX=C.defaultdict(set)
for k in ORD:
    if ORD[k]['kind'] in('open kit',):
        for f in OED[k]:
            if fa(f):FX[fa(f)].add(k)
SWI=C.defaultdict(set)
for r in tsv(O+'NHDR.tsv'):
    if r['state']=='fixed kit':SWI[r['file']].add(r['supplier'])
if __name__=='__main__':
  for k in SEQ:
    if LANE[k] not in '34':continue
    for n in sorted(NEED[k]-{'C_WHDR_ENG','C_WHDR_STL'}):
        if OED[n]&OED[k] and F_(n,k) if False else (ED[n]&ED[k]):continue
        why=[]
        for t,i in IT[k]:
            if t=='N' and i in D:
                for x in D[i].get('needs') or []:
                    if n in str(x):why.append('N %s needs text "%s"'%(i,str(x)[:80]))
                    m=re.fullmatch('[0-9a-f]{8}',str(x))
                    if m and INK.get(x)==n:why.append('N %s needs %s in %s'%(i,x,n))
                if n in D[i].get('why','')+D[i].get('risk',''):why.append('N %s why/risk names it: %s'%(i,(D[i].get('why','')+D[i].get('risk',''))[:200]))
        for f in OED[k]:
            if isrc(f):
                for h in {fa(f)}|TH.get(fa(f),set()):
                    if n in FX.get(h,()):why.append('row %s: %s stands in %s%s'%(fa(f),'itself' if h==fa(f) else 'thin/host '+h,n,' (DROPPED)' if h in DROPPED.get(n,[()])[0] else ''))
            if n in SWI.get(f,()):why.append('switch of %s from it'%fa(f))
        print(k,'<-',n,why[:9] or 'no reason found (chain of the plan or header)')
