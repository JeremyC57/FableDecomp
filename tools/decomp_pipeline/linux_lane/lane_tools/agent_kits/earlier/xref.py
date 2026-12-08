# xref.py <addr...>: retail E8/E9 rel32 and imm32 (abs) references to each address, in .text; prints ref_site kind target
import sys,struct,os
d=open(os.environ["FABLE_EXE"],"rb").read()
pe=struct.unpack_from("<I",d,0x3c)[0]; ns=struct.unpack_from("<H",d,pe+6)[0]; oh=struct.unpack_from("<H",d,pe+20)[0]
sec=pe+24+oh; base=0x400000
tg={int(a,16) for a in sys.argv[1:]}
for i in range(ns):
    s=sec+40*i; name=d[s:s+8].rstrip(b"\0"); vs,va,rs,ro=struct.unpack_from("<IIII",d,s+8)
    blob=d[ro:ro+rs]
    for off in range(0,len(blob)-4):
        v=struct.unpack_from("<I",blob,off)[0]; site=base+va+off
        if v in tg: print(f"{site:08x}\tabs\t{v:08x}\t{name.decode()}")
        if name==b".text" and off>0 and blob[off-1] in (0xe8,0xe9):
            t=(site+4+v)&0xffffffff
            if t in tg: print(f"{site-1:08x}\t{'call' if blob[off-1]==0xe8 else 'jmp'}\t{t:08x}\t.text")
