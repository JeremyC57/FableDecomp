# openscan.py: for every name of LINK_STILL_OPEN.tsv the rows that use it now (census pairs), the names bound at its address now, claims and kits that touch the rows
import csv,json,os,glob,collections,subprocess,re
S=os.environ['L'].rsplit('/lanes/',1)[0]; L=os.environ['L']
P=json.load(open(sorted(glob.glob(L+'/kb/*/_work/head_pairs.json'),key=os.path.getmtime)[-1]))['pairs']
R=list(csv.DictReader(open('rebuild/candidates/manual/naming/link_first/LINK_STILL_OPEN.tsv',errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
U=collections.defaultdict(set); T=collections.defaultdict(lambda: collections.defaultdict(set))
for r,v in P.items():
    if isinstance(v,list):
        for s,t in v: U[s].add(r); T[t][s].add(r)
claims={}
for f in glob.glob(S+'/p7_inflight/*.txt'):
    for l in open(f,errors='replace'):
        for a in re.findall(r'\b00?[0-9a-f]{7}\b|\b01[0-9a-f]{6}\b',l.split('\t')[0]): claims.setdefault(a,set()).add(os.path.basename(f)[:-4])
b=open('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',errors='replace').read()
for l in b.splitlines():
    if 'open' in l.lower():
        for a in re.findall(r'(?:0x)?([0-9a-fA-F]{8})\b',l): claims.setdefault(a.lower(),set()).add('B?')
kits=collections.defaultdict(set)
for f in glob.glob('rebuild/candidates/manual/pending/*/*/rows.txt'):
    for a in open(f).read().split(): kits[a].add(f.split('/')[-2])
seen=set()
for r in R:
    a=r['retail_address']; n=r['name']; k=a or n
    if a and a in seen: continue
    seen.add(a); print('##',a,n[:80] if not a else '',r['reason'][:110])
    names=T[a] if a else {n:U[n]}
    for s,rows in sorted(names.items()): print('    ',s[:110],len(rows),' '.join('%s%s%s'%(x,'/'+'+'.join(sorted(claims[x])) if x in claims else '','*'+'+'.join(sorted(kits[x])) if x in kits else '') for x in sorted(rows)[:9]))
