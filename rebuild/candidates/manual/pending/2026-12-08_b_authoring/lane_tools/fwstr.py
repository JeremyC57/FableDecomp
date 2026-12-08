# print C strings (or UTF-16 with w prefix) at FableWin VAs (read-only helper)
import struct,sys
exe=open(sys.argv[1],'rb').read()
pe=struct.unpack_from('<I',exe,0x3c)[0]; nsec=struct.unpack_from('<H',exe,pe+6)[0]; opt=struct.unpack_from('<H',exe,pe+20)[0]
base=struct.unpack_from('<I',exe,pe+24+28)[0]
secs=[]
for i in range(nsec):
    o=pe+24+opt+40*i; vs,rva,rs,ro=struct.unpack_from('<IIII',exe,o+8); secs.append((base+rva,max(vs,rs),ro))
def off(a):
    for s,sz,ro in secs:
        if s<=a<s+sz: return ro+a-s
for x in sys.argv[2:]:
    w=x.startswith('w'); a=int(x.lstrip('w'),16); o=off(a)
    if w:
        e=o
        while exe[e:e+2]!=b'\0\0': e+=2
        print(x, exe[o:e].decode('utf-16le'))
    else:
        print(x, exe[o:exe.index(b'\0',o)].decode(errors='replace'))
