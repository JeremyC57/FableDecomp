import sys,csv,glob,re,os,subprocess,collections
S=sys.argv[1]; OK={'agree_pdb','agree_std','agree_descriptive','generated_linkonly','agree_proc'}
base={}
for f in glob.glob('rebuild/candidates/manual/naming/link_first/LINK_BREAKING_OPEN.part*.tsv'):
    for r in csv.DictReader(open(f),delimiter='\t',quoting=csv.QUOTE_NONE):
        if r['group'][0] in '123': base[r['address'].lower()]=r['group'][0]
st={r['address'].lower():r['status'] for r in csv.DictReader(open(S+'/census/NAMES_r42.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE)}
fixed={a for a in base if st.get(a) in OK}; print('baseline',len(base),'open at census 42',len(base)-len(fixed),collections.Counter(base[a] for a in base if a not in fixed))
def moves(k):
    p=S+'/codex_review/kits/'+k+'/EXPECTED_MOVES.tsv'; out=set()
    if os.path.exists(p):
        for l in open(p).read().splitlines()[1:]:
            q=l.split('\t')
            if len(q)>2 and q[2] in OK: out.add(q[0].lower().replace('0x',''))
    return out
def grp(k): return 'B' if k.startswith('B_') else 'A'
tip='ec29a3fd27b046c1cb88b992058177757863e79a'
landed=[]
for l in open(S+'/landq.log'):
    m=re.search(r'(\S+) landed ([0-9a-f]{7,})',l)
    if m: landed.append((m.group(1),m.group(2)))
since=[]
for k,c in landed:
    if subprocess.run(['git','merge-base','--is-ancestor',c,tip],capture_output=True).returncode: since.append(k)
print('landed after census 42:',since)
new=set()
for k in since: new|={a for a in moves(k) if a in base and a not in fixed}
print('cleared since census 42',len(new)); openn={a for a in base if a not in fixed}-new; print('open now',len(openn))
q=subprocess.run(['python3',S+'/qedit.py','list'],capture_output=True,text=True).stdout.split()
Q=collections.defaultdict(set)
for k in q: Q[grp(k)]|={a for a in moves(k) if a in openn}
print('queued',{g:len(v) for g,v in Q.items()},{k:len(moves(k)&openn) for k in q if moves(k)&openn})
C={}
for f in glob.glob(S+'/p7_inflight/*.txt'):
    for l in open(f):
        m=re.match(r'^([0-9a-f]{8})\b',l)
        if m: C[m.group(1)]=os.path.basename(f)[:-4]
left=openn-Q['A']-Q['B']
print('left after queue',len(left),'by claim',collections.Counter(C.get(a,'-') for a in left))
bl={r['address'].lower() for r in csv.DictReader(open('rebuild/candidates/manual/naming/link_first/agents/B/B_LIST.tsv'),delimiter='\t')}
print('unclaimed in B band list',sum(1 for a in left if a not in C and a in bl))
print('B list rows',len(bl),'still open',len(bl&openn))
bs=set(re.findall(r'^([0-9a-f]{8})',open('rebuild/candidates/manual/naming/link_first/agents/B/STRONG_LIST.tsv').read(),re.M)); print('strong list',len(bs),'open',len(bs&openn))
fa=collections.Counter(grp(k) for k,_ in landed); print('kits landed in log',fa)
own=collections.Counter(); 
for k,_ in landed:
    for a in moves(k)&set(base): own[grp(k)]+=1
print('cleared items by kits in log',own)
