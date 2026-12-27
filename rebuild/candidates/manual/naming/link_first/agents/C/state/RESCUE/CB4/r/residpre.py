# residpre.py KIT: landed rows outside the kit whose text spells Class::member of a name the kit takes away, and which have no census entry (respell_batch residual_ok would keep the table line)
import sys,os,re,subprocess
sys.path.insert(0,os.environ['N']); import census_pairs as CP
K=sys.argv[1]; I=f"{os.environ['L']}/in/{K}"; C=sys.argv[2] if len(sys.argv)>2 else os.environ['S']+'/census/cache'
rows=set(open(I+'/rows.txt').read().split()); ent=CP.catalog('.'); s2a={'rebuild/src/compiled/'+v['Source']:a for a,v in ent.items()}
X=set()
for l in open(I+'/HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[1]!=q[2]: X.add(q[1])
H={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
if os.path.exists(I+'/names.txt'):
    for l in open(I+'/names.txt'):
        a,_,n=l.strip().partition('=')
        if n and H.get(a) and H[a]!=n: X.add(H[a])
pats=set()
for x in X:
    d=subprocess.run(['llvm-undname',x],capture_output=True,text=True).stdout.strip().splitlines()
    m=(re.search(r'(\w+)::(~?\w+)\(',d[-1]) or re.search(r'(\w+)::(\w+)$',d[-1])) if d else None
    pats.add(r'\b%s::%s\b'%(m.group(1),m.group(2)) if m else re.escape(x))
open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/rp.pat','w').write('\n'.join(pats)+'\n')
h=subprocess.run(['grep','-rlE','-f','/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/rp.pat','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
A={s2a[f] for f in h if f in s2a}-rows
o,m=CP.pairs('.',C,A|rows,ent)
print(' '.join(sorted(m)))
print(K,'names',len(X),'hit rows',len(A),'without census entry',len(m),file=sys.stderr)
