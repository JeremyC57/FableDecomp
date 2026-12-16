import json, re, collections, sys, os
sys.path.insert(0, os.environ["S"] + "/plan3")
import nwlib
d_all = nwlib.load()
selfof = {}
for a,e in d_all.items():
    for s in e["sp"]:
        if "self" in s["b"]: selfof.setdefault(a, []).append(s["s"])
tip = set()
for l in open(os.environ["S"]+"/wt_p4b/rebuild/oracles/reloc_bindings.tsv"):
    p=l.split("\t"); tip.add((p[0], p[1].strip().lower()))
tab=json.load(open('c5_rb_table.json'))
def inst(sym):
    m=re.match(r"^\?\??\$?[^@]*@(\?\$_Rb_tree@.*?@std@@)", sym)
    return nwlib.scope(sym)
def tree_inst_key(sym):
    # the mangled class part ?$_Rb_tree@...@std@@ up to access letter: approximate via demangle-free: find '?$_Rb_tree@' start and take text to first '@std@@' followed by an access letter
    i=sym.find("?$_Rb_tree@")
    if i<0: return None
    m=re.search(r"@std@@[A-Z][A-E]", sym[i:])
    return sym[i:i+m.start()] if m else None
cls=collections.Counter(); per=[]
missing_tip=[]
for r in tab:
    for s in r["sp"]:
        if s["t"]=="y" and (s["s"], r["a"]) not in tip: missing_tip.append((r["a"], s["s"][:80]))
    if r["verdict"]!="CANON_EXISTS": continue
    can=r["sp"][r["clean"][0]]
    ck=tree_inst_key(can["s"])
    for s in r["sp"]:
        if s is can: continue
        for b in s["b"]:
            if b=="self": k="self_row"
            else:
                ss=selfof.get(b, [])
                if not ss: k="binder_no_self_spelling(unread/other)"
                elif any(tree_inst_key(x)==ck and ck for x in ss): k="binder_member_same_tree"
                elif any(nwlib.std_owner(x)=="std" for x in ss): k="binder_other_std_member"
                else: k="binder_nonmember"
            for kk in r["kinds"]: cls[(kk,k)]+=1
            per.append((r["a"], " ".join(r["kinds"]), b, k))
for k,v in sorted(cls.items()): print(v,k)
print("t=y spellings missing at tip:", len(missing_tip)); print(missing_tip[:10])
open("BINDER_SPLIT.tsv","w").write("address\tkinds\tbinder\tbinder_class\n"+"".join("\t".join(x)+"\n" for x in per))
