# post1.py <outdir> <run>...: worktree self_symbols / reloc_bindings + each run's SELF_SYMBOLS, TABLE_CHANGES and HAND_TABLE_CHANGES
import sys,os
S=os.environ["S"]; W=S+"/w23/wt_DEF32"; A=S+"/w23/agentDEF32"; out=sys.argv[1]; os.makedirs(out,exist_ok=True)
ss=[l for l in open(W+"/rebuild/oracles/self_symbols.tsv").read().split("\n") if l]; rb=[l for l in open(W+"/rebuild/oracles/reloc_bindings.tsv").read().split("\n") if l]
for r in sys.argv[2:]:
    R=A+"/runs/"+r
    for l in open(R+"/SELF_SYMBOLS.tsv").read().splitlines()[1:]:
        a,sym,st=l.split("\t")[:3]; new=f"{a}\t{sym}\t{st}\t{sym}"
        idx=[i for i,x in enumerate(ss) if x.split("\t")[0]==a]
        if idx: ss[idx[0]]=new
        else: ss.append(new)
    for f in ("TABLE_CHANGES.tsv","HAND_TABLE_CHANGES.tsv"):
        if not os.path.exists(R+"/"+f): continue
        for l in open(R+"/"+f).read().splitlines()[1:]:
            q=l.split("\t")
            if q[0]=="delete": rb=[x for x in rb if x.split("\t")[:2]!=[q[1],q[2]]]
            elif q[0]=="add": rb.append(f"{q[1]}\t{q[2]}\t{q[3]}")
open(out+"/self_symbols.tsv","w").write("\n".join(ss)+"\n"); open(out+"/reloc_bindings.tsv","w").write("\n".join(rb)+"\n")
print(len(ss),len(rb))
