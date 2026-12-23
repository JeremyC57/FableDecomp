"""others.py: what RS1 to RS5 change: names per address, files, headers -> work/others.json"""
import csv; from load import *; import runall as RA
N=collections.defaultdict(lambda:collections.defaultdict(set)); F=collections.defaultdict(set); slf=RA.slf; back={v:k for k,v in ((u,'rebuild/src/compiled/'+e['Source']) for u,e in RA.ent.items())}
rel=lambda f:f if f.startswith('rebuild/') else 'rebuild/src/compiled/'+f
for rs in('RS1','RS2','RS3','RS4','RS5'):
    p=S+'/research/%s/EDITS.tsv'%rs
    if not os.path.exists(p): continue
    for r in csv.DictReader(open(p),delimiter='\t',quoting=csv.QUOTE_NONE):
        o,n=(r['old'] or '').strip(),(r['new'] or '').strip(); a=re.search(r'([0-9a-fA-F]{8})\b',r['retail_address'] or ''); f=(r['file_or_row'] or '').strip()
        for q in re.findall(r'rebuild/\S+',f): F[q].add(rs+(' (hand)' if r['method'].startswith('hand') else ''))
        for q in re.findall(r'\b[0-9a-f]{8}\b',f): 
            if q in RA.ent and 'rebuild/' not in f: F['rebuild/src/compiled/'+RA.ent[q]['Source']].add(rs)
        if a and re.match(r'^[?@_]\S+$',n) and not n.startswith('??_7') and 'done at HEAD' not in r['group']:
            a=a.group(1).lower(); row=back.get(f); N[a][n].add(rs+(' self' if row==a and o==slf.get(a) else ' use')+(' hand' if r['method'].startswith('hand') else ''))
for r in csv.DictReader(open(S+'/research/RS5/USES.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
    if r['new_name'].startswith(('?','@','_')) and not r['new_name'].startswith('??_7'): N[r['retail_address'].lower()][r['new_name']].add('RS5 uses')
json.dump(dict(names={a:{n:sorted(v) for n,v in d.items()} for a,d in N.items()},files={f:sorted(v) for f,v in F.items()}),open(ME+'/work/others.json','w'))
if __name__=='__main__':
    T=collections.defaultdict(set); why={}
    for o,x in zip(RA.db,RA.sd):
        if not in_c(o['a']) and x['side'] in('use','row'): T[o['a']].add(x['target']); why[o['a']]=x['why']
    c=collections.Counter(); ex=[]
    for a,t in T.items():
        if a not in N: continue
        t=list(t)[0]; ns=N[a]
        if t in ns and len(ns)==1: c['same name']+=1
        elif t in ns: c['same name and others']+=1; ex.append((a,t[:90],why[a][:40],{k[:90]:v for k,v in ns.items()}))
        else: c['other name '+('(they rename the row)' if any('self' in v for w in ns.values() for v in w) else '')+(' mine renames' if t!=slf.get(a) else ' mine is the landed one')]+=1; ex.append((a,t[:90],why[a][:40],{k[:90]:sorted(v) for k,v in ns.items()}))
    print(len(N),'addresses',c); 
    import random; random.seed(1)
    for e in random.sample(ex,min(22,len(ex))): print(e)
    ed={u for u in (json.loads(l)['u'] for l in open(ME+'/work/prove.jsonl'))}; f=[u for u in ed if 'rebuild/src/compiled/'+RA.ent[u]['Source'] in F]; print('my rows whose file they edit',len(f),collections.Counter(v for u in f for v in F['rebuild/src/compiled/'+RA.ent[u]['Source']]))
