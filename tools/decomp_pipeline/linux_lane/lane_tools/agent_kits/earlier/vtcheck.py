# vtcheck.py <obj> <Class(mangled part, e.g. CBonusItemDef)> <retail vtable hex> : compare the object's emitted ??_7<Class>@@6B@ slots
# (relocation symbols) with the retail vftable slots (target addresses -> names from reloc_bindings / labels_rtti_port / egor names).
# Prints one line per slot: OK / MISMATCH / UNNAMED, then a summary. Also prints the retail ??_G address (slot 0).
import sys,struct,os,collections
S=os.environ.get("S","/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad"); W=S+"/w23/wt_DEF50"
obj,cls,vt=sys.argv[1],sys.argv[2],int(sys.argv[3],16)
exe=os.environ.get("FABLE_EXE") or S+"/dl/game/Fable The Lost Chapters/Fable.exe"
d=open(obj,"rb").read()
nsec,=struct.unpack_from("<H",d,2); symoff,nsym=struct.unpack_from("<II",d,8)
strtab=symoff+nsym*18
def nm(o):
    r=d[o:o+8]
    if r[:4]==b"\0\0\0\0": off,=struct.unpack_from("<I",r,4); e=d.index(b"\0",strtab+off); return d[strtab+off:e].decode()
    return r.rstrip(b"\0").decode()
syms={}; i=0; byname={}
while i<nsym:
    o=symoff+i*18; n=nm(o); val,sec,typ,scl,aux=struct.unpack_from("<IhHBB",d,o+8)
    syms[i]=n; byname.setdefault(n,[]).append((sec,val,scl)); i+=1+aux
vsym=f"??_7{cls}@@6B@"
defs=[x for x in byname.get(vsym,[]) if x[0]>0]
if not defs: print("NO VFTABLE in object:",vsym); sys.exit(2)
sec,val,_=defs[0]; so=20+(sec-1)*40
size,ptr,rptr,_,nrel=struct.unpack_from("<IIIIH",d,so+16)
rel={}
for k in range(nrel):
    ro,si,ty=struct.unpack_from("<IIH",d,rptr+k*10); rel[ro]=syms[si]
nslots=(size-val)//4
# retail
e=open(exe,"rb").read(); pe,=struct.unpack_from("<I",e,0x3c); ns,=struct.unpack_from("<H",e,pe+6); oh,=struct.unpack_from("<H",e,pe+20)
st=pe+24+oh; base=0x400000
def rd(va):
    for k in range(ns):
        vs,vaddr,rs,rp=struct.unpack_from("<IIII",e,st+k*40+8)
        if vaddr<=va-base<vaddr+max(vs,rs): return struct.unpack_from("<I",e,rp+va-base-vaddr)[0]
names=collections.defaultdict(set)
for l in open(W+"/rebuild/oracles/reloc_bindings.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>=2: names[q[1].lower()].add(q[0])
for l in open(W+"/ghidra_out/labels_rtti_port.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>=2: names[q[0].lower()].add(q[1])
bad=0; un=0
for s in range(nslots):
    ours=rel.get(val+4*s,"?"); t=rd(vt+4*s); tn=names.get("%08x"%t,set())
    if ours in tn: st_="OK"
    elif not tn: st_="UNNAMED"; un+=1
    else: st_="MISMATCH"; bad+=1
    if st_!="OK" or "-v" in sys.argv: print(f"slot {s:2} {st_:8} retail {t:08X} {sorted(tn)[:2]} ours {ours}")
print(f"SUMMARY {cls} slots {nslots} mismatch {bad} unnamed {un} retail_G {rd(vt):08X}")
