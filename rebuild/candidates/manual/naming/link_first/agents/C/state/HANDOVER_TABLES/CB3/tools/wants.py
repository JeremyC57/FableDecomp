# wants.py: homes that class tables of the drafts need under another name (from uc/*.try.tsv): address, name wanted by the tables (PDB), name at HEAD, tables rows
import os,re,collections
L=os.environ['L']; H=collections.OrderedDict()
done=set(open(L+'/in/C_TABFN_1/rows.txt').read().split()); later=set(re.findall(r'\b[0-9a-f]{8}\b',open(L+'/uc/fn_later.txt').read()))
for k in ('ctc1','act1','ui1'):
    p=f'{L}/uc/{k}.try.tsv'
    if not os.path.exists(p): continue
    for l in open(p):
        c=l.rstrip('\n').split('\t')
        for m in re.finditer(r'\d+ BAD (\w{8}) (\S+) want ([^ ;|]+)',' '.join(c[5:])):
            if m[2].startswith(('??_','?v00@')): continue
            H.setdefault(m[1],(m[2],m[3],[]))[2].append(c[0])
o=open(L+'/uc/wants.tsv','w')
for a,(n,w,r) in sorted(H.items()): o.write('\t'.join([a,'TABFN_1' if a in done else 'later' if a in later else '',n,w,' '.join(sorted(set(r)))])+'\n')
print(len(H),sum(a in done for a in H),sum(a in later for a in H))
