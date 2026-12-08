# bytecmp.py <obj> <symbol> <retail addr hex> <len>: raw byte compare of a COFF function vs retail, relocation fields masked
import sys,struct,os
obj,sym,addr,L=sys.argv[1],sys.argv[2],int(sys.argv[3],16),int(sys.argv[4])
d=open(obj,"rb").read()
nsec,=struct.unpack_from("<H",d,2); symoff,nsym=struct.unpack_from("<II",d,8); strtab=symoff+nsym*18
def nm(o):
    r=d[o:o+8]
    if r[:4]==b"\0\0\0\0": off,=struct.unpack_from("<I",r,4); e=d.index(b"\0",strtab+off); return d[strtab+off:e].decode()
    return r.rstrip(b"\0").decode()
i=0;hit=None
while i<nsym:
    o=symoff+i*18; n=nm(o); val,sec=struct.unpack_from("<Ih",d,o+8); aux=d[o+17]
    if n==sym and sec>0: hit=(val,sec)
    i+=1+aux
val,sec=hit; sh=20+(sec-1)*40
size,ptr,rel,_,nrel=struct.unpack_from("<IIIIH",d,sh+16)
body=d[ptr+val:ptr+size]
mask=set()
for k in range(nrel):
    va,_,_=struct.unpack_from("<IIH",d,rel+10*k)
    for j in range(4): mask.add(va+j-val)
exe=open(os.environ["FABLE_EXE"],"rb").read()
pe=struct.unpack_from("<I",exe,0x3c)[0];n=struct.unpack_from("<H",exe,pe+6)[0];opt=struct.unpack_from("<H",exe,pe+20)[0];so=pe+24+opt
for s in range(n):
    _,vs,va2,rs,ro=struct.unpack_from("<8sIIII",exe,so+40*s)
    if va2<=addr-0x400000<va2+rs: r=exe[ro+addr-0x400000-va2:][:L]
bad=[j for j in range(min(L,len(body))) if j not in mask and body[j]!=r[j]]
print(f"new {len(body)} v retail {L}; diffs {len(bad)}", ("first at +0x%x"%bad[0]) if bad else "")
