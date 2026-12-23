"""assign.py : one builder per kit group -> ASSIGN.tsv; conflict check of every row against the claims file and A's in-flight lists"""
import csv,re,glob,collections,runpy,io,contextlib,os
S='/opt/fable_lane'; os.chdir(S+'/sr'); D='/home/user/FableDecomp/'
with contextlib.redirect_stdout(io.StringIO()): g=runpy.run_path('kit_plan.py')
rowsof={' '.join(x[3]):sorted(set().union(*(g['G'][k]['rows'] for k in x[3]))) for x in g['out']}
last={}
for l in open(D+'rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>=5:
        for a in re.findall(r'\b0[01][0-9a-f]{6}\b',p[2].lower().replace('0x','')): last[a]=(p[1],p[4],p[0])
infl=set(re.findall(r'\b0[01][0-9a-f]{6}\b',open(S+'/p7_inflight/A_INFLIGHT.txt').read().lower()))
for f in glob.glob(D+'rebuild/candidates/manual/naming/link_first/agents/coordinator/inflight/*.txt'):
    pass   # older snapshots (2026-12-20/21); the 23:54 list supersedes them
base={**{f'SR{i}':'B4' for i in(1,2,3)},**{f'SR{i}':'B5' for i in(4,5,6)},**{f'SR{i}':'B6' for i in(7,8,9)},**{f'SR{i}':'B7' for i in(10,11,12)}}
def who(lanes,groups,homes):
    if 'SR4' in lanes and 'SR10' in lanes: return 'B7'
    if 'SR7' in lanes and 'SR5' in lanes: return 'B6'
    if 'SR6' in lanes and 'SR10' in lanes: return 'B5'
    if 'PARTICLE' in groups: return 'B5'
    if re.search(r'libpk|AUTODELETE|BANK',groups,re.I) or any('00c0'<=h[:4]<='00c3' for h in homes): return 'B7'
    if set(homes)&{'0071d7c0','0071da70'}: return 'B4'
    return base[lanes.split(',')[0]]
A=[]; conf=[]; claim=set()
for p in csv.DictReader(open('KIT_PLAN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
    R=rowsof[p['groups']]; w=who(p['lanes'],p['groups'],p['home_addresses'].split(',')); held=[a for a in R if a in infl or (last.get(a,('B',))[0]=='A' and last[a][1]=='claimed')]
    if held: conf.append((p['groups'][:60],held))
    wave='HELD' if held else '1' if (p['header'],p['routes'])==('NO_HEADER','solved') else '2' if p['routes']=='solved' else 'open'
    A.append((w,wave,p['header'],p['groups'],p['homes'],len(R),p['home_addresses'],','.join(a for a in R if a not in p['home_addresses']),p['blockers']))
    if not held: claim|={a for a in R if not(last.get(a,('',))[0]=='B' and last[a][1]=='claimed')}
A.sort(); open('ASSIGN.tsv','w').write('builder\twave\theader\tgroups\thomes\trows\thome_addresses\tcaller_addresses\tblockers\n'+''.join('\t'.join(map(str,a))+'\n' for a in A))
c=collections.defaultdict(lambda:[0,0,0])
for a in A: k=c[a[0],a[1]]; k[0]+=1; k[1]+=int(a[4]); k[2]+=a[5]
for k in sorted(c): print(k,'groups %d homes %d rows %d'%tuple(c[k]))
print('conflicts',conf); print('to claim',len(claim)); open('TO_CLAIM.txt','w').write(','.join(sorted(claim)))
dup=collections.Counter(a for x in A for a in (x[6]+','+x[7]).split(',') if a); print('rows in two groups',[a for a,n in dup.items() if n>1][:5])
own=collections.Counter(last[a][:2] for a in claim if a in last); print('earlier claim state of these rows',own)
