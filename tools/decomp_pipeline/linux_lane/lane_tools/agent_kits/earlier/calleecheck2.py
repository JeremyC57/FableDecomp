# calleecheck2.py <obj>...: each undefined external (function) -> its bound retail address(es) -> the landed row there: OK when the row's Leaf line
# (or a symbol its source text spells) equals ours; MISMATCH prints the landed Leaf; UNLANDED when no row sits at the bound address.
import sys,os,glob,re,subprocess,collections
S=os.environ["S"]; W=S+"/w23/wt_DEF32"
bind=collections.defaultdict(set)
for l in open(W+"/rebuild/oracles/reloc_bindings.tsv"):
    p=l.rstrip("\n").split("\t")
    if len(p)>=2: bind[p[0]].add(p[1])
rows={}
for f in glob.glob(W+"/rebuild/src/compiled/*/*/*.cpp"):
    m=re.search(r"_([0-9a-f]{8})\.cpp$",f)
    if m: rows[m.group(1)]=f
for o in sys.argv[1:]:
    t=subprocess.run(["objdump","-t",o],capture_output=True,text=True).stdout
    und=sorted({l.split()[-1] for l in t.splitlines() if "(sec  0)" in l and "(scl   2)" in l and "(ty   20)" in l})
    for s in und:
        for a in sorted(bind.get(s,{"-"})):
            f=rows.get(a)
            if not f: print(f"UNLANDED {a} {s}"); continue
            txt=open(f,errors="replace").read(); lf=re.findall(r"^// Leaf: (\S+)",txt,re.M)
            v="OK      " if s in lf else ("OK-TEXT " if s in txt else "MISMATCH")
            print(f"{v} {a} {s[:90]}"+("" if v.startswith("OK") else f" landed: {lf[:1]}"))
