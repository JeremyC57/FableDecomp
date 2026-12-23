import csv,os,sys,re,struct,collections as C
sys.path.insert(0,os.environ['S']+'/names')
S=os.environ['S'];O=S+'/lanes/LK2/out4/'
R=lambda p:list(csv.DictReader(open(p,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
mv=R(O+'cut/moved.tsv'); sh={r['name'] for r in R(O+'cut/shared.tsv')}
self={}
for l in open(S+'/lanes/LK2/lp4/self.tsv',errors='replace'):
    w=l.rstrip('\n').split('\t'); self.setdefault(w[0],w[1:])
print('self example',list(self.items())[:2])
cat=C.Counter(); pairs=C.defaultdict(C.Counter); objs=C.defaultdict(set)
for r in mv:
    k=('shared name' if r['name'] in sh else 'other', 'goes to __lk' if r['goes_to'].startswith('__lk') else 'named', r['why'])
    cat[k]+=1; pairs[k][(r['name'],r['goes_to'],r['retail'])]+=1; objs[k].add(r['object'])
for k,v in cat.most_common(): print(v,len(pairs[k]),'pairs',len(objs[k]),'objects',k)
k=('other','named',"row at the use's own address")
if k in pairs:
    for (a,b,c),n in pairs[k].most_common(40): print(n,c,a[:80],'=>',b[:80])
