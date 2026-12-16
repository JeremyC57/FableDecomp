import json, re, collections, sys, os
sys.path.insert(0, os.environ["S"] + "/plan3")
import nwlib
from simp import simp
res = json.load(open("c5_rb_kinds.json"))
PRIV = {"_M_insert","_M_copy","_M_erase","_M_empty_initialize","_M_find","_M_lower_bound","_M_upper_bound"}
PROT = {"_M_create_node","_M_clone_node","_M_root","_M_leftmost","_M_rightmost","_S_left","_S_right","_S_parent","_S_value","_S_key","_S_color","_S_minimum","_S_maximum"}
MAP_API = {"clear","erase","insert","find","count","lower_bound","upper_bound","equal_range","operator[]","swap","begin","end","size","empty","~map","map","operator=","~set","set","key_comp","value_comp","rbegin","rend","max_size","get_allocator"}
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
def qname(d):
    m = re.search(r"__(?:thiscall|cdecl|fastcall|stdcall) (.*?)\((?!void\))", d) or re.search(r"__(?:thiscall|cdecl|fastcall|stdcall) (.*?)\(", d)
    return m.group(1) if m else ""
def fn_of(d):
    q = qname(d)
    # last component after top-level '::'
    depth=0; last=0
    for i,c in enumerate(q):
        if c=='<': depth+=1
        elif c=='>': depth-=1
        elif c==':' and depth==0 and q[i:i+2]=='::': last=i+2
    f = q[last:]
    return re.sub(r"<.*>$","",f), q[:max(last-2,0)]
def flags(s):
    d=s["d"]; f=s["f"]; fl=[]
    fn, scope = fn_of(d)
    s["fn"]=fn; s["scope"]=scope
    sm = re.match(r"^std::(map|set|multimap|multiset)<", scope)
    if any(n<5 for n in f["tree_args"]) or any(n<2 for n in f["iter_args"]): fl.append("short_template_args")
    for nm in ("vector","list","deque"):
        for m in re.finditer(r"std::"+nm+"<", d):
            a,_=split_args(d[m.end():])
            if len(a)<2: fl.append("short_template_args"); break
    if sm:
        fl.append("map_wrapper_scope" if fn in MAP_API else "map_scope_fake_member")
    elif not (scope.startswith("std::_Rb_tree<") or scope.startswith("std::_Rb_tree_iterator<") or scope.startswith("std::_Rb_global<") or scope=="std::_Rb_tree_node_base" or scope.startswith("std::_Rb_tree_base")):
        fl.append("fake_class_scope:"+re.sub(r"<.*","<>",scope))
    if re.search(r"V\?\$less@|U\?\$allocator@|V\?\$pair@|V\?\$_Select1st@|V\?\$_Identity@|V\?\$_Rb_tree_iterator@|V\?\$_Nonconst_traits@|V\?\$_Const_traits@|V\?\$_Rb_tree_node@|U\?\$_Rb_tree@|U\?\$vector@|U\?\$list@|U\?\$map@", s["s"]): fl.append("wrong_class_struct_key")
    exp = "private" if fn in PRIV else "protected" if fn in PROT else "public"
    if scope.startswith("std::_Rb_tree<") and f["acc"]!=exp: fl.append(f"access_{f['acc']}_not_{exp}")
    if fn in ("_M_find","find") and scope.startswith("std::_Rb_tree<") and not s["s"].startswith("??$"): fl.append("find_not_member_template(D1)")
    if fn in ("_M_lower_bound","_M_upper_bound") and "_Rb_tree_node<" in d.split("__thiscall")[0]: fl.append("bound_returns_Link_type(4.6.2)_not_header_Base_ptr")
    return sorted(set(fl))
def tnorm(d):
    d=re.sub(r"^(private|public|protected): ","",d); d=re.sub(r"\) const$",")",d)
    d=re.sub(r"\b(_M_find|find)<[^()]*?>\(",r"\1(",d)
    if re.search(r"std::(map|multimap)<.*>::insert\(",d): d=re.sub(r"::insert\(","::insert_unique(",d)
    d=re.sub(r"std::_Rb_tree<([^<>,]+)>::",r"std::_Rb_tree<\1, \1>::",d)
    d=re.sub(r"struct std::_Rb_tree_node<.*?> \* __thiscall","NODEPTR __thiscall",d) 
    d=re.sub(r"struct std::_Rb_tree_node_base \* __thiscall","NODEPTR __thiscall",d)
    # map<K,V,...>:: -> _Rb_tree<K, pair<K const,V>>::
    m=re.search(r"(?<![A-Za-z_:])(?:(?:class|struct) )?std::(map|multimap|set|multiset)<",d)
    if m:
        a,j=split_args(d[m.end():]); K=a[0]
        Kc = K+"const" if K.endswith("*") else K+" const"
        if m.group(1) in ("map","multimap"): rep="class std::_Rb_tree<"+K+", struct std::pair<"+Kc+", "+a[1]+">>"
        else: rep="class std::_Rb_tree<"+K+", "+K+">"
        d=d[:m.start()]+rep+d[m.end()+j+1:]
    out=d
    for nm,k in (("std::_Rb_tree",2),("std::_Rb_tree_iterator",1),("std::vector",1),("std::list",1),("std::deque",1)):
        res2=""; i=0; pat=re.compile(r"(?<![A-Za-z_])"+re.escape(nm)+"<")
        while True:
            mm=pat.search(out,i)
            if not mm: res2+=out[i:]; break
            res2+=out[i:mm.end()]; a,j=split_args(out[mm.end():]); res2+=", ".join(a[:k])+">"; i=mm.end()+j+1
        out=res2
    out=out.replace(" *const &"," *&").replace("class ","").replace("struct ","")
    return out
tab=[]
for r in res:
    for s in r["sp"]:
        s["flags"]=flags(s)
    clean=[s for s in r["sp"] if not s["flags"] or s["flags"]==["bound_returns_Link_type(4.6.2)_not_header_Base_ptr"]]
    norms={tnorm(s["d"]) for s in r["sp"] if not any(x.startswith("fake_class_scope") for x in s["flags"])}
    types_differ = len(norms)>1
    if types_differ: verdict="IDENTITY (type arguments differ: one is another instance)"
    elif len(clean)==1: verdict="CANON_EXISTS"
    elif len(clean)>1: verdict="CANON_EXISTS_MULTI?"
    else: verdict="CANON_CONSTRUCT"
    r["verdict"]=verdict; r["clean"]=[r["sp"].index(s) for s in clean]
    tab.append(r)
json.dump(tab, open("c5_rb_final.json","w"), indent=0)
c=collections.Counter(r["verdict"] for r in tab); print(c)
fc=collections.Counter()
for r in tab:
    for s in r["sp"]:
        for x in s["flags"]: fc[x.split(":")[0] if x.startswith("fake") else x]+=1
for k,v in fc.most_common(): print(v,k)
