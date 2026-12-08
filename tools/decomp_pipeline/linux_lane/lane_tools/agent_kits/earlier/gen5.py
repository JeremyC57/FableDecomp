# gen5.py <batch dir> : R1 implicit-ctor inline def Alloc rows from <batch>/cfg.py (ROWS: addr, defines, includes, notes?, raw?, header?)
import sys,os,json,csv,importlib.util
S=os.environ["S"]; W=S+"/w23/wt_DEF32"; A=S+"/w23/agentDEF32"
bd=sys.argv[1]
spec=importlib.util.spec_from_file_location("cfg",bd+"/cfg.py"); cfg=importlib.util.module_from_spec(spec); spec.loader.exec_module(cfg)
pool={r["address"]:r for r in csv.DictReader(open("/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_DEF.tsv"),delimiter="\t")}
names={}
for f,k in (("egor_pdb_names.tsv","Ego_r.pdb"),("fablewin_pdb_names.tsv","FableWin.pdb")):
    for l in open(f"{W}/ghidra_out/{f}",errors="replace"):
        q=l.rstrip("\n").split("\t")
        if len(q)>1: names.setdefault(q[1],set()).add(k)
def src(sym):
    s=names.get(sym,set()); return " + ".join(sorted(s)) if len(s)==2 else (f"{next(iter(s))} name set only: one PDB" if s else "NO PDB NAME-SET ENTRY")
BASE={"0044c0c0":("CSubDefClassBase","??0CSubDefClassBase@@QAE@XZ"),"00430370":("CParentDefClassBase","??0CParentDefClassBase@@QAE@XZ"),"006772d0":("CThingBaseDef","??0CThingBaseDef@@QAE@XZ")}
import struct
_e=open(S+"/dl/game/Fable The Lost Chapters/Fable.exe","rb").read(); _pe=struct.unpack_from("<I",_e,0x3c)[0]; _ns=struct.unpack_from("<H",_e,_pe+6)[0]; _oh=struct.unpack_from("<H",_e,_pe+20)[0]
def rdb(va,n):
    for k in range(_ns):
        vs,vaddr,rs,rp=struct.unpack_from("<IIII",_e,_pe+24+_oh+k*40+8)
        if vaddr<=va-0x400000<vaddr+max(vs,rs): o=rp+va-0x400000-vaddr; return _e[o:o+n]
def pushsize(a):
    b=rdb(int(a,16),8); i=1 if b[0]==0x56 else 0
    if b[i]==0x6a: return b[i+1]
    if b[i]==0x68: return struct.unpack_from("<I",b,i+1)[0]
    sys.exit("no push at "+a)
os.makedirs(bd+"/src",exist_ok=True); os.makedirs(bd+"/test",exist_ok=True)
auth=[]; rows=[]
for r in cfg.ROWS:
    a=r["addr"].lower(); p=pool[a]; cls=p["class"]; short=cls.split("::")[-1]
    size=pushsize(a); L=int(r.get("length") or p["length"]); vt=p["vtable"].upper()
    bname,bsym=BASE.get(p["callees"],("?","?"))
    leaf="?Alloc@"+"@".join(reversed(cls.split("::")))+"@@SIPAVCDefClassBase@@XZ"
    csym="??0"+"@".join(reversed(cls.split("::")))+"@@QAE@XZ"
    X=[]
    X.append(f"// {cls}::Alloc() -- the def factory: new {short} (operator new 0x00BFEA1A, 0x{size:X} bytes) with the compiler-generated default constructor inlined")
    X.append(f"// Leaf: {leaf}")
    X.append(f"// Retail: Fable.exe @ 0x{a.upper()}, {L} bytes, static __fastcall, plain `ret`. Identity: {leaf} ({src(leaf)}); vftable 0x{vt}")
    X.append(f"//   (RTTI {p['vtable_rtti']} : {p['family_root']}); push 0x{size:X} = sizeof({short}) ({r.get('sizesrc','header assert' if not r.get('decl') else 'row assert')}).")
    if r.get("shape")=="tailjmp":
        X[0]=f"// {cls}::Alloc() -- the def factory: new {short} (operator new 0x00BFEA1A, 0x{size:X} bytes), then a tail jump to the compiler-generated default constructor 0x{p['callees'].upper()}"
        X.append(f"// Shape: `return new {short};` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).")
        X.append(f"// Callee: {short}::{short}() 0x{p['callees'].upper()} ({csym}, {src(csym)}), the landed implicit-ctor row ({r['ctorrow']}) built from this header.")
        X.append(f"// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark {short}'s default ctor compiler-generated, so no ctor is declared;")
        X.append(f"//   VC7.1 /Os keeps the implicit ctor out of line here (as retail) and emits its COMDAT, the same one the landed ctor row grades on.")
    else:
        X.append(f"// Shape: `return new {short};` -- the new-expression's null test, then the inlined implicit ctor: {bname}::{bname}() 0x{p['callees'].upper()}")
        X.append(f"//   ({bsym}, {src(bsym)}; landed row) on the block, then the {short} vftable store (/Os: `pop ecx`).")
        X.append(f"// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark {short}'s default ctor compiler-generated, so no ctor is declared; VC7.1")
        X.append(f"//   expands the implicit one here as retail did and emits its COMDAT {csym} ({src(csym)}), the retail out-of-line copy.")
    for n in r.get("notes",[]): X.append("// "+n)
    for d in ["FABLE_RETAIL_CCHARSTRING","FABLE_RETAIL_CDEFSTRINGTABLE","FABLE_RETAIL_DEF_CLASS_BASE"]+r["defines"]: X.append(f"#define {d}")
    for i in ["fable_string.h"]+r["includes"]: X.append(f'#include "{i}"')
    X.append('#pragma optimize("s",on)')
    X.append('// (the size pragma follows the includes, so the shared headers\' inline COMDATs keep the command-line /O2, as retail\'s copies)')
    for d in r.get("decl",[]): X.append(d.replace("SIZE","0x%X"%size))
    X.append("")
    X.append(f"CDefClassBase* FABLE_FASTCALL {cls}::Alloc()")
    X.append("{"); X.append(f"    return new {cls};"); X.append("}")
    s="\n".join(X)+"\n"
    if r.get("raw"): s=r["raw"]
    test=f"""#include <cstdio>
static int g_ctor = 0;
struct Base {{ virtual ~Base() {{}} }};
{"#pragma pack(push, 1)" if size%4 else ""}
struct D : Base {{ D() {{ ++g_ctor; }} char pad[0x{size-4:x}]; }};
{"#pragma pack(pop)" if size%4 else ""}
static Base* Alloc() {{ return new D; }}
int main()
{{
    Base* b = Alloc(); if (!b || g_ctor != 1 || sizeof(D) != 0x{size:x}) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}
    delete b;
    std::printf("{a}_TEST PASS\\n");
    return 0;
}}
"""
    mod=cls.replace("::","")
    fn=f"{mod}_Alloc_{a}"
    open(f"{bd}/src/{fn}.cpp","w").write(s); open(f"{bd}/test/{fn}_test.cpp","w").write(test)
    auth.append({"address":a,"module":mod,"name":"Alloc","source_cpp":s,"test_cpp":test,"pass_pattern":f"{a}_TEST PASS","leaf":leaf})
    rows.append((a,mod,"Alloc",L))
json.dump({"result":{"authored":auth}},open(bd+"/payload.json","w"),indent=1)
with open(bd+"/rows.tsv","w") as f:
    f.write("address\tmodule\tname\tlength\n")
    for x in rows: f.write("\t".join(map(str,x))+"\n")
print("wrote",len(rows),"rows")
