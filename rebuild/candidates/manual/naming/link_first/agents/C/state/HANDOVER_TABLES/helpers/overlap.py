"""overlap.py : rows and headers that stand in open kits of two builders (kits in agents/C/kits or SHIPPED are closed and left out)"""
import os,re,glob,collections
S='/tmp/claude-0/s/912842151751/scratchpad'; C=S+'/wt_coord/rebuild/candidates/manual/naming/link_first/agents/C'
done=set(l.split('\t')[0] for l in open(C+'/SHIPPED.tsv'))|set(os.listdir(C+'/kits'))-{'C_DISKFILE_1'}
K=collections.defaultdict(set)
def patch(b,k,f):
    for m in re.findall(r'^\+\+\+ b/(\S+)',open(f,errors='replace').read(),re.M):
        if m.startswith('rebuild/include/'): K[b,k].add(m[16:])
        elif m.startswith('rebuild/src/'): K[b,k].add(m[-12:-4])
for f in glob.glob(S+'/lanes/CB1/k/*.patch'):
    k=os.path.basename(f)[:-6]
    if '.' not in k: patch('CB1',k,f)
for d in glob.glob(S+'/lanes/CB2/r/*/'):
    if os.path.exists(d+'patch'): patch('CB2',os.path.basename(d[:-1]),d+'patch')
for b in ('CB3','CB4'):
    for d in glob.glob(f'{S}/lanes/{b}/in/*/'):
        for r in ('src','new','stage/rebuild/src'):
            for p,_,fs in os.walk(d+r):
                for f in fs:
                    if f.endswith('.cpp') and not f.endswith('_test.cpp'):
                        m=re.search(r'([0-9a-f]{8})\.cpp$',f); 
                        if m: K[b,os.path.basename(d[:-1])].add(m[1])
        for f in glob.glob(d+'*.patch'): patch(b,os.path.basename(d[:-1]),f)
# built kits that wait for their gate: every staged row, whoever built them (label GATE)
for d in glob.glob(S+'/codex_review/kits/*/'):
    k=os.path.basename(d[:-1])
    if k in done or not os.path.isdir(d+'stage'): continue
    own=[b for (b,n) in K if n==k]; b=own[0] if own else 'GATE'
    for p,_,fs in os.walk(d+'stage/rebuild/src'):
        for f in fs:
            m=re.search(r'([0-9a-f]{8})\.cpp$',f)
            if m: K[b,k].add(m[1])
    for l in open(d+'rows.txt') if os.path.exists(d+'rows.txt') else ():
        if re.fullmatch(r'[0-9a-f]{8}',l.strip()): K[b,k].add(l.strip())
W=collections.defaultdict(set)
for (b,k),v in K.items():
    if k in done or k.startswith(('_','from_','out','tmp')): continue
    for a in v: W[a].add((b,k))
open_=sorted((b,k,len(v)) for (b,k),v in K.items() if k not in done and not k.startswith(('_','from_','out','tmp')))
print('open kits',len(open_),' '.join(f'{b}:{k}({n})' for b,k,n in open_))
P=collections.defaultdict(list)
for a,s in W.items():
    if len({b for b,_ in s})>1: P[tuple(sorted(s))].append(a)
for s,a in sorted(P.items()): print(' + '.join(f'{b}:{k}' for b,k in s),'|',' '.join(sorted(a)))
