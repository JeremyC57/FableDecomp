import json, re, collections, sys, os
sys.path.insert(0, os.environ["S"] + "/plan3")
import nwlib
exec(open('final.py').read().split('tab=[]')[0])
d_all = nwlib.load()
sym2a = collections.defaultdict(set)
for a,e in d_all.items():
    for s in e["sp"]: sym2a[s["s"]].add(a)
tab=json.load(open('c5_rb_final.json'))
def kind_of(fl):
    k=set()
    for x in fl:
        if x.startswith("access_"): k.add("V2_access_letter")
        elif x=="short_template_args": k.add("V1_short_template_args")
        elif x=="map_scope_fake_member": k.add("V3_map_scope_member_not_in_STLport_map")
        elif x=="map_wrapper_scope": k.add("V3b_map_wrapper_scope")
        elif x.startswith("fake_class"): k.add("V4_fake_class_scope")
        elif x.startswith("find_not"): k.add("V5_find_not_member_template")
        elif x.startswith("bound_returns"): k.add("V6_bound_return_Link_type")
        elif x=="wrong_class_struct_key": k.add("V8_class_struct_key_letter")
    return k
rows=[]; gsum=collections.defaultdict(lambda: dict(addr=set(), binders=set(), selfresp=0))
out=open("R7_VARIANTS.tsv","w")
out.write("address\tverdict\tcanonical_spelling\tcanonical_in_table\tcanonical_other_addresses\tvariant_kinds\tnoncanonical_spellings(n_binders,self,std_owner,flags)\trespell_rows\n")
for r in tab:
    sp=r["sp"]; a=r["a"]
    if r["verdict"]=="CANON_EXISTS":
        c=sp[r["clean"][0]]
        canon=c["s"]; cin=c["t"]; others=",".join(sorted(sym2a[canon]-{a}))
    else:
        canon="-"; cin="-"; others="-"
    kinds=set(); nc=[]; resp=set()
    for s in sp:
        if r["verdict"]=="CANON_EXISTS" and s is sp[r["clean"][0]]: continue
        k=kind_of(s["flags"]) or {"V7_type_arguments"}
        if r["verdict"].startswith("IDENT"): k.add("V7_type_arguments")
        kinds|=k
        nc.append(f"{s['s']} (n={s['n']},self={'self' in s['b']},std={nwlib.std_owner(s['s']) or 'none'},{'/'.join(sorted(k))})")
        for b in s["b"]: resp.add(a if b=="self" else b)
        for kk in k:
            gsum[(r["verdict"].split()[0],kk)]["addr"].add(a)
            gsum[(r["verdict"].split()[0],kk)]["binders"] |= {a if b=="self" else b for b in s["b"]}
    r["kinds"]=sorted(kinds); r["canon"]=canon; r["resp"]=sorted(resp)
    out.write("\t".join([a, r["verdict"].split()[0], canon, cin, others or "-", " ".join(sorted(kinds)), " || ".join(nc), ",".join(sorted(resp))])+"\n")
out.close()
for k,v in sorted(gsum.items()): print(k, len(v["addr"]), "addresses", len(v["binders"]), "rows")
# combos for CANON_EXISTS
cc=collections.Counter(" ".join(r["kinds"]) for r in tab if r["verdict"]=="CANON_EXISTS")
for k,v in cc.most_common(): print(v,k)
print("canonical at another address:", sum(1 for r in tab if r["verdict"]=="CANON_EXISTS" and sym2a[r['canon']]-{r['a']}))
json.dump(tab, open("c5_rb_table.json","w"), indent=0)
