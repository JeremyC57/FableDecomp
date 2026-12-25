"""block.py: which failed row or name holds back most input entries (from work/fix2, fn, del)"""
import csv,collections,pickle,glob,os,ren,verify,sys
R=ren.F.R if hasattr(ren,'F') else os.environ['S']+'/research/RS2/work/'
db,tr,slf,fin,L,d,tabs=ren.load(); T=db['tables']
Z={}
for k in('fix2','fn','del'):
    for p in glob.glob(R+k+'/*.pkl'):
        z=pickle.load(open(p,'rb')); a=os.path.basename(p)[:8]; o=Z.get(a); Z[a]=(z['ok'] or bool(o and o[0] and k=='fix2'),str(z.get('why') or (z.get('tried') or [''])[-1])[:150]) if not(k!='fix2' and a not in d) else o
        if k!='fix2' and z['ok']: Z[a]=(True,'')
c=collections.Counter(); tot=0
def bl(objs,ads):
    r={('row',o) for o in objs if not Z.get(o,(True,))[0]}|{('name',a) for a in ads if a in d and not Z.get(a,(False,))[0]}; return r
for x in csv.DictReader(open('../SLOTS.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
    for q in bl([x['object']],[x['retail_address']]): c[q]+=1
for x in csv.DictReader(open('../TABLES.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
    t=x['table']
    if t in T and t in tr:
        for q in bl([o for o,v in T[t]['verdict'].items() if v[0]!='right'],{s[0] for s in tr[t]['slots']}): c[q]+=1
for (k,a),n in c.most_common(int(sys.argv[1])): print(n,k,a,verify.territory(a),(d.get(a) or ('',''))[1][:90],'|',Z.get(a,(0,'not run'))[1])
