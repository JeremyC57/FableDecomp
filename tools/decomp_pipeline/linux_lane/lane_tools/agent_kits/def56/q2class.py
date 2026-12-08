# q2class.py <out.tsv> obj...: per object (named <...>_<addr>.obj or <addr>.obj) and per CActionParam-family ??_G it defines:
# symeq hash (tools/symeq.py method), leaf (row source // Leaf:), leaf->??_7X relocation, ??_7X slot -> ??_EX/??_GX relocation.
import sys,re,subprocess,hashlib,os,glob
S=os.environ["S"]; W=S+"/w23/wt_DEF56"
SY={"??_GCActionParam@NUISystem@@UAEPAXI@Z":"0041c88f","??_GCActionParamULONG@NUISystem@@UAEPAXI@Z":"0041c8c5","??_GCActionParamState@NUISystem@@UAEPAXI@Z":"0047ce87","??_GCActionParamSLONG@NUISystem@@UAEPAXI@Z":"0047cebd","??_GCActionParamEBOOL@NUISystem@@UAEPAXI@Z":"0047cef3","??_GCActionParamFloat@NUISystem@@UAEPAXI@Z":"0054a480","??_GCActionParamString@NUISystem@@UAEPAXI@Z":"0054db10"}
SRC=dict(x.split("\t") for x in os.environ.get("Q2SRC","").split(";") if x)   # addr<TAB>source override
def h(o,sym):
    out=subprocess.run(['llvm-objdump','-d','-r','--no-show-raw-insn','--disassemble-symbols='+sym,o],capture_output=True,text=True).stdout.splitlines()
    k=[i for i,x in enumerate(out) if x.rstrip().endswith(sym+'>:')]
    if not k: return None,[]
    body=[l for l in out[k[0]+1:] if l.strip()]
    norm=[re.sub(r'0x[0-9a-f]+ <[^>]*>','<L>',re.sub(r'^\s*[0-9a-f]+:\s*','',l).strip()) for l in body]
    rel=[l.split()[-1] for l in body if re.search(r'IMAGE_REL_I386',l)]
    return hashlib.sha1("\n".join(norm).encode()).hexdigest()[:12],rel
def vtrel(o,vt):
    # relocations of the section holding vt (llvm-readobj)
    r=subprocess.run(['llvm-readobj','--relocations','--symbols',o],capture_output=True,text=True).stdout
    sec=None
    for m in re.finditer(r'Symbol \{\s*Name: (\S+)\s*Value: \d+\s*Section: \S+ \((\d+)\)',r):
        if m.group(1)==vt: sec=int(m.group(2))
    if sec is None: return []
    rs=re.search(r'Section \('+str(sec)+r'\) \S+ \{(.*?)\n  \}',r,re.S)
    return re.findall(r'IMAGE_REL_I386_\w+ (\S+)',rs.group(1)) if rs else []
out=open(sys.argv[1],"w"); out.write("object\tsymbol\tbound_at\thash\tleaf\tleaf_found\tleaf_relocs_vtX\tvtX_slot_to_GX\tleaf_vftables\n")
for o in sys.argv[2:]:
    a=re.search(r'([0-9a-f]{8})(\.obj)$',os.path.basename(o)).group(1)
    src=SRC.get(a) or (glob.glob(W+f"/rebuild/src/compiled/*/*/*_{a}.cpp") or [""])[0]
    leaf=(re.search(r'^// Leaf: (\S+)',open(src).read(),re.M) or [None,"?"])[1] if src else "?"
    nm=subprocess.run(['llvm-nm',o],capture_output=True,text=True).stdout
    for s,ad in SY.items():
        if not re.search(r' [Tt] '+re.escape(s)+'$',nm,re.M): continue
        hh,_=h(o,s); X=re.match(r'\?\?_G(.*)@@UAEPAXI@Z',s).group(1); vt=f"??_7{X}@@6B@"
        lh,lr=h(o,leaf) if leaf!="?" else (None,[])
        lv=sorted(set(x for x in lr if x.startswith('??_7')))
        vr=vtrel(o,vt)
        out.write(f"{a}\t{s}\t{ad}\t{hh}\t{leaf[:60]}\t{'y' if lh else 'NOTFOUND'}\t{'y' if vt in lr else 'n'}\t{'y' if (f'??_E{X}@@UAEPAXI@Z' in vr or s in vr) else 'n'}\t{' '.join(v.replace('@NUISystem@@6B@','') for v in lv)}\n")
