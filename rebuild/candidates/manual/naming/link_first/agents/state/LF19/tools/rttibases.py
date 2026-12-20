# rttibases.py VTABLE... : RTTI base-class chain (names, mdisp) and slot 18 of each vftable
import os,struct,sys
d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; oh=struct.unpack_from('<H',d,pe+20)[0]
secs=[]
for i in range(ns):
    o=pe+24+oh+40*i; vs,v,rs,ro=struct.unpack_from('<IIII',d,o+8); secs.append((v+0x400000,rs,ro))
def off(va):
    for v,rs,ro in secs:
        if v<=va<v+rs: return ro+va-v
def u32(va): return struct.unpack_from('<I',d,off(va))[0]
def name(td): o=off(td+8); return d[o:d.index(b'\0',o)].decode()
for a in sys.argv[1:]:
    vt=int(a,16); col=u32(vt-4); chd=u32(col+16); n=u32(chd+8); arr=u32(chd+12)
    bases=[]
    for i in range(n):
        bcd=u32(arr+4*i); bases.append('%s(+%d)'%(name(u32(bcd)),u32(bcd+8)))
    print('%08x slot18=%08x size?'%(vt,u32(vt+18*4)), ' : '.join(bases))
