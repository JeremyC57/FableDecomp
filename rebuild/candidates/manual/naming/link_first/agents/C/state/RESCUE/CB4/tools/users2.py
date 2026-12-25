# users2.py KIT: landed users outside the kit (reloc_bindings + census pairs in $FC) that call a row of the kit by another name than its new one
import sys,os
sys.path.insert(0,os.environ['N']); import census_pairs as CP
I=os.environ['L']+'/in/'+sys.argv[1]+'/'; R=open(I+'rows.txt').read().split(); N=dict(l.strip().split('=',1) for l in open(I+'names.txt') if '=' in l)
H={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
import re
for r in R:
    f=re.findall(r'^// *Leaf: *(\S+)',open(I+'src/'+r+'.cpp').read(),re.M)
    if r not in N and f and '@' in f[0]: H.setdefault(r,f[0])
P,m=CP.pairs('.',os.environ.get('FC') or os.environ['S']+'/census/cache')
U={}
for a,v in P.items():
    if '#' in a or a in R: continue
    for s,t in v:
        if t in R and s!=(N.get(t) or H.get(t)): U.setdefault((t,s),set()).add(a)
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and q[1] in R and q[2] not in R and q[0]!=(N.get(q[1]) or H.get(q[1])): U.setdefault((q[1],q[0]),set()).add(q[2])
for (t,s),a in sorted(U.items()): print(t,' '.join(sorted(a)),s[:150],'| new',(N.get(t) or H.get(t) or '?')[:150])
print('users',len(U),'rows without census',len(m))
