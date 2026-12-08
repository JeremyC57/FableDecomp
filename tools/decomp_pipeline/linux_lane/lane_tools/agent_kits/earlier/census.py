# census.py <listfile> <outdir> <nproc> <sym>... : compile each landed row source (catalog CompilerFlags, base flags otherwise) with VC7.1,
# keep the object only when it defines one of <sym> (llvm-nm, code); prints "rowfile<TAB>sym..." per carrier, CLFAIL lines
import sys,os,re,subprocess
from multiprocessing import Pool
W=os.environ["W"]; os.chdir(W); sys.path.insert(0,"tools/decomp_pipeline")
import verify_and_land as V
lst,out,npr=sys.argv[1],sys.argv[2],int(sys.argv[3]); syms=sys.argv[4:]
ps=open("rebuild/build_candidates.ps1",encoding="utf-8-sig").read()
fl={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if "Source" in kv: fl[kv["Source"]]=kv.get("CompilerFlags","/O2 /Oy /W3").split()
e=V.env(); os.makedirs(out,exist_ok=True)
def one(rel):
    import time
    while os.path.exists('/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS'): time.sleep(60)
    rel=rel.strip().lstrip("./"); o=os.path.join(out,os.path.basename(rel)[:-4]+".obj")
    f=fl.get(rel,V.BASE_FLAGS)
    args=["/nologo","/c"]+f+V.ROW_DEFINES+[f"/Fo{o}",f"rebuild/src/compiled/{rel}"]
    try: subprocess.run(["timeout","150"]+([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(args),capture_output=True,env=e)
    except Exception as x: return f"CLFAIL\t{rel}\t{x}"
    if not os.path.exists(o): return f"CLFAIL\t{rel}"
    nm=subprocess.run(["llvm-nm","--defined-only",o],capture_output=True,text=True).stdout
    have=[s for s in syms if re.search(r" [Tt] "+re.escape(s)+"$",nm,re.M)]
    if not have: os.remove(o); return None
    return rel+"\t"+" ".join(str(syms.index(s)) for s in have)
if __name__=="__main__":
    rows=[l for l in open(lst) if l.strip()]
    with Pool(npr) as p:
        for r in p.imap_unordered(one,rows,chunksize=4):
            if r: print(r,flush=True)
    print("CENSUS_DONE",len(rows))
