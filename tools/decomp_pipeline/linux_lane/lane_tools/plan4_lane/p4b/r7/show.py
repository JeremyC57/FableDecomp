import json, re, sys
res = json.load(open("c5_rb_feat.json"))
def simp(d):
    # abbreviate common long types
    d = re.sub(r"class std::allocator<[^<>]*(?:<[^<>]*(?:<[^<>]*>[^<>]*)*>[^<>]*)*>", "A", d)
    d = re.sub(r"struct std::less<[^<>]*(?:<[^<>]*>[^<>]*)*>", "L", d)
    d = re.sub(r"struct std::_Select1st<[^<>]*(?:<[^<>]*(?:<[^<>]*>[^<>]*)*>[^<>]*)*>", "S1", d)
    d = re.sub(r"struct std::_Identity<[^<>]*(?:<[^<>]*>[^<>]*)*>", "Id", d)
    d = d.replace("struct std::","").replace("class std::","").replace("std::","").replace("class ","").replace("struct ","").replace("__thiscall ","")
    return d
for r in res:
    if len(sys.argv)>1 and sys.argv[1] not in r["sig"]: continue
    print(f"## {r['a']} [{r['sig']}]")
    for s in r["sp"]:
        print(f"   n={s['n']} t={s['t']} self={'self' in s['b']} b={','.join(x for x in s['b'] if x!='self')}")
        print(f"     {simp(s['d'])}")
