"""dwords of Fable.exe at the constants in question, every code place that reads 01253d40 / 01272580, and the table lines"""
import os,sys,struct,subprocess
src=open(os.environ['S']+'/keep/ED6/survey.py').read(); sys.argv=['x','/dev/null']; exec(src[:src.index('def one(p)')])
for a in(0x1238e00,0x1253d40,0x128f604,0x128f608,0x12b1eb8,0x1272580,0x1272584):
    b=rd(a,8); print('%08x'%a,b[:4].hex(),struct.unpack('<f',b[:4])[0],'as double',struct.unpack('<d',b)[0])
T=rd(0x401000,0x122d000-0x401000)
for a in(0x1253d40,0x1272580):
    p=struct.pack('<I',a); i=T.find(p); L=[]
    while i>=0: L.append('%08x (%s)'%(0x401000+i,T[i-2:i].hex())); i=T.find(p,i+1)
    print('%08x'%a,'read at',len(L),L[:20])
