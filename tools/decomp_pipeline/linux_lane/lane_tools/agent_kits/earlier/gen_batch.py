# gen_batch.py <batch dir> : reads <batch>/cfg.py (ROWS list of dicts) and writes src/, test/, rows.tsv, payload.json
import sys,os,json,csv,importlib.util,struct
S=os.environ["S"]; W=S+"/w23/wt_DEF32"
bd=sys.argv[1]
spec=importlib.util.spec_from_file_location("cfg",bd+"/cfg.py"); cfg=importlib.util.module_from_spec(spec); spec.loader.exec_module(cfg)
kind={l.split("\t")[0]:l.rstrip("\n").split("\t") for l in open(S+"/w23/agentDEF32/gen/pdb_summary.tsv")}
pool={r["address"]:r for r in csv.DictReader(open("/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_DEF.tsv"),delimiter="\t")}
os.makedirs(bd+"/src",exist_ok=True); os.makedirs(bd+"/test",exist_ok=True)
auth=[]; rows=[]
for r in cfg.ROWS:
    a=r["addr"].lower(); p=pool[a]; cls=p["class"]; short=cls.split("::")[-1]
    size=int(p["alloc_size"],16); ctor=p["callees"].upper(); L=int(p["length"])
    leaf=r.get("leaf") or ("?Alloc@"+"@".join(reversed(cls.split("::")))+"@@SIPAVCDefClassBase@@XZ")
    qual=cls
    lines=[]
    lines.append(f"// {qual}::Alloc() -- the def factory: new {short} (operator new 0x00BFEA1A, 0x{size:X} bytes), then a tail jump to the out-of-line default constructor 0x{ctor} when the block is not null")
    lines.append(f"// Leaf: {leaf}")
    if r.get("os",True) and not r.get("pragma_after"): lines.append('#pragma optimize("s",on)')
    lines.append(f"// Retail: Fable.exe @ 0x{a.upper()}, {L} bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb {leaf};")
    lines.append(f"//   push 0x{size:X} = sizeof({short}) ({r.get('sizesrc','header assert' if p['size_check']=='ok' else 'retail push; the header asserts no size')}). Shape: `return new {short};` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx" + (" (/Os: `pop ecx`)." if r.get("os",True) else " (/O2: `add esp,4`; no size pragma)."))
    k=kind[a]; csym="??0"+"@".join(reversed(cls.split("::")))+"@@"+("AAE" if k[3]=="private-user" else "QAE")+"@XZ"; kd={"compgen":"compiler-generated","user":"user-declared","private-user":"user-declared (private)"}.get(k[3],k[3])+" (FableWin.pdb)"+(", "+{"compgen":"compiler-generated","user":"user-declared","private-user":"user-declared (private)"}.get(k[4],k[4])+" (Ego_r.pdb)")
    lines.append(f"// Callees: operator new 0x00BFEA1A; {short}::{short}() 0x{ctor} ({csym}, {r['ctorpdb']}; landed row). Default ctor in the PDB type records: {kd}.")
    for n in r.get("notes",[]): lines.append("// "+n)
    for d in r["defines"]: lines.append(f"#define {d}")
    for i in r["includes"]: lines.append(f'#include "{i}"')
    if r.get("pragma_after"):
        lines.append('#pragma optimize("s",on)')
        lines.append('// (the size pragma follows the includes: stlport/fable_map.h ends its own size blocks with `#pragma optimize("", on)`, which')
        lines.append('//  returns to the command-line /O2, so a pragma above the includes would not reach Alloc)')
    lines.append("")
    if "::" in cls:
        ns=cls.split("::")[0]
        lines.append(f"CDefClassBase* FABLE_FASTCALL {ns}::{short}::Alloc()")
        lines.append("{"); lines.append(f"    return new {ns}::{short};"); lines.append("}")
    else:
        lines.append(f"CDefClassBase* FABLE_FASTCALL {short}::Alloc()")
        lines.append("{"); lines.append(f"    return new {short};"); lines.append("}")
    src="\n".join(lines)+"\n"
    if r.get("raw"): src=r["raw"]
    test=f"""#include <cstdio>
static int g_ctor = 0;
struct Base {{ virtual ~Base() {{}} }};
struct D : Base {{ D() {{ ++g_ctor; }} char pad[0x{size-4:x}]; }};
static Base* Alloc() {{ return new D; }}
int main()
{{
    Base* b = Alloc(); if (!b || g_ctor != 1 || sizeof(D) != 0x{size:x}) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}
    delete b;
    std::printf("{a}_TEST PASS\\n");
    return 0;
}}
"""
    fn=f"{cls.replace('::','')}_Alloc_{a}"
    open(f"{bd}/src/{fn}.cpp","w").write(src); open(f"{bd}/test/{fn}_test.cpp","w").write(test)
    auth.append({"address":a,"module":short if "::" not in cls else cls.replace("::",""),"name":"Alloc","source_cpp":src,"test_cpp":test,"pass_pattern":f"{a}_TEST PASS","leaf":leaf})
    rows.append((a,auth[-1]["module"],"Alloc",L))
json.dump({"result":{"authored":auth}},open(bd+"/payload.json","w"),indent=1)
with open(bd+"/rows.tsv","w") as f:
    f.write("address\tmodule\tname\tlength\n")
    for x in rows: f.write("\t".join(map(str,x))+"\n")
print("wrote",len(rows),"rows")
