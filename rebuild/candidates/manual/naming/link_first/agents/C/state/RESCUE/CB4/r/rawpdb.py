"""rawpdb.py FILE|NAME...: in which raw PDB files a decorated name stands (NUL-terminated public name). Output is printed only."""
import sys,glob,mmap,os
P=[p for p in glob.glob('/tmp/claude-0/s/912842151751/scratchpad/pdb/**/*.pdb',recursive=True)]
N=[]
for a in sys.argv[1:]: N+=[l.strip().split('=',1)[-1] for l in open(a)] if os.path.exists(a) else [a]
M=[]
for p in P: f=open(p,'rb'); M.append((os.path.basename(p),mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ)))
for n in N:
    if n: print(n[:110],' '.join(b for b,m in M if m.find(n.encode()+b'\0')>=0) or 'NONE')
