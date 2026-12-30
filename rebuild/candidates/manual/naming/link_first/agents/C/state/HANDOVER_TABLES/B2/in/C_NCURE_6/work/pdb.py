"""pdb.py NAME..: raw search of the three PDB files for an exact text (bytes); counts per file"""
import sys,mmap,glob
for p in sorted(glob.glob('SCRATCH/pdb/debug tlc/*.pdb')):
    f=open(p,'rb');m=mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ)
    for n in sys.argv[1:]:
        k=0;i=m.find(n.encode())
        while i>=0 and k<9:k+=1;i=m.find(n.encode(),i+1)
        print(p.split('/')[-1],k,n)
