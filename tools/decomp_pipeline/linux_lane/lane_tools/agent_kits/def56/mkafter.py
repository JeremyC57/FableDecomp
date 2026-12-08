#!/usr/bin/env python3
# mkafter.py <outdir> <run>...: copies of manifest/functions.tsv, oracles/self_symbols.tsv, oracles/reloc_bindings.tsv with each run's
# relabel.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv and HAND_TABLE_CHANGES.tsv applied in order; prints trk.py replacement args.
import sys,os,re
S=os.environ["S"]; W=S+"/w23/wt_DEF56"; out=sys.argv[1]; os.makedirs(out,exist_ok=True)
man=open(W+"/rebuild/manifest/functions.tsv").read().split("\n")
cat=open(W+"/rebuild/oracles/auto-re-candidates.tsv").read().split("\n")
ss=open(W+"/rebuild/oracles/self_symbols.tsv").read().split("\n")
rb=[l.split("\t") for l in open(W+"/rebuild/oracles/reloc_bindings.tsv").read().split("\n") if l]
def tl(f): return [l.split("\t") for l in open(f).read().splitlines()[1:] if l.strip()] if os.path.exists(f) else []
for run in sys.argv[2:]:
    rel={l[0]:l for l in tl(run+"/relabel.tsv")} if os.path.exists(run+"/relabel.tsv") else {}
    if os.path.exists(run+"/relabel.tsv"):
        rel={l.split("\t")[0]:l.split("\t") for l in open(run+"/relabel.tsv").read().splitlines() if l.strip()}
    for i,l in enumerate(man):
        f=l.split("\t")
        if f[0] in rel: f[1]=rel[f[0]][2]; f[2]=rel[f[0]][1]; man[i]="\t".join(f)
    for i,l in enumerate(cat):
        f=l.split("\t")
        if f[0] in rel and len(f)>1: f[1]=rel[f[0]][1]+"::"+rel[f[0]][2]; cat[i]="\t".join(f)
    sel={l[0]:l[1] for l in tl(run+"/SELF_SYMBOLS.tsv")}
    for i,l in enumerate(ss):
        f=l.split("\t")
        if f[0] in sel and len(f)>1:
            f[1]=sel[f[0]]; m=re.match(r"\?+[0-9A-Z_]?([A-Za-z_~][A-Za-z0-9_]*)@",sel[f[0]])
            ss[i]="\t".join(f)
    have={l.split("\t")[0] for l in ss if l}
    for t in tl(run+"/SELF_SYMBOLS.tsv"):   # DEF54: insert self_symbols lines for addresses with none (a binding by insert)
        if t[0] not in have: ss.insert(len(ss)-1 if ss and ss[-1]=="" else len(ss),"\t".join([t[0],t[1],t[2] if len(t)>2 else "RELOCATION_MATCH",t[3] if len(t)>3 else t[1]])); have.add(t[0])
    for t in tl(run+"/TABLE_CHANGES.tsv")+tl(run+"/HAND_TABLE_CHANGES.tsv"):
        if t[0]=="delete": rb=[r for r in rb if not (r[0]==t[1] and len(r)>1 and r[1]==t[2])]
        elif t[0]=="add": rb.append([t[1],t[2],t[3]])
        elif t[0]=="rewitness":
            o,n=[x.strip() for x in t[3].split("->")]
            for r in rb:
                if r[0]==t[1] and len(r)>2 and r[1]==t[2] and r[2]==o: r[2]=n
        else: print("SKIP",t[0])
open(out+"/functions.tsv","w").write("\n".join(man)); open(out+"/cat.tsv","w").write("\n".join(cat)); open(out+"/self_symbols.tsv","w").write("\n".join(ss))
open(out+"/reloc_bindings.tsv","w").write("\n".join("\t".join(r) for r in rb)+"\n")
print(f"rebuild/oracles/auto-re-candidates.tsv={out}/cat.tsv rebuild/manifest/functions.tsv={out}/functions.tsv rebuild/oracles/self_symbols.tsv={out}/self_symbols.tsv rebuild/oracles/reloc_bindings.tsv={out}/reloc_bindings.tsv")
