"""pdbname.py: homes whose standing name is in no PDB, but a PDB name set has names with the same class and function word (of the landed name, a used name or the row's file name)"""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
import decide as DC
if __name__=='__main__':
    pdb=DC.NS.pdb_sets(); IX=C.defaultdict(set)
    for s in pdb:
        m=re.match(r'\?(\w+)@((?:\w+@)+)',s)
        if m: IX[m[1],m[2].split('@')[0]].add(s)
    E=entries(); ent=CP.catalog(W); H=C.defaultdict(list)
    for r in tsv(T+'/tmp/decide.tsv'): H[r['home']].append(r)
    n=0; out=[]
    for h,L in H.items():
        if pdb.get(L[0]['N']): continue
        K=set()
        for s in [L[0]['P']]+[r['X'] for r in L]:
            m=re.match(r'\?(\w+)@((?:\w+@)+)',s)
            if m: K.add((re.sub(r'_00\w{6}$','',m[1]),re.sub('_(Methods|Retail)$|Methods$','',m[2].split('@')[0])))
        b=os.path.basename(src(ent,h))[:-13]; m=re.match(r'(\w+?)_(\w+)$',b)
        if m: K.add((m[2],m[1]))
        c=set().union(*[IX.get(k,set()) for k in K]) if K else set()
        if c: n+=1; out.append((h,L[0]['N'],sorted(c)))
    for h,N,c in out: print(h,N[:130],'\n      ',' | '.join(x[:150] for x in c[:4]),len(c))
    print(n)
