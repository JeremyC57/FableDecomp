#!/usr/bin/env python3
"""recread.py <file>: the packages of an input recording: frame, checksums (world, seed, camera, internal), mouse, events"""
import struct,sys
d=open(sys.argv[1],'rb').read(); print('version',d[:12].hex(),'size',len(d)); p=12; n=0
while p+36<=len(d):
    c,ts,a,b,e,f,mx,my,jx,jy=struct.unpack_from('<iiIIIIffff',d,p); p+=40
    ev=[struct.unpack_from('<iiiff',d,p+52*i+0x20) for i in range(c)]; p+=52*c; n+=1
    if n<=int(sys.argv[2]) if len(sys.argv)>2 else 1: print(n,'frame',ts,'world %08x seed %x cam %d internal %x'%(a,b,struct.unpack('i',struct.pack('I',e))[0],f),'mouse %.2f %.2f'%(mx,my),[(x[0],x[2]) for x in ev][:5])
print('packages',n,'left',len(d)-p)
