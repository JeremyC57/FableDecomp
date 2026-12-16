import json, re, collections
res = json.load(open("c5_rb.json"))
raw = open("undname_raw.txt").read().split("\n\n")
dem = {}
for blk in raw:
    ls = blk.strip("\n").split("\n")
    if len(ls) >= 2: dem[ls[0]] = ls[1]
def split_args(s):
    # s starts after '<'; return list of top-level args and rest index
    depth=0; cur=""; args=[]; i=0
    while i < len(s):
        c=s[i]
        if c=='<': depth+=1; cur+=c
        elif c=='>':
            if depth==0: args.append(cur.strip()); return args, i
            depth-=1; cur+=c
        elif c==',' and depth==0: args.append(cur.strip()); cur=""
        else: cur+=c
        i+=1
    return args, i
def tmpl_uses(d, name):
    out=[]
    for m in re.finditer(r"std::"+name+"<", d):
        a,_=split_args(d[m.end():]); out.append(len(a))
    return out
def feats(sym):
    d = dem.get(sym, "")
    f = {}
    m = re.match(r"^(private|public|protected): ", d); f["acc"] = m.group(1) if m else "-"
    f["const"] = d.rstrip().endswith(") const")
    # qualified function name: find ' __thiscall ' or '__cdecl ' then name
    m = re.search(r"__(?:thiscall|cdecl|fastcall|stdcall) (.*?)\(", d)
    qn = m.group(1) if m else d
    f["qn_scope"] = re.sub(r"<.*>", "<>", qn.rsplit("::",1)[0]) if "::" in qn else ""
    f["tree_args"] = tmpl_uses(d, "_Rb_tree")
    f["iter_args"] = tmpl_uses(d, "_Rb_tree_iterator")
    f["map_scope"] = bool(re.match(r"std::(map|set|multimap|multiset)<", qn))
    f["nontmpl_tree"] = "std::_Rb_tree::" in qn
    return f, d
rows=[]
for r in res:
    for s in r["sp"]:
        f,d = feats(s["s"])
        s["f"]=f; s["d"]=d
json.dump(res, open("c5_rb_feat.json","w"), indent=0)
# variant signature per address
sig=collections.Counter()
for r in res:
    parts=[]
    for s in r["sp"]:
        f=s["f"]
        tags=[]
        if f["nontmpl_tree"]: tags.append("NONTMPL")
        if f["map_scope"]: tags.append("MAPSCOPE")
        if any(n<5 for n in f["tree_args"]): tags.append("SHORTTREE")
        if any(n<2 for n in f["iter_args"]): tags.append("SHORTITER")
        tags.append(f["acc"][:3]+("C" if f["const"] else ""))
        parts.append("+".join(tags))
    r["sig"]=" | ".join(sorted(parts))
    sig[r["sig"]]+=1
for k,v in sig.most_common(): print(v,k)
json.dump(res, open("c5_rb_feat.json","w"), indent=0)
