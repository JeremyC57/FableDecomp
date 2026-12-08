# nohdr5.py <addr>... : cfg lines (python dict reprs) for inline def Allocs whose class has no engine header: the class declared in the row on its
# shared base header (pool family root = RTTI), Ego_r.pdb members (POD / enum only: retail's inlined ctor stores nothing but the vftable),
# Transfer / Copy / GetSizeofClass declared (both PDBs' records + RTTI slot), NO ctor (R1), sizeof asserted = retail push.
import sys,os,re,csv,glob
S=os.environ["S"]; W=S+"/w23/wt_DEF32"; A=S+"/w23/agentDEF32"
pool={r["address"]:r for r in csv.DictReader(open("/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_DEF.tsv"),delimiter="\t")}
kinds={l.split("\t")[1]:l.rstrip("\n").split("\t") for l in open(A+"/gen/pdb_summary.tsv")}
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
LAY=[l.rstrip("\n").split("\t") for l in open(W+"/ghidra_out/struct_layouts_egor.tsv")]
BASEH={"CSubDefClassBase":"engine/CSubDefClassBase.h","CParentDefClassBase":"engine/CParentDefClassBase.h","CThingBaseDef":"engine/CThingBaseDef.h"}
RB={}
for l in open(W+"/ghidra_out/rtti_bases.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>3: RB.setdefault(q[1],q[3].split("@")[0])
out=[]
for a in sys.argv[1:]:
    p=pool[a]; c=p["class"]; base=RB.get(c,p["family_root"])
    k=kinds[c]
    if not (k[3]==k[4]=="compgen"): out.append(f"# {a} {c}: ctor not compiler-generated in both ({k[3]},{k[4]})"); continue
    ov=[x for x in "TCG" if x in k[5] and x in k[6]]
    mem=[(int(r[2]),r[3],r[4]) for r in LAY if r[0]==c and r[4]!="_padding_"]
    incs=[]; enums=[]; decl=[]; bad=None
    for off,t,n in mem:
        m=re.match(r"(\w+)\[(\d+)\]$",t); bt=m.group(1) if m else t
        if bt in ("unsigned_long","ulong"): bt="unsigned long"
        if bt=="CRGBColour": incs.append("engine/CRGBColour.h"); decl.append(f"    {bt} {n};    // Ego_r +0x{off:X}"); continue
        if bt in("long","float","bool","unsigned long","char","unsigned char","short"): pass
        elif re.match(r"E\w+$",bt):
            if os.path.exists(f"{W}/rebuild/include/engine/{bt}.h"): incs.append(f"engine/{bt}.h")
            else:
                d=[h for h in glob.glob(W+"/rebuild/include/engine/*.h") if re.search(r"\benum\s+"+bt+r"\s*\{",open(h,errors="replace").read())]
                if d: incs.append("engine/"+os.path.basename(sorted(d)[0]))
                else: enums.append(bt)
        else: bad=t; break
        decl.append(f"    {bt} {n}{'['+m.group(2)+']' if m else ''};    // Ego_r +0x{off:X}")
    if bad: out.append(f"# {a} {c}: member type {bad} not POD/enum"); continue
    syms={"T":f"?Transfer@{c}@@UAEXAAVCPersistContext@@@Z","C":f"?Copy@{c}@@UAEXPBVCDefClassBase@@@Z","G":f"?GetSizeofClass@{c}@@UAEKXZ"}
    miss=[x for x in ov if syms[x] not in rtti]
    if miss: out.append(f"# {a} {c}: no RTTI label for {miss}"); continue
    notes=[f"Class: no engine header models {c}, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared",
           f"  {BASEH[base]} retail model (RTTI and the pool: {base}), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) at their",
           f"  Ego_r offsets; sizeof asserted against the retail push. No ctor declared (R1).",
           f"Overrides: both PDBs' {c} type records declare "+" / ".join({"T":"Transfer","C":"Copy","G":"GetSizeofClass"}[x] for x in ov)+"; the retail RTTI vftable placement (labels_rtti_port.tsv):",
           "  "+", ".join(f"{ {'T':'Transfer','C':'Copy','G':'GetSizeofClass'}[x]} 0x{rtti[syms[x]]} ({src(syms[x])})" for x in ov)+"."]
    for e in enums: notes.append(f"Enum {e}: no shared header defines it; declared here as an MS forward enum, as engine/CDegradableDef.h does.")
    D=["class CPersistContext;"]
    for e in enums: D+=["#ifdef _MSC_VER",f"enum {e};","#else",f"enum {e} {{ }};","#endif"]
    D+=[f"class {c} : public {base} {{","public:","    static CDefClassBase* FABLE_FASTCALL Alloc();"]
    D+=[{"T":"    virtual void Transfer(CPersistContext&);","C":"    virtual void Copy(const CDefClassBase*);","G":"    virtual unsigned long GetSizeofClass();"}[x] for x in ov]
    D+=decl+["};","FABLE_STATIC_ASSERT(sizeof(%s) == SIZE);"%c]
    out.append(" dict(addr=%r, defines=%r, includes=%r, notes=%r, decl=%r),  # %s"%(a,(["FABLE_RETAIL_CTHINGBASEDEF","FABLE_RETAIL_CTHINGBASEDEF_CTOR_DECL"] if base=="CThingBaseDef" else []),[BASEH[base]]+sorted(set(incs)),notes,D,c))
print("ROWS=[\n"+"\n".join(x for x in out if not x.startswith("#"))+"\n]")
for x in out:
    if x.startswith("#"): print(x)
