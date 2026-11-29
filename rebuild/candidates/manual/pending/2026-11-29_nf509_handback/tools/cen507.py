#!/usr/bin/env python3
"""cen507.py (NF507): resumable compiled census of a row list (R506-3 class-scoped sets from tpcensus506.py), sources only, no locks.
usage: python3 tools/cen507.py <tag> <rows.txt> [--chunk N]      compile every uncached row in chunks (one vland per chunk, timeout 900)
       python3 tools/cen507.py <tag> <rows.txt> --read <pat.txt>  read: every symbol of every row's object containing a pattern line
Cache: work/symcache507/<key>.syms, key = sha1(Source + CompilerFlags + source text + the text of every rebuild/include header the source
includes, transitively), so a header landing re-keys exactly the rows it reaches (the NF481 key ignored headers).
Pause: if work/cen507_pause exists before a chunk, the run stops cleanly (relaunch resumes from the cache).
Output (--read): work/cen_<tag>/HITS.tsv (address, kind DEF / UND, symbol) and a per-pattern summary; rows not compiled are listed."""
import os, re, sys, json, struct, hashlib, subprocess
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = "/home/user/FableDecomp"
ROOT = f"{W}/work/rsroot"; LT = "tools/decomp_pipeline/linux_lane/lane_tools"
CLEAN = f"{R}/{LT}/naming_batch/clean.py"
tag, lst = sys.argv[1], sys.argv[2]; argv = sys.argv[3:]
chunk = int(argv[argv.index("--chunk") + 1]) if "--chunk" in argv else 300
CACHE = f"{W}/work/symcache507"; os.makedirs(CACHE, exist_ok=True)
P = f"{W}/work/cen_{tag}"; os.makedirs(P, exist_ok=True)
ps = open(f"{ROOT}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
    if a and kv.get("Source"): ent[a] = kv
INC = re.compile(r'#\s*include\s*[<"]([^">]+)[">]')
hcache = {}
def hdr_text(rel):
    if rel not in hcache:
        p = f"{R}/rebuild/include/{rel}"
        hcache[rel] = open(p, encoding="utf-8", errors="replace").read() if os.path.isfile(p) else None
    return hcache[rel]
def closure(text, base):
    seen, out, todo = set(), [], [(m.group(1), base) for m in INC.finditer(text)]
    while todo:
        i, b = todo.pop()
        for cand in (os.path.normpath(os.path.join(b, i)) if b else i, i):
            if cand in seen: break
            t = hdr_text(cand)
            if t is None: continue
            seen.add(cand); out.append(cand + "\0" + t)
            todo += [(m.group(1), os.path.dirname(cand)) for m in INC.finditer(t)]
            break
    return "".join(sorted(out))
rows = [x.strip() for x in open(lst).read().split() if x.strip()]
text, key = {}, {}
for a in rows:
    if a not in ent: continue
    p = f"{R}/rebuild/src/compiled/{ent[a]['Source']}"
    if not os.path.exists(p): continue
    t = open(p, encoding="utf-8", errors="replace").read(); text[a] = t
    key[a] = hashlib.sha1((ent[a]["Source"] + "\0" + ent[a].get("CompilerFlags", "") + "\0" + t + "\0" + closure(t, "")).encode("utf-8", "replace")).hexdigest()
def objsyms(path):
    d = open(path, "rb").read(); psym, nsym = struct.unpack_from("<II", d, 8); strt = d[psym + 18 * nsym:]; out = []; i = 0
    while i < nsym:
        o = psym + 18 * i; raw = d[o:o + 8]; sec = struct.unpack_from("<h", d, o + 12)[0]; naux = d[o + 17]
        nm = strt[struct.unpack_from("<I", raw, 4)[0]:].split(b"\0", 1)[0] if raw[:4] == b"\0\0\0\0" else raw.rstrip(b"\0")
        out.append(("UND" if sec == 0 else "DEF") + "\t" + nm.decode("latin1")); i += 1 + naux
    return out
if "--read" not in argv:
    todo = [a for a in rows if a in key and not os.path.exists(f"{CACHE}/{key[a]}.syms")]
    print("rows", len(rows), "catalogued", len(key), "to compile", len(todo), flush=True)
    cat = {l.split("\t")[0].lower(): l for l in open(f"{ROOT}/rebuild/oracles/auto-re-candidates.tsv").read().splitlines()[1:]}
    n = 0
    while todo:
        if os.path.exists(f"{W}/work/cen507_pause"): print("PAUSED", len(todo), "left", flush=True); break
        part, todo = todo[:chunk], todo[chunk:]; n += 1; d = f"{P}/c{n}"
        if os.path.exists(d): subprocess.run(["python3", CLEAN, W, d], capture_output=True)
        os.makedirs(d)
        rs = [dict(address=a, module=ent[a].get("Module", ""), name=a, source_cpp=text[a], test_cpp="", leaf="",
                   pass_pattern=ent[a].get("PassPattern", f"{a}_TEST PASS"),
                   **({"flags": [f for f in ent[a].get("CompilerFlags", "").split() if f not in ("/O2", "/Oy", "/W3")]}
                      if [f for f in ent[a].get("CompilerFlags", "").split() if f not in ("/O2", "/Oy", "/W3")] else {})) for a in part]
        json.dump({"result": {"authored": rs}}, open(f"{d}/payload.json", "w"))
        open(f"{d}/oracle.tsv", "w").write("address\tname\tlength\tbytes\n" + "".join("\t".join(cat[x["address"]].split("\t")[:4]) + "\n" for x in rs if x["address"] in cat))
        with open(f"{d}/vland.log", "w") as lf:
            subprocess.run(["timeout", "900", "python3", "-u", f"{LT}/vland.py", f"{d}/payload.json", f"{d}/oracle.tsv", "--recheck-landed"],
                           stdout=lf, stderr=subprocess.STDOUT, cwd=ROOT, env=dict(os.environ, LANDVERIFY_WORK=f"{d}/wd", FABLE_ROOT=ROOT))
        got = 0
        for a in part:
            o = f"{d}/wd/{a[:2]}/{a[2:4]}/{a}/{a}.obj"
            if os.path.exists(o):
                open(f"{CACHE}/{key[a]}.syms", "w", encoding="latin1").write("\n".join(objsyms(o))); got += 1
        print("chunk", n, len(part), "objects", got, "left", len(todo), flush=True)
        subprocess.run(["python3", CLEAN, W, f"{d}/wd"], capture_output=True)
    open(f"{P}/compile.done", "w").write("done\n")
else:
    pats = [l for l in open(argv[argv.index("--read") + 1]).read().splitlines() if l.strip()]
    hits, missing = [], []
    for a in rows:
        f = f"{CACHE}/{key.get(a, 'x')}.syms"
        if not os.path.exists(f): missing.append(a); continue
        for l in open(f, encoding="latin1").read().splitlines():
            k, s = l.split("\t", 1)
            for p in pats:
                if p in s: hits.append((a, k, s, p))
    with open(f"{P}/HITS.tsv", "w") as o:
        o.write("address\tkind\tsymbol\tpattern\n" + "".join("\t".join(h) + "\n" for h in hits))
    open(f"{P}/NOT_COMPILED.txt", "w").write("".join(a + "\n" for a in missing))
    print("rows", len(rows), "compiled", len(rows) - len(missing), "not compiled", len(missing), "hits", len(hits))
    import collections
    for p in pats:
        c = collections.Counter((h[1], h[2]) for h in hits if h[3] == p)
        for (k, s), v in sorted(c.items()): print(p[:50], k, s, v, "rows:", ",".join(sorted({h[0] for h in hits if h[2] == s and h[1] == k}))[:200])
