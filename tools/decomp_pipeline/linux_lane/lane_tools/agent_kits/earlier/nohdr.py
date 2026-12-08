# nohdr.py <Class>: print a row source for a tailjmp Alloc whose class has no engine header (CThunderBattleDef precedent):
# the class declared in the row on its shared base header, Ego_r.pdb members typed (retail STLport sizes follow), the size asserted.
import sys,os,re,csv
S=os.environ["S"]; W=S+"/w23/wt_DEF4"; A=S+"/w23/agentDEF4"
c=sys.argv[1]
pool={r["class"]:r for r in csv.DictReader(open("/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_DEF.tsv"),delimiter="\t")}
p=pool[c]; a=p["address"]; size=int(p["alloc_size"],16); ct=p["callees"].upper(); base=p["family_root"]
rows=[l.rstrip("\n").split("\t") for l in open(W+"/ghidra_out/struct_layouts_egor.tsv") if l.startswith(c+"\t")]
mem=[(int(r[2]),r[3],r[4]) for r in rows if r[4]!="_padding_"]
kind={l.split("\t")[1]:l.rstrip("\n").split("\t") for l in open(A+"/gen/pdb_summary.tsv")}[c]
assert kind[3]==kind[4] and kind[5]=="TCG"==kind[6], kind
rtti={}
for l in open(W+"/ghidra_out/labels_rtti_port.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>1: rtti[q[1]]=q[0].upper()
names={}
for f,k in (("egor_pdb_names.tsv","Ego_r.pdb"),("fablewin_pdb_names.tsv","FableWin.pdb")):
    for l in open(f"{W}/ghidra_out/{f}",errors="replace"):
        q=l.rstrip("\n").split("\t")
        if len(q)>1: names.setdefault(q[1],set()).add(k)
def src(sym):
    s=names.get(sym,set()); return " + ".join(sorted(s)) if len(s)==2 else (f"{next(iter(s))} name set only: one PDB" if s else "no name-set entry")
incs=set(); enums=set(); decl=[]
def ty(t):
    m=re.match(r"vector<(\w+),std::allocator<\w+>_>$",t)
    if m: incs.add("stlport/fable_containers.h"); return "std::vector<%s>"%ty(m.group(1))
    m=re.match(r"map<(\w+),(\w+),std::less<\w+>,",t)
    if m: incs.add("stlport/fable_map.h"); return "std::map<%s, %s>"%(ty(m.group(1)),ty(m.group(2)))
    if t in("long","float","bool","unsigned long"): return t
    if t=="CDefString": incs.add("engine/CDefString.h"); return t
    if t=="CCharString": return t
    if re.match(r"E\w+$",t):
        if os.path.exists(f"{W}/rebuild/include/engine/{t}.h"): incs.add(f"engine/{t}.h"); return t
        import glob as G
        defs=[h for h in G.glob(W+"/rebuild/include/engine/*.h") if re.search(r"\benum\s+"+t+r"\s*\{",open(h,errors="replace").read())]
        if defs: incs.add("engine/"+os.path.basename(sorted(defs)[0])); return t
        fwd=[os.path.basename(h) for h in G.glob(W+"/rebuild/include/engine/*.h") if re.search(r"\benum\s+"+t+r"\s*;",open(h,errors="replace").read())]
        enums.add((t,tuple(sorted(fwd))))
        return t
    sys.exit("unsupported type "+t)
for off,t,n in mem:
    m=re.match(r"(\w+)\[(\d+)\]$",t)
    if m: decl.append(f"    {ty(m.group(1))} {n}[{m.group(2)}];{'':<4}// Ego_r +0x{off:X}")
    else: decl.append(f"    {ty(t)} {n};{'':<4}// Ego_r +0x{off:X}")
syms={x:s for x,s in (("T",f"?Transfer@{c}@@UAEXAAVCPersistContext@@@Z"),("C",f"?Copy@{c}@@UAEXPBVCDefClassBase@@@Z"),("G",f"?GetSizeofClass@{c}@@UAEKXZ"))}
for s in syms.values(): assert s in rtti, s
csym=f"??0{c}@@QAE@XZ"; asym=f"?Alloc@{c}@@SIPAVCDefClassBase@@XZ"
L=[f"// {c}::Alloc() -- the def factory: new {c} (operator new 0x00BFEA1A, 0x{size:X} bytes), then a tail jump to the out-of-line default constructor 0x{ct} when the block is not null",
f"// Leaf: {asym}",
f"// Retail: Fable.exe @ 0x{a.upper()}, {p['length']} bytes, static __fastcall, plain `ret`. Identity: {asym} ({src(asym)}).",
f"// Shape: `return new {c};` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).",
f"// Callees: operator new 0x00BFEA1A; {c}::{c}() 0x{ct} ({csym}, {src(csym)}; landed row).",
f"// Class: no engine header models {c}, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared",
f"//   engine/{base}.h retail model (RTTI and the pool: {base}), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) typed as",
f"//   Ego_r types them, so the retail STLport container sizes give the retail offsets; sizeof asserted against the retail `push 0x{size:X}`.",
f"// R1: compiler-generated in Ego_r + FableWin (the default ctor; declared here per the tailjmp recipe, so the factory calls the landed copy).",
f"// Overrides: both PDBs' {c} type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):",
f"//   Transfer 0x{rtti[syms['T']]} ({src(syms['T'])}), Copy 0x{rtti[syms['C']]} ({src(syms['C'])}), GetSizeofClass 0x{rtti[syms['G']]} ({src(syms['G'])}).",
]
for e,fwd in sorted(enums): L.append(f"// Enum {e}: no shared header defines it" + (f" (engine/{', engine/'.join(fwd)} only forward-declare it)" if fwd else "") + "; declared here as an MS forward enum, as engine/CDegradableDef.h does.")
L+=["#define FABLE_RETAIL_CCHARSTRING","#define FABLE_RETAIL_CDEFSTRINGTABLE","#define FABLE_RETAIL_DEF_CLASS_BASE",'#include "fable_string.h"',f'#include "engine/{base}.h"']
L+=[f'#include "{i}"' for i in sorted(incs)]
L+=['#pragma optimize("s",on)',"// (the size pragma follows the includes: the STLport headers end their own size blocks with `#pragma optimize(\"\", on)`)","class CPersistContext;"]
for e,_ in sorted(enums): L+=["#ifdef _MSC_VER",f"enum {e};","#else",f"enum {e} {{ }};","#endif"]
L+=[f"class {c} : public {base} {{","public:","    static CDefClassBase* FABLE_FASTCALL Alloc();",f"    {c}();","    virtual void Transfer(CPersistContext&);","    virtual void Copy(const CDefClassBase*);","    virtual unsigned long GetSizeofClass();"]+decl+["};",f"FABLE_STATIC_ASSERT(sizeof({c}) == 0x{size:X});","",f"CDefClassBase* FABLE_FASTCALL {c}::Alloc()","{",f"    return new {c};","}"]
print("\n".join(L))
