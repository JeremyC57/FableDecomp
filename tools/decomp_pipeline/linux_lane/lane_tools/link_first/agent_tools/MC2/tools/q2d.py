#!/usr/bin/env python3
"""q2.py <addr> <src.cpp> [leaf] [-v] [--flags ...]: compile with verifier base flags, compare with retail bytes
read from the exe (extent from missing_code/REFERENCED.tsv end column, or --len N)."""
import sys, os, csv, struct
from pathlib import Path
W=os.environ["W"]; S=Path(os.environ["S"])
sys.path.insert(0, W+"/tools/decomp_pipeline")
import verify_and_land as V
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
d=open(os.environ["FABLE_EXE"],'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; oh=struct.unpack_from('<H',d,pe+20)[0]
secs=[]
for i in range(ns):
    o=pe+24+oh+40*i; vs,va,rs,ro=struct.unpack_from('<IIII',d,o+8); secs.append((0x400000+va,vs,ro))
def rd(a,n):
    for va,vs,ro in secs:
        if va<=a<va+vs: return d[ro+a-va:ro+a-va+n]
addr=sys.argv[1].lower().replace("0x","").zfill(8)
src=Path(sys.argv[2]).read_text(encoding="utf-8")
args=sys.argv[3:]; extra=[]
if "--flags" in args: i=args.index("--flags"); extra=args[i+1:]; args=args[:i]
verbose="-v" in args; args=[a for a in args if a!="-v"]
n=None
if "--len" in args: i=args.index("--len"); n=int(args[i+1],0); del args[i:i+2]
if n is None:
    for r in csv.DictReader(open(S/"missing_code"/"REFERENCED.tsv"),delimiter="\t"):
        if r["start"]==addr: n=int(r["end"],16)-int(addr,16)
retail=rd(int(addr,16),n)
leaf=args[0] if args else None
work=S/"p8_mc2"/"q"/addr; work.mkdir(parents=True,exist_ok=True)
e=V.env()
st,built,sec=V.parity_of(V.vc71(src),addr,leaf,retail,work,e,extra=tuple(extra))
print(addr,st,"retail",len(retail),"built",len(built or b""),"flags=",extra)
if st=="SRC_FAIL":
    cp=V.cl(["/nologo","/c"]+V.BASE_FLAGS+extra+[f"/Fo{work/(addr+'.obj')}",str(work/(addr+'.cpp'))],e)
    print(cp.stdout[-3000:],cp.stderr[-2000:])
elif not st.startswith(("MATCH","RELOCATION")) or verbose:
    md=Cs(CS_ARCH_X86,CS_MODE_32)
    C=int(os.environ.get("CODE","0"),0) or len(retail)
    a=[f"{i.address:04x} {i.mnemonic} {i.op_str}" for i in md.disasm(retail[:C],0)]
    b=[f"{i.address:04x} {i.mnemonic} {i.op_str}" for i in md.disasm((built or b"")[:C+64],0)]
    open(str(work/"r.lst"),"w").write("\n".join(a)); open(str(work/"b.lst"),"w").write("\n".join(b))
