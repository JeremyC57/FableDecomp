from lib import *
T={int(x,16):x for x in sys.argv[1:]}; e=exe(); d=e['d']
for vs,v,rs,ro in e['s']:
    for i in range(ro,ro+rs-4):
        w=struct.unpack_from('<I',d,i)[0]; va=0x400000+v+i-ro
        if w in T: print(T[w],'abs32 at %08x'%va)
        if d[i-1] in(0xe8,0xe9) and (va+4+w)&0xffffffff in T: print(T[(va+4+w)&0xffffffff],'%s at %08x'%({0xe8:'call',0xe9:'jmp'}[d[i-1]],va-1))
