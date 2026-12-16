import sys, os, re, collections
sys.path.insert(0, os.environ["S"] + "/plan3")
import nwlib
d = nwlib.load()
RB = re.compile(r"_Rb_tree|_Rb_global|_Rb_tree_node_base")
out = []
for a, e in d.items():
    if e["status"] not in nwlib.OPEN: continue
    sps = e["sp"]
    if not sps: continue
    if not all(("@std@@" in s["s"]) or s["s"].startswith("??_7") for s in sps): continue
    if not any(RB.search(nwlib.scope(s["s"])) for s in sps): continue
    out.append((a, e))
print(len(out), file=sys.stderr)
for a, e in out:
    print(f"## {a}\t{e['status']}\t{e['tracker']}")
    for s in e["sp"]:
        print(f"\t{s['s']}\tcls={s['c']}\tt={s['t']}\tn={s['n']}\tb={','.join(s['b'])}\tstd={nwlib.std_owner(s['s'])}\tsc={nwlib.scope(s['s'])}")
