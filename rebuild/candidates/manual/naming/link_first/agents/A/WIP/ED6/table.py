"""table.py: TABLE.tsv = every address with more than one name at the head (OPEN.tsv split_*), beside the plan of account C: names now with the rows that hold each (object census), the name that stays, in which PDB (raw search), rows, text state, kit."""
import os,re,csv,sys,pickle,collections,mmap
S=os.environ['S'];N=S+'/lanes/ED2/n1/'; sys.path.insert(0,N); os.chdir(N)
ent,P,miss,B=pickle.load(open('pairs.pkl','rb'))
rd=lambda p:list(csv.DictReader(open(p,encoding='utf-8',errors='replace'),delimiter='\t',quoting=3))
op={r['target']:r for r in rd(S+'/lanes/ED2/ns0/OPEN.tsv') if r['status'].startswith('split')}
ad={r['address']:r for r in rd('ADDR.tsv')}
BY=collections.defaultdict(lambda:collections.defaultdict(set))
for (s,t),v in B.items(): BY[t][s]|=v
for a in ent:
    s=P.get(a+'#self')
    if s: BY[a][s].add('self')
pd={}
for k,f in(('F','FableWin.pdb'),('R','Ego_r.pdb'),('D','Ego_d.pdb')): h=open(S+'/pdb/debug tlc/'+f,'rb'); pd[k]=mmap.mmap(h.fileno(),0,access=mmap.ACCESS_READ)
def inp(n): return ''.join(k for k,m in pd.items() if m.find(n.encode()+b'\0')>=0)
G={}
for k in('06','12'):
    p='w/%s/grades.tsv'%k
    if os.path.exists(p):
        for l in open(p): q=l.split('\t'); G[q[0]]=q[1]
out=[]
for a in sorted(set(op)|{x for x in ad if ad[x]['kit'] in('C_ONE_06','C_ONE_12')}):
    r=ad.get(a,{}); st=r.get('name that stays',''); now=BY.get(a,{})
    nm=' || '.join('%s (%s)'%(s,' '.join(sorted(v)[:12])+(' +%d'%(len(v)-12) if len(v)>12 else '')) for s,v in sorted(now.items(),key=lambda z:-len(z[1])))
    rows=sorted(set().union(*[v for s,v in now.items() if s!=st] or [set()])); rows=sorted({a if x=='self' else x for x in rows})
    out.append([a,op.get(a,{}).get('status','not split at the tracker'),r.get('kit','- (not in the plan)'),r.get('kind',''),st,inp(st) if st else '','home' if a in ent else 'no row','self ok' if a in ent and P.get(a+'#self')==st else '',nm or op.get(a,{}).get('spellings',''),' '.join(rows),' '.join('%s:%s'%(x,G[x]) for x in rows if x in G),r.get('evidence','')])
with open(S+'/keep/ED6/TABLE.tsv','w') as f:
    f.write('\t'.join('address status plan_kit kind stays in_PDB(F=FableWin,R=Ego_r,D=Ego_d) home home_self names_now(rows) rows_to_change text_grade evidence_of_C'.split())+'\n')
    for r in out: f.write('\t'.join(r)+'\n')
c=collections.Counter((r[1],r[2],bool(r[5])) for r in out); print(len(out)); [print(v,k) for k,v in sorted(c.items(),key=str)]
