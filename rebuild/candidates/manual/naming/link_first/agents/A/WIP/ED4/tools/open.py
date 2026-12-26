"""open.py [-v GROUP] : my rows that no kit folder of mine holds yet, by the lists and groups that want them"""
import csv,os,re,glob,collections,sys
S=os.environ['S'];K=os.environ['KEEP']; csv.field_size_limit(10**9)
mine={l.split()[0].lower()[:8] for l in open(S+'/p7_inflight/ED4.txt') if l.strip()}; nev=set(open(os.environ['L']+'/tools/NEVER.txt').read().split()); D={}
for f in glob.glob(K+'/*/rows.txt'):
    for a in open(f).read().split(): D[a]=os.path.basename(os.path.dirname(f))
G=collections.defaultdict(set)
for l in('RS2','RS3','RS4','RS5','RS6'):
    for r in csv.DictReader(open(S+'/research/%s/EDITS.tsv'%l,errors='replace'),delimiter='\t',quoting=3):
        m=re.search(r'([0-9a-f]{8})(?:\.cpp)?$',(r.get('file_or_row') or r.get('file') or '').strip())
        if m: G[m[1]].add(l+':'+str(r.get('group')))
op=mine-set(D)-nev
if len(sys.argv)>2:
    for a in sorted(op):
        if sys.argv[2]=='all' or sys.argv[2] in G[a]: print(a,' '.join(sorted(G[a])))
else:
    print('mine',len(mine),'in kits',len(mine&set(D)),'never',len(mine&nev),'open',len(op)); print('by kit',collections.Counter(D[a] for a in mine if a in D))
    c=collections.Counter(' + '.join(sorted(G[a])) or 'no list' for a in op)
    for k,n in c.most_common(70): print(n,k[:200])
