# q3chain.py <out.tsv> <pkdir|-> obj...: Q52-2 reachability per CActionParam-family ??_G copy (DEF53).
# Per object: sections from llvm-readobj (symbols, relocations; every relocation of a COMDAT section counts, $L labels included, so a
# leaf split by switch labels is read whole). Edges: a verified function section -> ??_7 sections it relocates to; a ??_7 section ->
# its slot targets, where a weak external ??_EX is followed through its AuxWeakExternal record and must link to that object's ??_GX
# (F52-6); a ??_GY copy -> ??_7 sections, only when that ??_GY is itself EQ at its bound address (pk, simulated binding) or already
# qualified (exempt) in this pass (derived classes first, base last). Roots: the matched leaf, and every function pk reports EQ at its
# bound address (pkdir/<addr>.tsv from pk_all --tsv --addrs). Hash: the symeq-style hash of q2class.py.
import sys,re,subprocess,os,glob,hashlib
S=os.environ["S"]; W=S+"/w23/wt_DEF53"
SY={"??_GCActionParam@NUISystem@@UAEPAXI@Z":"0041c88f","??_GCActionParamULONG@NUISystem@@UAEPAXI@Z":"0041c8c5","??_GCActionParamState@NUISystem@@UAEPAXI@Z":"0047ce87","??_GCActionParamSLONG@NUISystem@@UAEPAXI@Z":"0047cebd","??_GCActionParamEBOOL@NUISystem@@UAEPAXI@Z":"0047cef3","??_GCActionParamFloat@NUISystem@@UAEPAXI@Z":"0054a480","??_GCActionParamString@NUISystem@@UAEPAXI@Z":"0054db10"}
SRC=dict(x.split("\t") for x in os.environ.get("Q2SRC","").split(";") if x)
def hsh(o,sym):
    out=subprocess.run(['llvm-objdump','-d','-r','--no-show-raw-insn','--disassemble-symbols='+sym,o],capture_output=True,text=True).stdout.splitlines()
    k=[i for i,x in enumerate(out) if x.rstrip().endswith(sym+'>:')]
    if not k: return None
    body=[l for l in out[k[0]+1:] if l.strip()]
    norm=[re.sub(r'0x[0-9a-f]+ <[^>]*>','<L>',re.sub(r'^\s*[0-9a-f]+:\s*','',l).strip()) for l in body]
    return hashlib.sha1("\n".join(norm).encode()).hexdigest()[:12]
FN={}
def parse(o):
    FN.clear()
    t=subprocess.run(['llvm-readobj','--symbols','--relocations',o],capture_output=True,text=True).stdout
    sec={}; weak={}
    for m in re.finditer(r'Symbol \{\s*Name: (\S+)\s*Value: \d+\s*Section: (\S+) \((\d+)\).*?StorageClass: (\w+)[^\n]*\n(.*?)\n  \}',t,re.S):
        n,sn,si,sc,rest=m.groups()
        if sc=="WeakExternal":
            l=re.search(r'Linked: (\S+)',rest); weak[n]=l.group(1) if l else None
        elif int(si)>0 and not n.startswith('.') and not n.startswith('$'):
            sec.setdefault(n,int(si))
            if "Function" in rest or "ComplexType: Function" in m.group(0): FN.setdefault(int(si),set()).add(n)
    rel={}
    for m in re.finditer(r'Section \((\d+)\) \S+ \{(.*?)\n  \}',t,re.S):
        rel[int(m.group(1))]=re.findall(r'IMAGE_REL_I386_\w+ (\S+) \(\d+\)',m.group(2))
    return sec,weak,rel
EQA={}
def pkeq(pkf):
    eq=set()
    if pkf and os.path.exists(pkf):
        for l in open(pkf):
            f=l.rstrip("\n").split("\t")
            if len(f)>9 and f[0]=="EQ": eq.add(f[9]); EQA[f[9]]=f[2]
    return eq
out=open(sys.argv[1],"w"); pkdir=sys.argv[2]
out.write("object\tsymbol\tbound_at\thash\tverdict\tchain\n")
for o in sys.argv[3:]:
    a=re.search(r'([0-9a-f]{8})(\.obj)$',os.path.basename(o)).group(1)
    src=SRC.get(a) or (glob.glob(W+f"/rebuild/src/compiled/*/*/*_{a}.cpp") or [""])[0]
    leaf=(re.search(r'^// Leaf: (\S+)',open(src).read(),re.M) or [None,"?"])[1] if src else "?"
    sec,weak,rel=parse(o); eq=pkeq(os.path.join(pkdir,a+".tsv")) if pkdir!="-" else set()
    copies=[s for s in SY if s in sec]
    if not copies: continue
    def slots(vt):
        r=[]
        for t in rel.get(sec.get(vt,-1),[]):
            if t in weak:
                g=weak[t]; r.append((t,g if (g and g.startswith('??_G') and g.replace('??_G','??_E',1)==t) else None))
            else: r.append((t,t))
        return r
    # roots
    roots=[]
    lk=[s for s in sec if s==leaf] or [s for s in sec if leaf!="?" and leaf in s]
    if lk: roots.append((lk[0],"leaf"))
    for s in eq:
        if s in sec and not s.startswith('??_G'): roots.append((s,"EQ@bound"))
    ok={}   # ??_G sym -> chain
    good=set(s for s in copies if s in eq or (lk and s==lk[0]))        # copies EQ at their bound address (the leaf itself: its graded match)
    for s in good: ok[s]="EQ at bound address"
    changed=True
    while changed:
        changed=False
        frontier=[(r,f"{r}({why}{'@0x'+EQA[r] if why=='EQ@bound' else ''}; section holds {len(FN.get(sec.get(r,-1),()))} function symbol(s))") for r,why in roots]+[(g,f"{g[:40]}") for g in list(ok)]
        for f,desc in frontier:
            if f.startswith('??_G') and f not in ok and f not in [r for r,_ in roots]: continue
            for vt in set(t for t in rel.get(sec.get(f,-1),[]) if t.startswith('??_7')):
                for slot,g in slots(vt):
                    if g in copies and g not in ok:
                        base=ok.get(f,"") if f.startswith('??_G') else ""
                        via=f"{base} -> " if base and base!="EQ at bound address" else ""
                        ok[g]=f"{via}{desc} -> {vt.replace('@NUISystem@@6B@','')} -> slot {slot.replace('@NUISystem@@UAEPAXI@Z','')}"+("" if slot==g else f" =weak=> {g.replace('@NUISystem@@UAEPAXI@Z','')}")
                        changed=True
    for s in copies:
        out.write(f"{a}\t{s}\t{SY[s]}\t{hsh(o,s)}\t{'EQ' if s in good else ('REACH' if s in ok else 'UNREACHED')}\t{ok.get(s,'-')}\n")
