# census51.py <listfile> <outdir> <nproc> <newinc> [rowsdir]: compile each listed repo .cpp (sources: catalog CompilerFlags + row defines;
# tests: /Od /W3 as verify_and_land.test) twice with VC7.1: HEAD (INCLUDE = vc + W/rebuild/include) and NEW (INCLUDE = vc + <newinc>, a full
# include-tree copy, so MSVC's open-includer directory search cannot fall back to a repo header). A source whose address has a file
# <rowsdir>/<addr>.cpp compiles that file for NEW. Prints SAME / ALIGN / DIFF.
# census52 mode (env SWAP=1): HEAD and NEW both from one per-worker include tree <newinc>_w<k> (a copy of W/rebuild/include); the
# changed header is swapped in between the two compiles, so __FILE__ strings of headers name one path.
import sys,os,re,subprocess,time,shutil
from multiprocessing import Pool
W=os.environ["W"]; os.chdir(W); sys.path.insert(0,"tools/decomp_pipeline"); sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import verify_and_land as V, coffeq
lst,out,npr,newinc=sys.argv[1],sys.argv[2],int(sys.argv[3]),sys.argv[4]; rowsdir=sys.argv[5] if len(sys.argv)>5 else None
ps=open("rebuild/build_candidates.ps1",encoding="utf-8-sig").read()
fl={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if "Source" in kv: fl[kv["Source"]]=kv.get("CompilerFlags","/O2 /Oy /W3").split()
SWAP=os.environ.get("SWAP")=="1"; HDR="engine/CSubDefClassBase.h"; NEWH=os.environ.get("NEWH","")
os.environ["FABLE_HDR_OVERLAY"]=""; eh=V.env(); os.environ["FABLE_HDR_OVERLAY"]=newinc; en=V.env()
def wenv(k):
    os.environ["FABLE_HDR_OVERLAY"]=f"{newinc}_w{k}"; return V.env()
for x in ("h","n"): os.makedirs(os.path.join(out,x),exist_ok=True)
def cl(src,o,e,f):
    args=["/nologo","/c"]+f+[f"/Fo{o}",src]
    while os.path.exists(os.environ["S"]+'/LANDING_IN_PROGRESS'): time.sleep(60)
    r=subprocess.run(["timeout","300"]+([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(args),capture_output=True,env=e)
    return os.path.exists(o)
def one(rel):
    global eh,en
    if SWAP:
        import multiprocessing as M
        k=(M.current_process()._identity or (1,))[0]%3; tr=f"{newinc}_w{k}"; eh=en=wenv(k)
        shutil.copy(os.path.join(W,"rebuild/include",HDR),os.path.join(tr,HDR))
    rel=rel.strip(); b=os.path.basename(rel)[:-4]; oh=os.path.join(out,"h",b+".obj"); on=os.path.join(out,"n",b+".obj")
    if rel.startswith("rebuild/tests/"): f=["/Od","/W3"]
    else:
        k=rel[len("rebuild/src/compiled/"):]; f=fl.get(k,V.BASE_FLAGS); f=f+V.row_defines(f)
    srcn=rel
    m=re.search(r"_([0-9a-f]{8})\.cpp$",rel)
    if rowsdir and m and not rel.startswith("rebuild/tests/") and os.path.exists(os.path.join(rowsdir,m.group(1)+".cpp")):
        srcn=os.path.join(rowsdir,m.group(1)+".cpp")
    for o in (oh,on):
        if os.path.exists(o): os.remove(o)
    if srcn!=rel:   # opt-out row: HEAD and NEW from one path (anonymous-namespace names hash the source path)
        d=os.path.join(out,"src"); os.makedirs(d,exist_ok=True); p=os.path.join(d,os.path.basename(rel))
        shutil.copy(rel,p)
        if not cl(p,oh,eh,f): return f"CLFAIL_HEAD\t{rel}"
        if SWAP: shutil.copy(NEWH,os.path.join(tr,HDR))
        shutil.copy(srcn,p)
        if not cl(p,on,en,f): return f"CLFAIL_NEW\t{rel}"
    else:
        if not cl(rel,oh,eh,f): return f"CLFAIL_HEAD\t{rel}"
        if SWAP: shutil.copy(NEWH,os.path.join(tr,HDR))
        if not cl(srcn,on,en,f): return f"CLFAIL_NEW\t{rel}"
    c,al=coffeq.diff(oh,on)
    if not c:
        os.remove(oh); os.remove(on); return (f"ALIGN\t{rel}\t{','.join(al[:4])}" if al else f"SAME\t{rel}")+("\tOPTOUT" if srcn!=rel else "")
    return f"DIFF\t{rel}\t"+" ; ".join(c[:12])+("\tOPTOUT" if srcn!=rel else "")
if __name__=="__main__":
    rows=[l for l in open(lst) if l.strip()]
    with Pool(npr) as p:
        for r in p.imap_unordered(one,rows,chunksize=1):
            print(r,flush=True)
    print("CENSUS_DONE",len(rows))
