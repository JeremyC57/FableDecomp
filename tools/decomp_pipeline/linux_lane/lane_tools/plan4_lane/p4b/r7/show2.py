import json, re, sys
from simp import simp
res=json.load(open("c5_rb_kinds.json"))
want=sys.argv[1]; nh=int(sys.argv[2]) if len(sys.argv)>2 else None
for r in res:
    if " ".join(r["kinds"])!=want: continue
    if nh is not None and r["nhdr"]!=nh: continue
    print(f"## {r['a']}")
    for s in r["sp"]:
        print(f"   n={s['n']} t={s['t']} self={'self' in s['b']} b={','.join(x for x in s['b'] if x!='self')}")
        print(f"     {simp(s['d'])[:330]}")
