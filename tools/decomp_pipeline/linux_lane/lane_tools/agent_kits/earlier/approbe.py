# approbe.py <addr...>: per landed row, prepend the CActionParam inline-dtor opt-ins it needs, compile with catalog flags (overlay held/ap/HEADERS),
# then leaf same/DIFF vs the census object and pk_all --addrs (the four ??_G spellings) EQ/NEQ counts for both objects.
import sys,os,re,glob,subprocess
S=os.environ["S"]; A=S+"/w23/agentDEF50"; W=S+"/w23/wt_DEF50"; os.chdir(W); sys.path.insert(0,"tools/decomp_pipeline")
import verify_and_land as V
os.environ["FABLE_HDR_OVERLAY"]=A+"/held/ap/HEADERS"
ps=open("rebuild/build_candidates.ps1",encoding="utf-8-sig").read(); fl={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if "Source" in kv: fl[kv["Source"]]=kv.get("CompilerFlags","/O2 /Oy /W3").split()
e=V.env(); PK="tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py"
D={"SLONG":"#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27","ULONG":"#define FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR","State":"#define FABLE_RETAIL_CACTIONPARAMSTATE_INLINE_DTOR"}
for a in sys.argv[1:]:
    f=glob.glob(f"rebuild/src/compiled/*/*/*_{a}.cpp")[0]; rel=f[len("rebuild/src/compiled/"):]; src=open(f).read()
    leaf=re.search(r"^// Leaf: (\S+)",src,re.M).group(1)
    ho=f"{A}/x/ap/obj/{os.path.basename(f)[:-4]}.obj"
    hn=subprocess.run(["llvm-nm",ho],capture_output=True,text=True).stdout
    need=[k for k in D if re.search(r" [Tt] \?\?_GCActionParam"+k+"@NUISystem@@UAEPAXI@Z$",hn,re.M)]
    defs="".join(D[k]+"\n" for k in need)
    # the defines go first, before any include, comment block kept on top
    lines=src.split("\n"); i=0
    while i<len(lines) and lines[i].startswith("//"): i+=1
    new="\n".join(lines[:i])+("\n" if i else "")+defs+"\n".join(lines[i:])
    od=f"{A}/x/ap/probe/{a}"; os.makedirs(od,exist_ok=True); open(od+"/row.cpp","w").write(new); o=od+"/row.obj"
    if os.path.exists(o): os.remove(o)
    subprocess.run(["timeout","150"]+([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(["/nologo","/c"]+fl.get(rel,V.BASE_FLAGS)+V.ROW_DEFINES+[f"/Fo{o}",od+"/row.cpp"]),capture_output=True,env=e)
    if not os.path.exists(o): print(a,"CLFAIL"); continue
    le=subprocess.run(["bash",A+"/gen/leafeq.sh",o,ho,leaf],capture_output=True,text=True).stdout.strip()
    res=[]
    for ob in (o,ho):
        t=subprocess.run(["python3","-I","-B",PK,ob,a,"--leaf="+leaf,"--tsv","--addrs="+A+"/x/ap/addrs4.tsv"],capture_output=True,text=True,env=dict(os.environ,FABLE_ROOT=W)).stdout
        ls=[l.split("\t") for l in t.splitlines() if l and not l.startswith("#")]
        g=[x[0] for x in ls if "CActionParam" in x[-1] and x[-1].startswith("??_G")]
        res.append(f"G:{g.count('EQ')}EQ/{g.count('NEQ')}NEQ all:{sum(x[0]=='EQ' for x in ls)}EQ/{sum(x[0]=='NEQ' for x in ls)}NEQ")
    print(a,"need="+",".join(need) or "-","leaf="+le,"new="+res[0],"head="+res[1],sep="\t",flush=True)
