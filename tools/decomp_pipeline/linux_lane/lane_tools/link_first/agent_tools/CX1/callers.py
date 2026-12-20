import os,sys,struct
d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; so=struct.unpack_from('<H',d,pe+20)[0]
sh=pe+24+so; base=0x400000
for k in range(ns):
    nm,vs,va,rs,ro=struct.unpack_from('<8sIIII',d,sh+40*k)
    if nm.startswith(b'.text'): tva,tro,trs=va,ro,rs
import array
for a in sys.argv[1:]:
    t=int(a,16); hits=[]
    for i in range(tro,tro+trs-5):
        if d[i] in (0xE8,0xE9):
            r=struct.unpack_from('<i',d,i+1)[0]; src=base+tva+(i-tro)
            if src+5+r==t: hits.append(hex(src))
    print(a,len(hits),hits[:12])
