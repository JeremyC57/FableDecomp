import sys, os, re, collections, json
sys.path.insert(0, os.environ["S"] + "/plan3")
import nwlib
d = nwlib.load()
RB = re.compile(r"^(_Rb_tree<>|_Rb_global<>|std::_Rb_tree_node_base|std::_Rb_tree|_Rb_tree_iterator<>|std::_Rb_global)")
res = []
fam = collections.Counter()
for a, e in d.items():
    if e["status"] != "split_unknown": continue
    sp = e["sp"]
    if not all(s["c"] == "compiler_std" for s in sp): continue
    names = sorted(s["s"] for s in sp)
    if any(re.match(r"^_\$E\d+$", n) for n in names): continue
    lettersonly = len({re.sub(r"@@[A-Z][A-E]?", "@@", re.sub(r"[UV](?=[\?A-Za-z_])", "U", n)) for n in names}) == 1
    best = next((s for s in sp if s["c"] == "compiler_std"), sp[0])
    grp = nwlib.scope(best["s"])
    fam[grp] += 1
    if any(RB.match(nwlib.scope(s["s"])) for s in sp):
        res.append(dict(a=a, grp=grp, kind="std_key_letters" if lettersonly else "std_variants", sp=[dict(s=s["s"], t=s["t"], n=s["n"], b=s["b"], std=nwlib.std_owner(s["s"]), sc=nwlib.scope(s["s"])) for s in sp]))
print("C5 total", sum(fam.values()), file=sys.stderr)
print("rb", len(res), file=sys.stderr)
json.dump(res, open("c5_rb.json", "w"), indent=0)
