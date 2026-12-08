# q1obj.py <listfile> <outdir> <nproc> <overlay>: compile each landed row source (catalog CompilerFlags) twice with VC7.1, HEAD headers and
# HEAD + overlay, same source path; print SAME / DIFF <items> / CLFAIL per source. Objects kept only for DIFF.
import sys,os,re,subprocess,time
from multiprocessing import Pool
W=os.environ["W"]; os.chdir(W); sys.path.insert(0,"tools/decomp_pipeline"); sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import verify_and_land as V, coffeq
lst,out,npr,ov=sys.argv[1],sys.argv[2],int(sys.argv[3]),sys.argv[4]
ps=open("rebuild/build_candidates.ps1",encoding="utf-8-sig").read()
fl={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if "Source" in kv: fl[kv["Source"]]=kv.get("CompilerFlags","/O2 /Oy /W3").split()
os.environ["FABLE_HDR_OVERLAY"]=""; eh=V.env(); os.environ["FABLE_HDR_OVERLAY"]=ov; en=V.env()
for x in ("h","n"): os.makedirs(os.path.join(out,x),exist_ok=True)
def cl(rel,o,e,f):
    args=["/nologo","/c"]+f+V.ROW_DEFINES+[f"/Fo{o}",f"rebuild/src/compiled/{rel}"]
    subprocess.run(["timeout","200"]+([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(args),capture_output=True,env=e)
    return os.path.exists(o)
def one(rel):
    while os.path.exists(os.environ["S"]+'/LANDING_IN_PROGRESS'): time.sleep(60)
    rel=rel.strip(); b=os.path.basename(rel)[:-4]; oh=os.path.join(out,"h",b+".obj"); on=os.path.join(out,"n",b+".obj")
    f=fl.get(rel,V.BASE_FLAGS)
    for o in (oh,on):
        if os.path.exists(o): os.remove(o)
    if not cl(rel,oh,eh,f): return f"CLFAIL_HEAD\t{rel}"
    if not cl(rel,on,en,f): return f"CLFAIL_NEW\t{rel}"
    c,al=coffeq.diff(oh,on)
    if not c:
        os.remove(oh); os.remove(on); return f"SAME\t{rel}"+(f"\talign-only:{','.join(al[:6])}" if al else "")
    return f"DIFF\t{rel}\t"+" ; ".join(c[:12])
if __name__=="__main__":
    rows=[l for l in open(lst) if l.strip()]
    with Pool(npr) as p:
        for r in p.imap_unordered(one,rows,chunksize=2):
            print(r,flush=True)
    print("CENSUS_DONE",len(rows))
