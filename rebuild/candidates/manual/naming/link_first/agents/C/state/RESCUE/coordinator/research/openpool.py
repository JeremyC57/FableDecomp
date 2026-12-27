import csv,subprocess,os,glob,re,collections
S=os.environ['S'];R=S+'/wt_coord'
f=glob.glob(R+'/rebuild/candidates/manual/naming/link_first/agents/A/table_sweep_2026-12-24/ALL_FAULTY.tsv')[0]
ch=set(re.findall(r'([0-9a-f]{8})\.cpp',subprocess.run(['git','-C',R,'diff','--name-only','17bd819faf','HEAD','--','rebuild/src/compiled'],capture_output=True,text=True).stdout))
kit=collections.defaultdict(set)
landed=set(re.findall(r'C_[A-Z0-9_]+',open(S+'/log_seen499.txt').read())) if 0 else set()
for l in open(S+'/log_seen499.txt'):
    m=re.search(r'SHIPPED (\S+).*landed',l)
    if m: landed.add(m[1])
for p in glob.glob(S+'/codex_review/kits/*/rows.txt')+glob.glob(S+'/lanes/CB[1234]/k/*/rows.txt')+glob.glob(S+'/lanes/CB2/r/C_*/rows.txt')+glob.glob(R+'/rebuild/candidates/manual/naming/link_first/agents/A/WIP/ED4/*/rows.txt'):
    k=p.split('/')[-2]
    if k in landed or '_VAR_' in k or '_VBCOPY' in k: continue
    for a in re.findall(r'\b[0-9a-f]{8}\b',open(p,errors='replace').read().lower()): kit[a].add(k)
rows=list(csv.DictReader(open(f),delimiter='\t'))
cnt=collections.Counter();out=[]
for r in rows:
    w=re.findall(r'[0-9a-f]{8}',r['wrong_rows'].lower())
    if not w: continue
    left=[x for x in w if x not in ch]
    if not left: continue
    ks=set().union(*[kit[x] for x in left]); none=[x for x in left if not kit[x]]
    if none: out.append((r,none,ks))
    cnt['+'.join(sorted(ks)) if not none else 'NODRAFT']+=1
print(list(rows[0].keys()))
for k,v in cnt.most_common(40): print(v,k[:150])
with open(S+'/research/NODRAFT.tsv','w') as g:
    for r,n,ks in out: g.write('\t'.join([list(r.values())[0],list(r.values())[1][:60],','.join(n),'+'.join(sorted(ks))[:80]])+'\n')
print(len(out))
