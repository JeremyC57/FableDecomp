# census2keep.py: census2.py that keeps every object (link tests).
# census2.py <listfile> <outdir> <nproc> <symfile>: compile each landed row source (catalog CompilerFlags) with VC7.1; per object print
# "rel<TAB>D:<idx,...><TAB>U:<idx,...>" for the listed symbols it defines (code, T/t) or references (U); keeps carriers' objects.
import sys,os,re,subprocess,time
from multiprocessing import Pool
W=os.environ["W"]; os.chdir(W); sys.path.insert(0,"tools/decomp_pipeline")
import verify_and_land as V
lst,out,npr,sf=sys.argv[1],sys.argv[2],int(sys.argv[3]),sys.argv[4]
syms=[l.strip() for l in open(sf) if l.strip()]
ps=open("rebuild/build_candidates.ps1",encoding="utf-8-sig").read()
fl={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if "Source" in kv: fl[kv["Source"]]=kv.get("CompilerFlags","/O2 /Oy /W3").split()
e=V.env(); os.makedirs(out,exist_ok=True)
def one(rel):
    while os.path.exists(os.environ["S"]+'/LANDING_IN_PROGRESS'): time.sleep(60)
    rel=rel.strip(); o=os.path.join(out,os.path.basename(rel)[:-4]+".obj")
    f=fl.get(rel,V.BASE_FLAGS)
    args=["/nologo","/c"]+f+V.ROW_DEFINES+[f"/Fo{o}",f"rebuild/src/compiled/{rel}"]
    try: subprocess.run(["timeout","150"]+([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(args),capture_output=True,env=e)
    except Exception as x: return f"CLFAIL\t{rel}\t{x}"
    if not os.path.exists(o): return f"CLFAIL\t{rel}"
    nm=subprocess.run(["llvm-nm",o],capture_output=True,text=True).stdout
    d=[str(i) for i,s in enumerate(syms) if re.search(r" [Tt] "+re.escape(s)+"$",nm,re.M)]
    u=[str(i) for i,s in enumerate(syms) if re.search(r" U "+re.escape(s)+"$",nm,re.M)]
    pass
    if not d and not u: return None
    return rel+"\tD:"+",".join(d)+"\tU:"+",".join(u)
if __name__=="__main__":
    rows=[l for l in open(lst) if l.strip()]
    with Pool(npr) as p:
        for r in p.imap_unordered(one,rows,chunksize=4):
            if r: print(r,flush=True)
    print("CENSUS_DONE",len(rows))
