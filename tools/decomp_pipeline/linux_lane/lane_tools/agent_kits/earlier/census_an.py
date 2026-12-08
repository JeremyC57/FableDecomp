# census_an.py <objdir>...: per object defining any of the five map<unsigned long, CUIState> symbols: COMDAT size and symeq hash per
# symbol, and pk_all (FABLE_ROOT = trk/a3/sbx, the tables after me1 + me2 + cc) verdict at the five retail addresses.
import sys,os,glob,subprocess,struct
S=os.environ["S"]; A=S+"/w23/agentDEF32"; W=S+"/w23/wt_DEF32"; T=W+"/tools/decomp_pipeline/linux_lane/lane_tools"
syms={"0042a1b6":open(S+"/w23/agentDEF20/NAME_FIXES.tsv").read().splitlines()[4].split("\t")[2]}
for l in open(A+"/x/fam3.tsv"): a,s=l.rstrip("\n").split("\t"); syms[a]=s
syms["0042b72b"]=open(A+"/x/rbctor.sym").read().strip()
objs=[o for d in sys.argv[1:] for o in glob.glob(d+"/**/*.obj",recursive=True) if not o.endswith(".t.obj")]
def h(sym,o):
    r=subprocess.run(["python3",S+"/w23/tools/symeq.py",sym,o],capture_output=True,text=True).stdout.split()
    return r[0] if r else "?"
print("row\t"+"\t".join(sorted(syms))+"\tpk_post(EQ/NEQ at these addresses)")
for o in sorted(objs):
    nm=subprocess.run(["llvm-nm","--defined-only",o],capture_output=True,text=True).stdout
    have=[a for a,s in sorted(syms.items()) if " "+s+"\n" in nm+"\n"]
    if not have: continue
    row=os.path.basename(o)[:8]
    pk=subprocess.run(["python3",T+"/pk_all/pk_all.py",o,row,"--tsv","--merge-anon","--fold-eg"],capture_output=True,text=True,cwd=W,env=dict(os.environ,FABLE_ROOT=A+"/trk/a3/sbx")).stdout
    v=[f"{x[0]}:{x[2]}:{x[5]}v{x[6]}:{x[7]}" for x in (l.split("\t") for l in pk.splitlines()) if len(x)>8 and x[0] in ("EQ","NEQ") and x[2] in syms]
    print(row+"\t"+"\t".join(h(s,o)[:12] if a in have else "-" for a,s in sorted(syms.items()))+"\t"+" ".join(v))
