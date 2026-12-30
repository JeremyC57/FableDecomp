"""acc.py MEMBER.. : access letters and offsets of a data member in the type records of the PDBs"""
import sys
exec(open('pdbx.py').read().split('for f in os')[0])
import struct,re
for f in ('Ego_r.pdb','FableWin.pdb'):
    b=open(D+f,'rb').read()
    for s in streams(b):
        for q in sys.argv[1:]:
            for m in re.finditer(re.escape(q.encode())+b'\0',s):
                for k in (2,4,6):
                    j=m.start()-k-8
                    if s[j:j+2]==b'\x0d\x15': print(f,q,'access',s[j+2]&3,'offset',s[m.start()-k:m.start()].hex()); break
