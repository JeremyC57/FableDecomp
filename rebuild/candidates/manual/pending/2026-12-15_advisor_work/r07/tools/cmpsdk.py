import sys, struct, re
obj=open(sys.argv[1],'rb').read(); exe=open(sys.argv[2],'rb').read()
m,ns,ts,ps,nsym,ohs,ch=struct.unpack_from('<HHIIIHH',obj,0)
secs=[]
for i in range(ns):
    o=20+ohs+40*i; name=obj[o:o+8]; vs,va,sz,praw,prel,pln,nrel,nln,chs=struct.unpack_from('<IIIIIIHHI',obj,o+8)
    secs.append((sz,praw,prel,nrel))
strtab=ps+18*nsym
def symname(o):
    n=obj[o:o+8]
    if n[:4]==b'\0\0\0\0': off=struct.unpack_from('<I',n,4)[0]; return obj[strtab+off:obj.index(b'\0',strtab+off)].decode()
    return n.rstrip(b'\0').decode()
# exe sections
pe=struct.unpack_from('<I',exe,0x3c)[0]; nsec=struct.unpack_from('<H',exe,pe+6)[0]; opt=struct.unpack_from('<H',exe,pe+20)[0]
esec=[]
for i in range(nsec):
    o=pe+24+opt+40*i; vs,va,rs,pr=struct.unpack_from('<IIII',exe,o+8); esec.append((va,vs,pr))
def rd(va,n):
    rva=va-0x400000
    for a,vs,pr in esec:
        if a<=rva<a+vs: return exe[pr+rva-a:pr+rva-a+n]
want={l.split()[1]:int(l.split()[0],16) for l in open(sys.argv[3]) if l.strip()}
i=0
while i<nsym:
    o=ps+18*i; name=symname(o); val,sec,typ,scl,aux=struct.unpack_from('<IhHBB',obj,o+8)
    for k,va in want.items():
        if name.startswith(k) and sec>0 and typ==0x20:
            sz,praw,prel,nrel=secs[sec-1]; b=bytearray(obj[praw:praw+sz]); r=bytearray(rd(va,sz))
            for j in range(nrel):
                ro,_,_=struct.unpack_from('<IIH',obj,prel+10*j)
                for q in range(4):
                    if ro+q<sz: b[ro+q]=0; r[ro+q]=0
            d=[j for j in range(sz) if b[j]!=r[j]]; print(f"{va:08x} {k:45s} size {sz:4d} ndiff {len(d)} first {[hex(x) for x in d[:6]]}")
    i+=1+aux
