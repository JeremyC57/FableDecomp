"""pdbstr.py NAME.. : how often the mangled name (a plain substring) stands in the bytes of each of the three PDBs"""
import sys,glob,mmap
P=sorted(glob.glob('/tmp/claude-0/s/912842151751/scratchpad/pdb/**/*.pdb',recursive=True))
F=[open(p,'rb') for p in P]; M=[(p.split('/')[-1],mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ)) for p,f in zip(P,F)]
for n in sys.argv[1:]:
    b=n.encode(); o=[]
    for f,m in M:
        i=m.find(b); o.append('%s=%d'%(f,i>=0))
    print(n[:90],*o)
