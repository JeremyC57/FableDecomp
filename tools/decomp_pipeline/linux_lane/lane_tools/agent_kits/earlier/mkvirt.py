# mkvirt.py <Class> <flags: alloc,T,C,G> [header rel] [classline regex] : R1 form opt-ins (no ctor): _ALLOC and/or _DEF_VIRTUALS; inserted with hedit.py
import sys,os,csv,subprocess
S=os.environ["S"]; W=S+"/w23/wt_DEF32"; A=S+"/w23/agentDEF32"
c=sys.argv[1]; fl=[x for x in sys.argv[2].split(",") if x]; rel=sys.argv[3] if len(sys.argv)>3 and sys.argv[3] else f"engine/{c}.h"; rx=sys.argv[4] if len(sys.argv)>4 else None
pool={r["class"].split("::")[-1]:r for r in csv.DictReader(open("/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_DEF.tsv"),delimiter="\t")}
p=pool[c]; aa=p["address"].upper()
names={}
for f,k in (("egor_pdb_names.tsv","Ego_r.pdb"),("fablewin_pdb_names.tsv","FableWin.pdb")):
    for l in open(f"{W}/ghidra_out/{f}",errors="replace"):
        q=l.rstrip("\n").split("\t")
        if len(q)>1: names.setdefault(q[1],set()).add(k)
rtti={}
for l in open(f"{W}/ghidra_out/labels_rtti_port.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>1: rtti[q[1]]=q[0].upper()
kind={l.split("\t")[1].split("::")[-1]:l.rstrip("\n").split("\t") for l in open(A+"/gen/pdb_summary.tsv")}[c]
if not (kind[3]==kind[4]=="compgen"): sys.exit("not compiler-generated in both PDBs: "+str(kind))
def src(sym):
    s=names.get(sym,set()); return " + ".join(sorted(s)) if len(s)==2 else (f"{next(iter(s))} name set only: one PDB" if s else "no PDB name-set entry")
U=c.upper(); blocks=[]
if "alloc" in fl:
    sym=f"?Alloc@{c}@@SIPAVCDefClassBase@@XZ"
    blocks.append((f"FABLE_RETAIL_{U}_ALLOC",[f"#ifdef FABLE_RETAIL_{U}_ALLOC",
      f"// Opt-in (agent DEF5, 2026-12-06, row 0x{aa} {c}::Alloc): the static allocator {sym} ({src(sym)}).",
      "// Declaration only (elaborated `class`: needs no include); no layout change.",
      "public: static class CDefClassBase* FABLE_FASTCALL Alloc();","#endif"]))
ov=[x for x in ("T","C","G") if x in fl]
if ov:
    mac=f"FABLE_RETAIL_{U}_DEF_VIRTUALS"
    L=[f"#ifdef {mac}",f"    // Opt-in (agent DEF5, 2026-12-06, row 0x{aa} {c}::Alloc): declarations only, no layout change. R1 (owner 2026-12-06): no ctor is",
       f"    // declared: Ego_r.pdb and FableWin.pdb type records mark {c}'s default ctor compiler-generated, so the class keeps the implicit one.",
       f"    // CDefClassBase pure-virtual overrides that both PDBs' {c} type records declare, at the addresses the retail RTTI vftable placement",
       "    // (ghidra_out/labels_rtti_port.tsv) names:"]
    decl=["public:"]
    for x,sym,d in (("T",f"?Transfer@{c}@@UAEXAAVCPersistContext@@@Z","    virtual void Transfer(CPersistContext&);"),
                    ("C",f"?Copy@{c}@@UAEXPBVCDefClassBase@@@Z","    virtual void Copy(const CDefClassBase*);"),
                    ("G",f"?GetSizeofClass@{c}@@UAEKXZ","    virtual unsigned long GetSizeofClass();")):
        if x in ov:
            if sym not in rtti: sys.exit(f"no RTTI label for {sym}")
            if x not in kind[5] or x not in kind[6]: sys.exit(f"PDB record of {c} does not declare {x}")
            L.append(f"    //   {sym} 0x{rtti[sym]} ({src(sym)})"); decl.append(d)
    blocks.append((mac,L+decl+["#endif"]))
for mac,L in blocks:
    fn=f"{A}/gen/blocks/{mac}.txt"; open(fn,"w").write("\n".join(L)+"\n")
    r=subprocess.run(["python3",f"{A}/gen/hedit.py",rel,c,fn]+([rx] if rx else []),capture_output=True,text=True); print(r.stdout.strip(),r.stderr.strip())
    print("MACRO",mac)
