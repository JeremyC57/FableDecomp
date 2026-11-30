#!/usr/bin/env python3
"""symcache_seed481.py <payload.json> <wd> [<payload.json> <wd> ...]: seed the census symbol cache (work/symcache, see ref_scan.py) from
any finished vland --recheck-landed run: for each authored row whose object exists under <wd>/<aa>/<bb>/<addr>/<addr>.obj, store its
symbol-table names under sha1(Source + CompilerFlags + source_cpp). Only rows whose payload source is still the landed source are seeded
(a stale source would key a wrong object). Run from the repo root (or rsroot) with FABLE_ROOT set."""
import sys, os, json, hashlib, struct
sys.path.insert(0, "tools/decomp_pipeline"); argv = sys.argv[1:]; sys.argv = ["x"]
import naming_status as ns
ent = ns.landed_rows()
CACHE = os.environ.get("CACHE481", os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "work", "symcache")); os.makedirs(CACHE, exist_ok=True)
def objsyms(path):
    d = open(path, "rb").read(); psym, nsym = struct.unpack_from("<II", d, 8); strt = d[psym + 18 * nsym:]; out = set(); i = 0
    while i < nsym:
        o = psym + 18 * i; raw = d[o:o + 8]; naux = d[o + 17]
        nm = strt[struct.unpack_from("<I", raw, 4)[0]:].split(b"\0", 1)[0] if raw[:4] == b"\0\0\0\0" else raw.rstrip(b"\0")
        out.add(nm.decode("latin1")); i += 1 + naux
    return out
n = 0
for p, wd in zip(argv[0::2], argv[1::2]):
    for x in json.load(open(p))["result"]["authored"]:
        a = x["address"]; e = ent.get(a); o = f"{wd}/{a[:2]}/{a[2:4]}/{a}/{a}.obj"
        if not e or not os.path.exists(o): continue
        if open("rebuild/src/compiled/" + e["Source"], encoding="utf-8", errors="replace").read() != x["source_cpp"]: continue
        k = hashlib.sha1((e["Source"] + "\0" + (e.get("CompilerFlags") or "") + "\0" + x["source_cpp"]).encode("utf-8", "replace")).hexdigest()
        open(f"{CACHE}/{k}.syms", "w", encoding="latin1").write("\n".join(sorted(objsyms(o)))); n += 1
print("seeded", n)
