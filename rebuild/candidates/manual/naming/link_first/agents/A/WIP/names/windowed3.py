#!/usr/bin/env python3
"""windowed.py <in.exe> <out.exe>: a test copy whose full screen flag (retail 0x0137544A) starts as 0; the flag's place is read from the row of the front end's Run"""
import struct,sys,os
S=os.environ['S'];b=bytearray(open(sys.argv[1],'rb').read());r=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
def secs(d):
    pe=struct.unpack_from('<I',d,0x3c)[0];n=struct.unpack_from('<H',d,pe+6)[0];o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
    return [struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def off(s,va):
    for vs,v,rs,po in s:
        if v<=va-0x400000<v+rs: return po+va-0x400000-v
SB,SR=secs(b),secs(r); rows={l.split('\t')[0]:l.split('\t')[1] for l in open(S+'/lanes/LK2/exe_third/check/rows.tsv')}
V=set()
for row,use in ((0x42ec7c,0x42ed4b),(0x4138d0,0x413c44)):
    assert struct.unpack_from('<I',r,off(SR,use))[0]==0x137544a
    V.add(struct.unpack_from('<I',b,off(SB,int(rows['%08x'%row],16)+use-row))[0])
assert len(V)==1,V; v=V.pop(); o=off(SB,v); print('flag in the build at %08x, value %d'%(v,b[o])); assert b[o]==1
b[o]=0; open(sys.argv[2],'wb').write(b)
