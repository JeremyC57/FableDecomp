"""edit.py ROOT [N] : pointer-table rows: RS3's full text (research/RS3/rows, compile-proven, snapshot ef54e71a97) for my open 'pointer tables' rows that no other list wants, unchanged since the snapshot. rows.txt"""
import csv,os,collections,glob,re,subprocess,sys
S=os.environ['S']; K=os.environ['KEEP']; root=sys.argv[1]; csv.field_size_limit(10**9)
mine={l.split()[0].lower()[:8] for l in open(S+'/p7_inflight/ED1.txt') if l.strip()}; done=set(open(K+'/NEVER.txt').read().split())
for f in glob.glob(K+'/*/rows.txt'):
    if '/PTR_2/' not in f: done|=set(open(f).read().split())
D={l:collections.defaultdict(list) for l in('RS2','RS3','RS4','RS5','RS6')}
for l in D:
    for r in csv.DictReader(open(S+'/research/%s/EDITS.tsv'%l),delimiter='\t',quoting=3):
        m=re.search(r'_([0-9a-f]{8})\.cpp$',r.get('file_or_row') or '')
        if m: D[l][m[1]].append(r)
R=[]
for a in sorted(D['RS5']):
    if a not in mine or a in done or not any(r['group']=='pointer tables' for r in D['RS5'][a]): continue
    r3=[r for r in D['RS3'][a] if r['group']=='POINTERS']
    if len(D['RS5'][a])!=1 or len(D['RS3'][a])!=1 or not r3 or D['RS2'][a] or D['RS4'][a] or not all((r.get('new') or '').startswith('??_G?$CIntelligentPointer') for r in D['RS6'][a]): continue
    f=D['RS5'][a][0]['file_or_row']; p=S+'/research/RS3/rows/'+os.path.basename(f)
    if not os.path.exists(p) or subprocess.run(['git','diff','--quiet','ef54e71a97','HEAD','--',f]).returncode: print('skip',a); continue
    t=open(p,encoding='utf-8',errors='surrogateescape',newline='').read(); os.makedirs(os.path.dirname(root+'/'+f),exist_ok=True)
    x=K+'/PTR_2/fix/%s.cpp'%a
    if os.path.exists(x): t=open(x,encoding='utf-8',errors='surrogateescape',newline='').read()
    open(root+'/'+f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(t); R.append(a)
open(K+'/PTR_2/rows.txt','w').write('\n'.join(R)+'\n'); print(len(R),'rows')
