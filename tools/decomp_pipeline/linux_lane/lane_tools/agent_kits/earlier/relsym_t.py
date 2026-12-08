# relsym.py <lvw dir> <rows.tsv>: relocation-symbol check per object: every undefined external must be a PDB name-set spelling or bound in
# reloc_bindings.tsv; every emitted ??_7 slot symbol, where reloc_bindings binds that retail slot address, must be one of the bound spellings;
# the class's ??_7 must be bound at the retail vftable (else: needs a table add). Prints problems only, then a summary.
import sys,os,subprocess,struct,collections,glob,csv,re
NZ=lambda x: re.sub(r"\?A0x[0-9a-f]{8}@","?A0x@",x)   # DEF7 ruling 1
S=os.environ["S"]; W=S+"/w23/wt_DEF50"
lvw,rows=sys.argv[1],sys.argv[2]
pdb=set()
for f in ("egor_pdb_names.tsv","fablewin_pdb_names.tsv","egod_carved_names.tsv"):
    p=f"{W}/ghidra_out/{f}"
    if os.path.exists(p):
        for l in open(p,errors="replace"):
            q=l.rstrip("\n").split("\t")
            for x in q[:3]:
                if x.startswith("?"): pdb.add(x)
PDBN={NZ(x) for x in pdb if "?A0x" in x}
bind=collections.defaultdict(set); bsym=collections.defaultdict(set)
RUNSELF=set()
if os.environ.get("RUNSELF") and os.path.exists(os.environ["RUNSELF"]):
    for l in open(os.environ["RUNSELF"]).read().splitlines()[1:]:
        if l.strip(): RUNSELF.add(l.split("\t")[1])
pdb|=RUNSELF   # the run's own new self spellings (SELF_SYMBOLS.tsv) are retail-bound by the run itself
for l in open(os.environ.get("RBT",W+"/rebuild/oracles/reloc_bindings.tsv")):
    q=l.rstrip("\n").split("\t")
    if len(q)>=2: bind[q[1].lower()].add(q[0]); bsym[q[0]].add(q[1].lower())
pool={r["address"]:r for r in csv.DictReader(open("/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/POOL_DEF.tsv"),delimiter="\t")}
sys.path.insert(0,S+"/w23/agentDEF50/gen")
probs=0; n=0; adds=[]
for line in open(rows).read().strip().split("\n")[1:]:
    a=line.split("\t")[0]; o=glob.glob(f"{lvw}/**/{a}.obj",recursive=True)
    if not o: print(a,"NOOBJ"); probs+=1; continue
    o=o[0]; n+=1
    t=subprocess.run(["objdump","-t",o],capture_output=True,text=True).stdout
    und=set(); dfn=set()
    for l in t.splitlines():
        if "(scl   2)" in l:
            s=l.split()[-1]
            (und if "(sec  0)" in l else dfn).add(s)
    for s in sorted(und):
        if s not in pdb and s not in bsym and NZ(s) not in PDBN and not s.startswith("__") and s not in ("??2@YAPAXI@Z","??3@YAXPAX@Z"):
            print(a,"UNDEF not in PDB sets / bindings:",s); probs+=1
    EXTRA={"00433080":("CFrontEndDef","01230fbc"),"00432e00":("NUISystem::CUIIconsDef","01230f54")}
    if a not in pool and a not in EXTRA: continue
    pr=pool.get(a) or {"class":EXTRA[a][0],"vtable":EXTRA[a][1]}
    cls=pr["class"]; mc="@".join(reversed(cls.split("::")))
    vs=f"??_7{mc}@@6B@"
    vt=pr["vtable"].lower() or next(iter(bsym.get(vs,{""})),"")
    if vs in dfn and vt and vt not in bsym.get(vs,set()): adds.append((vs,vt,a))
    # tightened slot check: vtcheck -v lines
    r=subprocess.run(["python3",S+"/w23/agentDEF50/gen/vtcheck.py",o,mc,vt or "0","-v"],capture_output=True,text=True).stdout
    for l in r.splitlines():
        if not l.startswith("slot"): continue
        p=l.split(); ret=p[4].lower(); ours=p[-1]
        b=bind.get(ret)
        if b and ours not in b and not ours.startswith("??_E"): print(a,"SLOT spelling differs from binding:",l); probs+=1
print(f"relsym: {n} objects, {probs} problems, {len(adds)} vftables unbound at the retail address")
for x in adds: print("ADD",*x)
