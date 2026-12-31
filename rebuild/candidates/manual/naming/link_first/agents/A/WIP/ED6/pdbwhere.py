"""pdbwhere.py NAME.. : data records of these names in the three PDB builds that we have an exe for, with address and first 4 bytes"""
import sys,os
A=sys.argv[1:]
for w in ('ego_r','fablewin'):
    sys.argv=['x',w,'0']; exec(open(os.path.dirname(os.path.abspath(__file__))+'/pdbdata.py').read().split("if __name__")[0])
    for nm in A:
        k=G.find(nm.encode()+b'\0'); r=set()
        while k>=0:
            t=struct.unpack_from('<H',G,k-12)[0]; o,s=struct.unpack_from('<IH',G,k-6)
            if t in(0x110c,0x110d,0x110e) and 1<=s<=len(SC): f=SC[s-1][4]+o; r.add((hex(t),hex(base+SC[s-1][2]+o),E[f:f+4].hex() if o<SC[s-1][3] else 'bss'))
            k=G.find(nm.encode()+b'\0',k+1)
        print(w,nm,sorted(r))
