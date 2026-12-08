# bprobe.py <variant> <addr...>: category B port probe. Variant flags (comma list): scope = remove every optimize("y", ..) line and wrap the
# row function in y-off / y-on; dtor = prepend the CActionParam inline-dtor opt-ins the HEAD object needs; noyofftu = drop the NF364
# ..._YOFF_TU define. Compiles new + HEAD (catalog flags, no overlay unless HOV), leaf same/DIFF, pk_all --addrs addrs4 per copy transitions.
import sys,os,re,glob,subprocess
S=os.environ["S"]; A=S+"/w23/agentDEF50"; W=S+"/w23/wt_DEF50"; os.chdir(W); sys.path.insert(0,"tools/decomp_pipeline")
import verify_and_land as V
os.environ["FABLE_HDR_OVERLAY"]=os.environ.get("HOV","")
ps=open("rebuild/build_candidates.ps1",encoding="utf-8-sig").read(); fl={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if "Source" in kv: fl[kv["Source"]]=kv.get("CompilerFlags","/O2 /Oy /W3").split()
e=V.env(); PK="tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py"
D={"SLONG":"#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27","ULONG":"#define FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR","State":"#define FABLE_RETAIL_CACTIONPARAMSTATE_INLINE_DTOR"}
var=sys.argv[1].split(",")
def demang(leaf):
    m=re.match(r"\?(\?[01])?(\w+)@(\w+)@",leaf)
    if m.group(1)=="?0": return m.group(2),m.group(2)
    if m.group(1)=="?1": return m.group(2),"~"+m.group(2)
    return m.group(3),m.group(2)
def wrap(src,leaf,keeptop=False):
    cls,fn=demang(leaf); L=src.split("\n")
    if keeptop:
        li=max(k for k,l in enumerate(L) if l.startswith("#include"))
        L=L[:li+1]+['#pragma optimize("y", on)']+[l for l in L[li+1:] if not re.match(r'\s*#pragma\s+optimize\s*\(\s*"y"',l)]
    else: L=[l for l in L if not re.match(r'\s*#pragma\s+optimize\s*\(\s*"y"',l)]
    rx=re.compile(r'^[A-Za-z_].*\b'+re.escape(cls)+r'::'+re.escape(fn)+r'\s*\(')
    i=[k for k,l in enumerate(L) if rx.search(l) and not l.rstrip().endswith(";")][0]
    txt="\n".join(L[i:]); depth=0; k=0; st=None; seen=False
    while k<len(txt):
        c=txt[k]
        if txt.startswith("//",k): k=txt.index("\n",k); continue
        if txt.startswith("/*",k): k=txt.index("*/",k)+2; continue
        if c in "\"'":
            q=c; k+=1
            while txt[k]!=q: k+=2 if txt[k]=="\\" else 1
        elif c=="{": depth+=1; seen=True
        elif c=="}":
            depth-=1
            if seen and depth==0: break
        k+=1
    endline=i+txt[:k].count("\n")
    return "\n".join(L[:i]+['#pragma optimize("y", off)']+L[i:endline+1]+['#pragma optimize("y", on)']+L[endline+1:])
def comp(srcpath,o,rel):
    import time
    while os.path.exists(S+"/LANDING_IN_PROGRESS"): time.sleep(60)
    if os.path.exists(o): os.remove(o)
    subprocess.run(["timeout","200"]+([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(["/nologo","/c"]+fl.get(rel,V.BASE_FLAGS)+V.ROW_DEFINES+[f"/Fo{o}",srcpath]),capture_output=True,env=e)
    return os.path.exists(o)
def pk(ob,a,leaf):
    t=subprocess.run(["python3","-I","-B",PK,ob,a,"--leaf="+leaf,"--tsv","--addrs="+A+"/x/addrs4.tsv"],capture_output=True,text=True,env=dict(os.environ,FABLE_ROOT=W)).stdout
    r={}
    for l in t.splitlines():
        if l and not l.startswith("#"): x=l.split("\t"); r[x[-1]]=x[0]
    return r
for a in sys.argv[2:]:
    f=glob.glob(f"rebuild/src/compiled/*/*/*_{a}.cpp")[0]; rel=f[len("rebuild/src/compiled/"):]; src=open(f).read()
    leaf=re.search(r"^// Leaf: (\S+)",src,re.M).group(1)
    od=f"{A}/x/b/{a}"; os.makedirs(od,exist_ok=True); ho=od+"/head.obj"
    if not os.path.exists(ho) and not comp(f,ho,rel): print(a,"HEAD CLFAIL"); continue
    hn=subprocess.run(["llvm-nm",ho],capture_output=True,text=True).stdout
    new=src
    if "scope" in var or "keeptop" in var: new=wrap(new,leaf,"keeptop" in var)
    if "noyofftu" in var: new="\n".join(l for l in new.split("\n") if not re.match(r"#define \w+_YOFF_TU\b",l))
    if "son" in var: new=new.replace("FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RESET_SIZE_BODY_YOFF_TU ","FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RESET_SIZE_BODY_SON_TU ")
    if "endyon" in var: new=new.rstrip("\n")+'\n#pragma optimize("y", on)\n'
    if "endson" in var: new=new.rstrip("\n")+'\n#pragma optimize("s", on)\n'
    if "spre" in var:
        L=new.split("\n"); fi=min(k for k,l in enumerate(L) if l.startswith("#include"))
        sp=[k for k,l in enumerate(L) if k>fi and re.match(r'#pragma optimize\("s", ?on\)',l)][0]
        new="\n".join(L[:fi]+[L[sp]]+L[fi:sp]+L[sp+1:])
    for v in var:
        if v.startswith("sat="):
            L=new.split("\n"); k=[i for i,l in enumerate(L) if l.startswith("#include") and v[4:] in l][0]
            new="\n".join(L[:k]+['#pragma optimize("s", on)']+L[k:])
    if "dtor" in var:
        need=[k for k in D if re.search(r" [Tt] \?\?_GCActionParam"+k+"@NUISystem@@UAEPAXI@Z$",hn,re.M)]
        lines=new.split("\n"); i=0
        while i<len(lines) and lines[i].startswith("//"): i+=1
        new="\n".join(lines[:i]+[D[k] for k in need]+lines[i:])
    tag=sys.argv[1].replace(",","_"); sp=f"{od}/{tag}.cpp"; open(sp,"w").write(new); o=f"{od}/{tag}.obj"
    if not comp(sp,o,rel): print(a,tag,"CLFAIL"); continue
    le=subprocess.run(["bash",A+"/gen/leafeq.sh",o,ho,leaf],capture_output=True,text=True).stdout.strip()
    ph,pn=pk(ho,a,leaf),pk(o,a,leaf)
    tr=[f"{s[:60]}:{ph.get(s,'-')}>{pn.get(s,'-')}" for s in sorted(set(ph)|set(pn)) if ph.get(s)!=pn.get(s)]
    g=lambda p:"%dEQ/%dNEQ"%(sum(1 for s,v in p.items() if s.startswith("??_GCActionParam") and v=="EQ"),sum(1 for s,v in p.items() if s.startswith("??_GCActionParam") and v=="NEQ"))
    print(a,tag,"leaf="+le,"G head="+g(ph)+" new="+g(pn),"| "+" ".join(tr),flush=True)
