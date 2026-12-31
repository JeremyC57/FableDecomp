"""need.py KIT ROWOUT : every landed row whose HEAD object binds an address of the plan KIT under a name other than the chosen one (hash apart). Source: the census cache entry of HEAD's text (whole cache is searched, not the plan's lists)."""
import sys,os,re,csv,glob,hashlib,collections,pickle
S=os.environ['S']; W=S+'/lanes/ED2/snap/'; K=sys.argv[1]; nn=lambda s: re.sub(r'\?A0x[0-9a-fA-F]{0,8}','?A0x',s)
CH=dict(l.rstrip('\n').split('\t')[:2] for l in open('choice.tsv') if '\t' in l); T={}
for r in csv.reader(open(S+'/keep/ED6/TABLE.tsv'),delimiter='\t',quoting=3):
    if len(r)>9 and r[2]==K: T[r[0]]=CH.get(r[0],r[4])
have={}
for d,_,f in os.walk(W+'rebuild/src/compiled'):
    for x in f:
        if x.endswith('.cpp'): have[x[-12:-4]]=d+'/'+x
C=collections.defaultdict(set)
for e in os.scandir(S+'/census/cache'): a,h=e.name.split('.')[:2]; C[a].add(h)
miss=[];w=collections.defaultdict(list);right=collections.Counter()
for a,p in have.items():
    if a not in C: miss.append(a); continue
    h=hashlib.sha1(open(p,'rb').read()).hexdigest()
    if h not in C[a]: miss.append(a); continue
    t=open(S+'/census/cache/%s.%s.tsv'%(a,h),encoding='latin1').read()
    for t_ in T:
        if t_ not in t.lower(): continue
        for l in t.split('\n'):
            q=l.split('\t')
            if len(q)>1 and q[1].lower().replace('0x','')==t_ or len(q)>2 and q[2].lower().replace('0x','')==t_:
                s=q[0] if q[1].lower().replace('0x','')==t_ else q[1]
                if nn(s)==nn(T[t_]): right[t_]+=1
                else: w[a].append((t_,s))
print('rows read',len(have)-len(miss),'no entry',len(miss)); open('/tmp/need_miss','w').write('\n'.join(miss)+'\n')
with open(sys.argv[2],'w') as f:
    for a in sorted(w): 
        for t_,s in sorted(set(w[a])): f.write('%s\t%s\t%s\t%s\n'%(a,t_,s,T[t_]))
print('rows with a wrong name',len(w)); print('addresses with no row that is wrong',[t for t in T if not any(t==x for v in w.values() for x,_ in v)]); print('no right user',[t for t in T if not right[t]][:60])
