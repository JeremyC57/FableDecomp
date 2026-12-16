import collections
info=[l.rstrip("\n").split("\t") for l in open("pool2_info.tsv").read().splitlines()[1:]]
N="%s/rebuild/candidates/manual/pending/2026-12-15_naming_census/NAMING_WORK.tsv"%__import__("os").environ["W"]
nw=collections.defaultdict(list)
for l in open(N,errors="replace").read().splitlines()[1:]:
    q=l.split("\t"); nw[q[0]].append(q)
out=open("pool2_class.tsv","w"); out.write("datum\tthunk\tinit\tclass\tpdb\tinit_binds_pdb\tother_standin_binders\n")
c=collections.Counter()
for d,thk,ini,st,pdb,sp in info:
    sps=nw[d]; binds_pdb=any(x[3]==pdb and ini in x[8].split(",") for x in sps)
    other=[]
    for x in sps:
        if x[3]==pdb: continue
        bs=[b for b in x[8].split(",") if b and b!=thk]
        if bs: other.append(f"{x[3]}:{','.join(bs)}")
    if thk=="-": cl="no_thunk_row"
    elif binds_pdb and not other: cl="A_ep1_shape"
    elif binds_pdb: cl="A2_ep1_shape_plus_other_binders"
    else: cl="B_init_binds_standin"
    c[cl]+=1
    out.write("\t".join([d,thk,ini,cl,pdb,"y" if binds_pdb else "n"," | ".join(other) or "-"])+"\n")
print(c)
