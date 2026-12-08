# apply_sb.py <sandbox root> <copies dir> <run dir>...: point the sandbox (symlink tree of the worktree) at the runs' state without
# touching the worktree: rows/<a>.cpp replace the compiled sources (ln -sfn), relabel.tsv edits a copy of auto-re-candidates.tsv,
# SELF_SYMBOLS.tsv appends to a copy of self_symbols.tsv, TABLE_CHANGES.tsv applies to a copy of reloc_bindings.tsv (apply_table logic).
import sys,os,glob,subprocess,re
SB,CP=sys.argv[1],sys.argv[2]; runs=sys.argv[3:]; os.makedirs(CP,exist_ok=True)
W="/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/wt_DEF4"
def own(rel):
    p=SB+"/"+rel; c=CP+"/"+os.path.basename(rel)
    if not os.path.exists(c): open(c,"w").write(open(W+"/"+rel).read())
    subprocess.run(["ln","-sfn",c,p],check=True); return c
for R in runs:
    for f in glob.glob(R+"/rows/*.cpp"):
        a=os.path.basename(f)[:8]; src=glob.glob(f"{SB}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp")
        assert len(src)==1,(a,src); subprocess.run(["ln","-sfn",os.path.abspath(f),src[0]],check=True); print("row",a)
    if os.path.exists(R+"/relabel.tsv"):
        c=own("rebuild/oracles/auto-re-candidates.tsv"); L=open(c).read().split("\n")
        for l in open(R+"/relabel.tsv").read().splitlines():
            a,m,n=l.split("\t")[:3]
            for i,x in enumerate(L):
                if x.startswith(a+"\t"): q=x.split("\t"); q[1]=m+"::"+n; L[i]="\t".join(q); print("relabel",a,q[1])
        open(c,"w").write("\n".join(L))
    if os.path.exists(R+"/SELF_SYMBOLS.tsv"):
        c=own("rebuild/oracles/self_symbols.tsv"); t=open(c).read()
        with open(c,"a") as f:
            for l in open(R+"/SELF_SYMBOLS.tsv").read().splitlines()[1:]: f.write(l+"\n")
    if os.path.exists(R+"/TABLE_CHANGES.tsv") and len(open(R+"/TABLE_CHANGES.tsv").read().splitlines())>1:
        c=own("rebuild/oracles/reloc_bindings.tsv"); assert os.path.realpath(SB+"/rebuild/oracles/reloc_bindings.tsv")==os.path.realpath(c)
        r=subprocess.run(["python3",W+"/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py",R+"/TABLE_CHANGES.tsv"],
                         env=dict(os.environ,FABLE_ROOT=SB),capture_output=True,text=True)
        print("table",R,r.stdout.strip()[-300:],r.stderr.strip()[-300:])
