import csv,os,re,pickle,subprocess,glob,collections
S=os.environ['S']; os.environ
from lib3 import T
rd=lambda f:list(csv.DictReader(open(f),delimiter='\t',quoting=csv.QUOTE_NONE))
R={}
for r in rd('PROPOSALS.tsv'): R[r['address']]=dict(role='row',right=r['proposed'],v=r['verdict'])
for r in rd('NAME_FIXES.tsv'):
    if r['address'] not in R: R[r['address']]=dict(role='companion',right=r['right'],v='LEAD' if r['evidence'].find('LEAD')>=0 else ('PLACED' if 'PLACED' in r['evidence'] else 'PROVEN'))
ent,rec,rev,st=pickle.load(open(S+'/gen4/so/cidx.pkl','rb'))
B=collections.defaultdict(lambda:collections.defaultdict(list))
for a,r in rec.items():
    for s,q in r['binds']:
        if q in R: B[q][s].append(a)
cl=collections.defaultdict(list)
for f in glob.glob(S+'/p7_inflight/*.txt'):
    for l in open(f):
        m=re.match(r'\s*([0-9a-fA-F]{8})\b',l)
        if m: cl[m[1].lower()].append(os.path.basename(f)[:-4])
H=subprocess.run(['git','-C',S+'/wt_p2','grep','-inE','|'.join('0x'+a for a in R),'--','rebuild/include'],capture_output=True,text=True).stdout.splitlines()
hd=collections.defaultdict(set)
for l in H:
    f,n,t=l.split(':',2)
    for a in re.findall(r'0x([0-9a-f]{8})',t.lower()):
        if a in R: hd[a].add(f.replace('rebuild/include/',''))
pickle.dump((R,{k:dict(v) for k,v in B.items()},dict(cl),dict(hd)),open('bo.pkl','wb'))
for a in sorted(R):
    w=[(s,v) for s,v in B[a].items() if s!=R[a]['right']]
    print(a,R[a]['role'],R[a]['v'],'claimed:%s'%cl.get(a,'-'),'hdr:%s'%sorted(hd[a]) if a in hd else '', 'wrong-binders:',[ (s[:45],[x+('*'+','.join(cl[x]) if x in cl else '') for x in v]) for s,v in w])
