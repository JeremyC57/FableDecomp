# mivt.py <obj> <rec.json|-> : by-hand MI vftable check: each emitted ??_7CComponent slot symbol v the retail slot target's self /
# bindings (rtti-vtables-full.tsv). Prints per vftable counts and every non-agreeing slot: SELF (= target self), BOUND (a binding of the
# target), NEW (target has no self/binding: a derived add), CONFLICT (target has another self/binding).
import sys,subprocess,re,collections,os
W=os.environ["W"]; o=sys.argv[1]
VT={"??_7CList@NUISystem@@6BCUIInterface@1@@":"012462e4","??_7CList@NUISystem@@6BCObserver@1@@":"012462bc","??_7CList@NUISystem@@6BCActionParam@1@@":"012462b4"}
t=subprocess.run(["llvm-objdump","-t",o],capture_output=True,text=True).stdout
sec={}
for l in t.splitlines():
    m=re.search(r"\(sec\s+(\d+)\).*\s(\S+)$",l)
    if m and m.group(2) in VT: sec[int(m.group(1))]=m.group(2)
r=subprocess.run(["llvm-readobj","-r",o],capture_output=True,text=True).stdout
cur=None; slots=collections.defaultdict(dict)
for l in r.splitlines():
    m=re.match(r"\s*Section \((\d+)\)",l)
    if m: cur=int(m.group(1)); continue
    m=re.match(r"\s*0x([0-9A-F]+) IMAGE_REL_I386_DIR32 (\S+)",l)
    if m and cur in sec: slots[sec[cur]][int(m.group(1),16)//4]=m.group(2)
rt=collections.defaultdict(dict)
for l in open(W+"/rebuild/manifest/rtti-vtables-full.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>3 and q[1] in VT.values(): rt[q[1]][int(q[2])]=q[3]
selfs=collections.defaultdict(set); bind=collections.defaultdict(set)
for l in open(W+"/rebuild/oracles/self_symbols.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>1: selfs[q[0]].add(q[1])
for l in open(W+"/rebuild/oracles/reloc_bindings.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>1: bind[q[1]].add(q[0])
for v,va in VT.items():
    s=slots.get(v,{}); c=collections.Counter()
    if len(s)!=len(rt[va]): print(v,"SLOT COUNT",len(s),"retail",len(rt[va]))
    for i in sorted(s):
        sym=s[i]; tg=rt[va].get(i,"?")
        if sym in selfs[tg]: k="SELF"
        elif sym in bind[tg]: k="BOUND"
        elif not (selfs[tg]|bind[tg]): k="NEW"
        else: k="CONFLICT"
        c[k]+=1
        if k in ("NEW","CONFLICT"): print(f"  {k}\t{v[4:30]}#{i}\t{tg}\t{sym}\thas={sorted(selfs[tg]|bind[tg])[:2]}")
    print(v,va,dict(c))
