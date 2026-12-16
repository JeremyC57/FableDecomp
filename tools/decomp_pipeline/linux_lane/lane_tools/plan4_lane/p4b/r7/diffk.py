import json, re, collections, sys
res = json.load(open("c5_rb_feat.json"))
def split_args(s):
    depth=0; cur=""; args=[]
    for i,c in enumerate(s):
        if c=='<': depth+=1; cur+=c
        elif c=='>':
            if depth==0: args.append(cur.strip()); return args, i
            depth-=1; cur+=c
        elif c==',' and depth==0: args.append(cur.strip()); cur=""
        else: cur+=c
    return args, len(s)
def rewrite(d, name, keep):
    out=""; i=0
    pat=re.compile(r"(?<![A-Za-z_])"+re.escape(name)+"<")
    while True:
        m=pat.search(d,i)
        if not m: out+=d[i:]; return out
        out+=d[i:m.end()]
        args,j=split_args(d[m.end():])
        args=[rewrite_all(a) for a in args][:keep]
        out+=", ".join(args)+">"
        i=m.end()+j+1
NORMS=[]
def rewrite_all(d):
    for nm,k in NORMS: d=rewrite(d,nm,k)
    return d
def norm(d, steps):
    global NORMS
    if "acc" in steps: d=re.sub(r"^(private|public|protected): ","",d)
    if "const" in steps: d=re.sub(r"\) const$",")",d)
    NORMS=[]
    if "tree" in steps: NORMS.append(("std::_Rb_tree",2))
    if "iter" in steps: NORMS.append(("std::_Rb_tree_iterator",1))
    if "alloc" in steps:
        NORMS += [("std::vector",1),("std::list",1),("std::deque",1),("std::basic_string",1)]
    if NORMS: d=rewrite_all(d)
    if "ret" in steps: d=re.sub(r"struct std::_Rb_tree_node<.*?> \* __thiscall","struct std::_Rb_tree_node_base * __thiscall",d) if False else re.sub(r"^(.*?)struct std::_Rb_tree_node(?:_base|<.*>) \* __thiscall", r"\1NODEPTR __thiscall", d)
    if "keyconst" in steps: d=d.replace(" *const &"," * const&").replace(" * const&"," *&")
    return d
STEPS=["acc","const","tree","iter","alloc","ret","keyconst"]
def why(a,b):
    if a==b: return []
    # smallest set of steps making equal, greedy over subsets by size
    import itertools
    for k in range(1,len(STEPS)+1):
        for comb in itertools.combinations(STEPS,k):
            if norm(a,comb)==norm(b,comb): return list(comb)
    return ["other"]
tally=collections.Counter(); per=[]
for r in res:
    sps=r["sp"]
    # reference = header-form candidate: 5-arg tree, 2-arg iter, not map scope, not nontmpl
    def hdr(s):
        f=s["f"]; return not f["map_scope"] and not f["nontmpl_tree"] and all(n>=5 for n in f["tree_args"]) and all(n>=2 for n in f["iter_args"])
    H=[s for s in sps if hdr(s)]
    kinds=set()
    for s in sps:
        if s["f"]["map_scope"]: kinds.add("map_scope")
        if s["f"]["nontmpl_tree"]: kinds.add("nontemplate_tree")
    pairs=[]
    for i in range(len(sps)):
        for j in range(i+1,len(sps)):
            w=why(sps[i]["d"],sps[j]["d"]); pairs.append(w)
            for x in w: kinds.add(x)
    r["kinds"]=sorted(kinds); r["nhdr"]=len(H)
    tally[(" ".join(sorted(kinds)), len(H))]+=1
for k,v in sorted(tally.items(), key=lambda x:-x[1]): print(v, k)
json.dump(res, open("c5_rb_kinds.json","w"), indent=0)
