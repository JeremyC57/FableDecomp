"""opencall.py KIT... : callkit.py's outside callers with another name -> in/KIT/OPEN_CALLERS.tsv (caller, home, name bound now, new name of the home, later kit; the last column is filled from LATER below or left as 'none yet')"""
import sys,re,subprocess
import os; os.chdir(os.environ.get('TREE_AT_HEAD','/tmp/claude-0/s/912842151751/scratchpad/wt_coord'))   # never the build tree
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
sys.path.insert(0,L+'r')
from later import LATER
H=dict(l.split('\t')[:2] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l)
for K in sys.argv[1:]:
    rows=set(open(L+f'in/{K}/rows.txt').read().split()); n=dict(l.rstrip('\n').split('=',1) for l in open(L+f'in/{K}/names.txt') if '=' in l); n={a:x for a,x in n.items() if H.get(a)!=x}
    o=subprocess.run(['python3',L+'r/callnames.py',*sorted(n)],stdout=subprocess.PIPE,text=True,check=True); a=None; T=[]
    for l in o.stdout.split('\n'):
        m=re.match(r'([0-9a-f]{8}) call sites (\d+)',l)
        if m: a=m[1]; continue
        if '<-' not in l: continue
        k,w=l.strip().split(' <- ')
        if n[a][:170] in k.split(' | '): continue
        for x in w.split()[1:]:
            c=x[:8]
            if re.fullmatch('[0-9a-f]{8}',c) and c not in rows: T.append((c,a,k,n[a],LATER.get(c,'none yet')))
    for x in T:
        if x[2].startswith('NO CENSUS'): print(K,'compile and look by hand:',x)
    T=[x for x in T if not x[2].startswith('NO CENSUS')]
    p=L+f'in/{K}/OPEN_CALLERS.tsv'
    if os.path.exists(p): os.remove(p)
    if T: open(p,'w').write('caller\thome\tname_bound_now\tnew_name_of_home\tlater_kit\n'+''.join('\t'.join(t)+'\n' for t in sorted(T)))
    print(K,len(T),*[(t[0],t[1],t[2][:60],t[4]) for t in sorted(T)],sep='\n   ')
