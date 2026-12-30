"""enumof.py ENUMNAME: members of an enum by its LF_ENUM record (Ego_d.pdb and FableWin.pdb type records, raw)"""
import sys,struct,mmap,glob,re
for f in sorted(glob.glob('SCRATCH/pdb/debug tlc/*.pdb')):
    with open(f,'rb') as h: d=mmap.mmap(h.fileno(),0,access=mmap.ACCESS_READ)
    n=sys.argv[1].encode()
    for m in re.finditer(re.escape(n)+b'\0',d):
        o=m.start()-14
        if d[o:o+2]==b'\x07\x15': print(f[-12:],'LF_ENUM count',struct.unpack_from('<HHII',d,o+2)); break
