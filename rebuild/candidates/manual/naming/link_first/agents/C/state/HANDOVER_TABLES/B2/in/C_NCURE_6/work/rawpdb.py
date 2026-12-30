import mmap,glob,re
I='SCRATCH/lanes/CB3/in/C_NCURE_6/';rows=open(I+'rows.txt').read().split()
lf={r:re.search(r'^// Leaf: *(\S+)',open(I+'src/%s.cpp'%r,encoding='latin1').read(),re.M)[1] for r in rows}
P={p.split('/')[-1]:p for p in glob.glob('SCRATCH/pdb/debug tlc/*.pdb')}
FH={k:open(p,'rb') for k,p in P.items()};M={k:mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) for k,f in FH.items()}
o=open('SCRATCH/lanes/CB3/nc6/rawpdb.tsv','w')
print(list(P))
for r in rows:
    n=re.split(r'\?A0x[0-9a-f]{8}',lf[r])[0].encode()+(b'\0' if '?A0x' not in lf[r] else b'')
    v=[k.split('.')[0] for k in('Ego_r.pdb','Ego_d.pdb','FableWin.pdb') if k in M and M[k].find(n)>=0]
    o.write(r+'\t'+','.join(v)+'\t'+lf[r]+'\n');print(r,v)
