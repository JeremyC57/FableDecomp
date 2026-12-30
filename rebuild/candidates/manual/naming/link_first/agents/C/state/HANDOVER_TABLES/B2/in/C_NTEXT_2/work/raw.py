"""raw.py REGEX..: every symbol text that fits, in the three PDB files"""
import sys,re,mmap,glob
for r in sys.argv[1:]:
    for f in sorted(glob.glob('SCRATCH/pdb/debug tlc/*.pdb')):
        with open(f,'rb') as h: d=mmap.mmap(h.fileno(),0,access=mmap.ACCESS_READ)
        s=sorted({m[0].rstrip(b'\0').decode('latin-1') for m in re.finditer(r.encode()+rb'\0',d)}); print(f[-12:],r,len(s),*s[:12],sep=' | ')
