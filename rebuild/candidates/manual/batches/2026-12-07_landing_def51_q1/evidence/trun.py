# trun.py <testlist> <work> <nproc> <tree-prefix>: per test, behaviour_of (verify_and_land, /Od) under HEAD (W/rebuild/include) and NEW
# (tree <prefix>_w<k> with the new header swapped in); the row source (catalog flags) is compiled per side as the fallback link object.
import sys,os,re,subprocess,time,shutil
from multiprocessing import Pool
from pathlib import Path
W=os.environ["W"]; os.chdir(W); sys.path.insert(0,"tools/decomp_pipeline")
import verify_and_land as V
lst,work,npr,pre=sys.argv[1],sys.argv[2],int(sys.argv[3]),sys.argv[4]; NEWH=os.environ["NEWH"]; HDR="engine/CSubDefClassBase.h"
ps=open("rebuild/build_candidates.ps1",encoding="utf-8-sig").read(); fl={}; pp={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if "Source" in kv: fl[kv["Source"]]=kv.get("CompilerFlags","/O2 /Oy /W3").split(); pp[kv["Source"]]=kv.get("PassPattern")
def one(t):
    import multiprocessing as M
    while os.path.exists(os.environ["S"]+'/LANDING_IN_PROGRESS'): time.sleep(60)
    t=t.strip(); a=re.search(r"_([0-9a-f]{8})_test\.cpp$",t).group(1); k=(M.current_process()._identity or (1,))[0]%3; tr=f"{pre}_w{k}"
    src=t.replace("rebuild/tests/","rebuild/src/compiled/").replace("_test.cpp",".cpp"); kk=src[len("rebuild/src/compiled/"):]
    f=fl.get(kk,V.BASE_FLAGS); f=f+V.row_defines(f); res=[]
    for side in ("h","n"):
        shutil.copy(os.path.join(W,"rebuild/include",HDR) if side=="h" else NEWH, os.path.join(tr,HDR))
        os.environ["FABLE_HDR_OVERLAY"]=tr; e=V.env(); wd=Path(work)/side/a; shutil.rmtree(wd,ignore_errors=True); wd.mkdir(parents=True)
        so=wd/"row.obj"; subprocess.run(["timeout","300"]+([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(["/nologo","/c"]+f+[f"/Fo{so}",src]),capture_output=True,env=e)
        r=V.behaviour_of(open(t,encoding="utf-8",errors="replace").read(),a,pp.get(kk) or f"{a}_TEST PASS",wd,e,so if so.exists() else None)
        res.append(r); shutil.rmtree(wd,ignore_errors=True)
    return f"{a}\tHEAD={res[0]}\tNEW={res[1]}"
if __name__=="__main__":
    rows=[l for l in open(lst) if l.strip()]
    with Pool(npr) as p:
        for r in p.imap_unordered(one,rows,chunksize=1): print(r,flush=True)
    print("TRUN_DONE",len(rows))
