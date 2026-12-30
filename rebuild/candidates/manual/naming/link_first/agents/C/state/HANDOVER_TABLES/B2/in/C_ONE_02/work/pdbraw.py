"""pdbraw.py SYMBOL..|@FILE : raw search of each decorated name (whole, zero behind it) in the three PDB files"""
import os,sys,glob
L=[]
for x in sys.argv[1:]: L+=open(x[1:]).read().split() if x[0]=='@' else [x]
F=sorted(glob.glob(os.environ['S']+'/pdb/debug tlc/*.pdb')); R={s:[] for s in L}
for p in F:
    b=open(p,'rb').read(); n=os.path.basename(p)[:-4]
    for s in L:
        if b.find(b'\0'+s.encode()+b'\0')>=0 or b.find(s.encode()+b'\0')>=0: R[s].append(n)
    del b
for s in L: print(' '.join(R[s]) or 'NONE',s,sep='\t')
