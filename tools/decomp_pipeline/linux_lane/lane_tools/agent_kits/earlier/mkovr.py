# mkovr.py <Class> <flags: alloc,ctor,T,C,G> [header rel] [classline regex] : build the opt-in block(s) and insert them with hedit.py
import sys,os,csv,subprocess
S=os.environ["S"]; W=S+"/w23/wt_DEF32"; A=S+"/w23/agentDEF32"
c=sys.argv[1]; fl=sys.argv[2].split(","); rel=sys.argv[3] if len(sys.argv)>3 and sys.argv[3] else f"engine/{c}.h"; rx=sys.argv[4] if len(sys.argv)>4 else None
pool={r["class"].split("::")[-1]:r for r in csv.DictReader(open("/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_DEF.tsv"),delimiter="\t")}
p=pool[c]; aa=p["address"].upper(); ct=p["callees"].upper()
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
if kind[3]!=kind[4]: sys.exit("PDBs disagree on ctor kind")
def src(sym):
    s=names.get(sym,set()); return " + ".join(sorted(s)) if len(s)==2 else (f"{next(iter(s))} name set only: one PDB" if s else "no PDB name-set entry")
U=c.upper(); blocks=[]
if "alloc" in fl:
    sym=f"?Alloc@{c}@@SIPAVCDefClassBase@@XZ"
    blocks.append((f"FABLE_RETAIL_{U}_ALLOC",[f"#ifdef FABLE_RETAIL_{U}_ALLOC",
      f"// Opt-in (agent DEF, 2026-12-06, row 0x{aa} {c}::Alloc): the static allocator {sym} ({src(sym)}).",
      "// Declaration only (elaborated `class`: needs no include); no layout change.",
      "public: static class CDefClassBase* FABLE_FASTCALL Alloc();","#endif"]))
ov=[x for x in ("T","C","G") if x in fl]
if "ctor" in fl or ov:
    mac=f"FABLE_RETAIL_{U}_{'DEF_OVERRIDES' if ov else 'CTOR_DECL'}"
    priv=("private" in fl) or kind[3]=="private-user"
    csym=f"??0{c}@@{'AAE' if priv else 'QAE'}@XZ"
    L=[f"#ifdef {mac}",f"    // Opt-in (agent DEF, 2026-12-06, row 0x{aa} {c}::Alloc): declarations only, no layout change."]
    decl=[]
    if "ctor" in fl:
        kd=kind[3]
        L.append(f"    // {csym} ({src(csym)}) is the landed out-of-line default constructor 0x{ct}; Alloc reaches it by a tail `jmp` after operator new.")
        if kd=="compgen":
            L+=["    // R1: compiler-generated in Ego_r + FableWin",
                "    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared",
                "    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES)."]
        else:
            L.append("    // Ego_r.pdb and FableWin.pdb type records list this default ctor as user-declared (not compiler-generated), as declared here.")
        decl+=(["private:",f"    {c}();","public:"] if priv else ["public:",f"    {c}();"])
    if ov:
        if "public:" not in decl: decl.append("public:")
        L.append(f"    // CDefClassBase pure-virtual overrides that both PDBs' {c} type records declare, at the addresses the retail RTTI vftable placement")
        L.append("    // (ghidra_out/labels_rtti_port.tsv) names:")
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
    print(mac)
