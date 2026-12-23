#!/usr/bin/env python3
"""pk.py <rec.dat> [from [to]]: the packages: index, frame, checksum of the world, mouse, events"""
import struct,sys
d=open(sys.argv[1],'rb').read(); o=12; i=0; a=int(sys.argv[2]) if len(sys.argv)>2 else 0; b=int(sys.argv[3]) if len(sys.argv)>3 else 1<<30
while o+40<=len(d):
    n,f=struct.unpack_from('<ii',d,o); h=struct.unpack_from('<IIIIffff',d,o+8); ev=[struct.unpack_from('<13I',d,o+40+52*k) for k in range(n)]; o+=40+52*n
    if a<=i<b: print(i,f,'%08x'%h[0],['%.3f'%x for x in h[4:8]],[' '.join('%x'%x for x in e) for e in ev][:3])
    i+=1
