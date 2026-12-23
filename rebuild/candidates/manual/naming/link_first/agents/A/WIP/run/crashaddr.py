#!/usr/bin/env python3
"""crashaddr.py <build.map> <offset or address, hex> ... : the function of the build and its row in Fable.exe; an offset below 0x400000 or an 'Exception Offset' gets the image base added"""
import re,sys,bisect
M=[]
for l in open(sys.argv[1],errors='replace'):
    m=re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(.*)$',l)
    if m: M.append((int(m[2],16),m[1],m[3].split()[-1]))
M.sort(); K=[x[0] for x in M]
for a in sys.argv[2:]:
    for v in {int(a,16),int(a,16)+0x400000}:
        i=bisect.bisect_right(K,v)-1
        if i>=0 and v-K[i]<0x8000 and 0x401000<=v<0x12f8000: print('%08x = %s +0x%x  object %s'%(v,M[i][1][:110],v-K[i],M[i][2]))
