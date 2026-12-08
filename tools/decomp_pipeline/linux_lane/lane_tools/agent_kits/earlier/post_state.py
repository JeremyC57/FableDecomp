# post_state.py <run>...: write x/post/{self_symbols,reloc_bindings,functions}.tsv = worktree tables + the runs' SELF_SYMBOLS, TABLE_CHANGES, relabel;
# then slotscreen the derived lines (x/derived_all.tsv) against them -> x/post/derived_ok.tsv; append those to reloc_bindings.
import sys,os,subprocess
S=os.environ["S"]; W=S+"/w23/wt_DEF32"; A=S+"/w23/agentDEF32"; P=A+"/x/post"; os.makedirs(P+"/rebuild/oracles",exist_ok=True)
runs=sys.argv[1:]
ss=open(W+"/rebuild/oracles/self_symbols.tsv").read().split("\n"); rb=open(W+"/rebuild/oracles/reloc_bindings.tsv").read().split("\n")
fn=open(W+"/rebuild/manifest/functions.tsv").read().split("\n")
for r in runs:
    R=A+"/runs/"+r
    for l in open(R+"/SELF_SYMBOLS.tsv").read().splitlines()[1:]:
        a,sym,st=l.split("\t")[:3]
        idx=[i for i,x in enumerate(ss) if x.split("\t")[0]==a]
        new=f"{a}\t{sym}\t{st}\t{sym}"
        if idx: ss[idx[0]]=new
        else: ss.insert(-1 if ss[-1]=="" else len(ss),new)
    if os.path.exists(R+"/TABLE_CHANGES.tsv"):
        for l in open(R+"/TABLE_CHANGES.tsv").read().splitlines()[1:]:
            q=l.split("\t")
            if q[0]=="delete":
                n=len(rb); rb=[x for x in rb if not (x.split("\t")[:2]==[q[1],q[2]])]; print("delete",q[1][:60],n-len(rb))
            elif q[0]=="add": rb.insert(len(rb)-1 if rb[-1]=="" else len(rb),f"{q[1]}\t{q[2]}\t{q[3]}"); print("add",q[1][:60])
    if os.path.exists(R+"/relabel.tsv"):
        for l in open(R+"/relabel.tsv").read().splitlines():
            a,mod,name=l.split("\t")
            for i,x in enumerate(fn):
                f=x.split("\t")
                if f[0]==a: f[1]=name; f[2]=mod; fn[i]="\t".join(f)
open(P+"/rebuild/oracles/self_symbols.tsv","w").write("\n".join(ss)); open(P+"/rebuild/oracles/reloc_bindings.tsv","w").write("\n".join(rb))
open(P+"/functions.tsv","w").write("\n".join(fn))
o=subprocess.run(["python3",S+"/w23/tools/slotscreen.py",A+"/x/derived_all.tsv",P+"/derived_ok.tsv"],cwd=P,capture_output=True,text=True).stdout
print(o)
ok=[l.split("\t") for l in open(P+"/derived_ok.tsv").read().splitlines()[1:]]
rb2=[x for x in rb if x]+[f"{q[1]}\t{q[2]}\t{q[3]}" for q in ok]
open(P+"/reloc_bindings_derived.tsv","w").write("\n".join(rb2)+"\n")
