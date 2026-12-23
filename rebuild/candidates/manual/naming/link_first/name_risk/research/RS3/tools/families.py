"""lists, per root class, the classes of my tables that the PDB describes"""
from block import *
T=R('TABLES.tsv'); fam=C.defaultdict(set); un=[]
for t in T:
    for a in va[t['table']]:
        c=chain(int(a,16)); n=cxx(c[0]) if c and c[1]==0 and c[0] else None
        if n and RVT(n): fam[chain_of(n)[-1]].add(n)
        else: un.append((t['table'],a,n))
if __name__=='__main__':
    print({k:len(v) for k,v in fam.items()}, sum(map(len,fam.values())),len(un))
    pickle.dump(dict(fam),open(ME+'fam.pkl','wb'))
