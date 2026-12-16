import os, collections, sys
W=os.environ["W"]; D=W+"/rebuild/candidates/manual/naming/plan4/EINIT_DATUMS.tsv"
N=W+"/rebuild/candidates/manual/pending/2026-12-15_naming_census/NAMING_WORK.tsv"
tab=collections.defaultdict(list); bysym=collections.defaultdict(list)
for l in open(W+"/rebuild/oracles/reloc_bindings.tsv",errors="replace").read().splitlines()[1:]:
    q=l.split("\t")
    if len(q)>2: tab[(q[0],q[1].lower())].append(q[2].lower())
nw=collections.defaultdict(list)
for l in open(N,errors="replace").read().splitlines()[1:]:
    q=l.split("\t"); nw[q[0]].append(q)
out=open("pool2.tsv","w"); info=open("pool2_info.tsv","w")
info.write("datum\tthunk\tinit(_$E2 binder)\tinit_status\tpdb\tspellings(binders)\n")
rows=[l.rstrip("\n").split("\t") for l in open(D).read().splitlines()[1:]]
for q in rows:
    if q[1]!="split_fixable" or q[6]=="y": continue
    datum,thk=q[0],q[5].strip()
    ini=q[4].strip()
    e2=tab.get(("_$E2",thk),[]) if thk else []
    if thk and e2: ini2=e2[0]
    else: ini2=ini
    st=",".join(sorted({x[2] for x in nw.get(ini2,[])})) if ini2 else "-"
    sp=" || ".join(f"{x[3]}[{x[4]}] ({x[8][:90]})" for x in nw.get(datum,[]))
    q2=list(q); q2[4]=ini2
    out.write("\t".join(q2)+"\n")
    info.write("\t".join([datum,thk or "-",ini2 or "-",st,q[10],sp])+"\n")
