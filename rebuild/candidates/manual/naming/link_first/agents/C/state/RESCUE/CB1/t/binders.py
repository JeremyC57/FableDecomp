# binders.py ADDR...: landed rows that bind each address at HEAD (census), with the names
import json,os,sys,collections
L=os.environ['L']; P=json.load(open(L+'/pm/head_pairs.json'))['pairs']; A=set(sys.argv[1:]); R=collections.defaultdict(list)
for k,v in P.items():
    if k.endswith('#self'): continue
    for n,t in v:
        if t in A: R[t].append((k,n))
for a in sys.argv[1:]:
    print(a,P.get(a+'#self')); [print('    ',k,n[:110]) for k,n in sorted(set(R[a]))]
