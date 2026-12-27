import csv,os,glob,re,collections,subprocess
S=os.environ['S'];R=S+'/wt_coord'
ais=set()
for k in 'C_AISTATE_1 C_AISTATE_2 C_AISTATE_3 C_AISTATE_5'.split():
    for p in glob.glob(S+'/lanes/CB2/r/%s/*'%k):
        if os.path.isfile(p) and os.path.getsize(p)<200000: ais|=set(re.findall(r'\b00(?:8f|90)[0-9a-f]{4}\b',open(p,errors='replace').read().lower()))
    for d in ('e','patches'):
        for p in glob.glob(S+'/lanes/CB2/r/%s/%s/*'%(k,d)): ais|=set(re.findall(r'00(?:8f|90)[0-9a-f]{4}',p.lower()))
nm={}
for l in open(R+'/rebuild/oracles/self_symbols.tsv'):
    p=l.split('\t'); nm[p[0].lower()]=p[1]
f=glob.glob(R+'/rebuild/candidates/manual/naming/link_first/agents/A/table_sweep_2026-12-24/ALL_FAULTY.tsv')[0]
T={}
for r in csv.DictReader(open(f),delimiter='\t'): T[r['wrong_rows'].lower().strip()]=r
c=collections.Counter();o=open(S+'/research/NODRAFT2.tsv','w')
nod=[l.rstrip('\n').split('\t')[2] for l in open(S+'/research/NODRAFT.tsv')]
ch=set(re.findall(r'([0-9a-f]{8})\.cpp',subprocess.run(['git','-C',R,'diff','--name-only','17bd819faf','HEAD','--','rebuild/src/compiled'],capture_output=True,text=True).stdout))
for r in csv.DictReader(open(f),delimiter='\t'):
    w=[x for x in re.findall(r'[0-9a-f]{8}',r['wrong_rows'].lower()) if x not in ch]
    if ','.join(w) not in nod or not w: continue
    if all(x in ais for x in w): c['AISTATE drafts']+=1; continue
    a=w[0]; g='script 00CD+' if a>='00cc0000' else 'range '+a[:4]
    c[g]+=1; o.write('\t'.join([r['table'],r['name'][:70],r['fault'],','.join(w[:6])+('..%d'%len(w) if len(w)>6 else '')])+'\n')
for k,v in sorted(c.items()): print(v,k)
