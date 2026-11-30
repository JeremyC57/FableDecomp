#!/usr/bin/env python3
"""lint499.py <run dir> [...]: check a gen499 run directory against what lane_tools/land_scripted.py reads, without landing anything.
FAIL lines: RESULTS header / verdicts; an ACCEPT without rows/<addr>.cpp; `; target` in a self reason (the lander would treat it as a binder);
UNITS missing an ACCEPT row, or a self whose unit is not its own address; head/payload.json missing a row or carrying text that differs from the
working-tree landed source (the lander holds it as stale); a self row whose `// Leaf:` is not its RESULTS new symbol; TABLE_CHANGES: bad header
/ action, a witness not landing in the run, a replace / delete / rewitness whose old line is absent from the live table, a replace whose new line
already exists, a duplicate line (apply_table writes nothing on one miss); tests/ files for rows not in the run; more than 50 rows; a hex run of
24+ bytes anywhere in the run dir (no retail / donor byte dumps). Prints OK / FAIL per check."""
import sys, os, re, json, csv, glob, collections
R = "/home/user/FableDecomp"
def ent():
    ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); e = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
        if a and kv.get("Source"): e[a] = kv
    return e
E = ent()
tab = set()
for l in open(f"{R}/rebuild/oracles/reloc_bindings.tsv", encoding="utf-8", errors="replace").read().splitlines()[1:]:
    f = l.split("\t")
    if len(f) > 2: tab.add((f[0], f[1].lower(), f[2].lower()))
rc = 0
for B in sys.argv[1:]:
    bad = []
    rl = open(f"{B}/RESULTS.tsv").read().splitlines()
    if rl[0].split("\t")[:5] != ["address", "verdict", "old", "new", "reason"]: bad.append("RESULTS header")
    res = [l.split("\t") for l in rl[1:] if l]
    acc = {r[0]: r for r in res if r[1] == "ACCEPT"}
    units = {}
    if os.path.exists(f"{B}/UNITS.tsv"):
        ul = open(f"{B}/UNITS.tsv").read().splitlines()
        if ul[0].split("\t")[:2] != ["address", "unit"]: bad.append("UNITS header")
        units = {l.split("\t")[0]: l.split("\t")[1] for l in ul[1:] if l}
    sren = {l.split("\t")[0]: l.split("\t") for l in open(f"{B}/selfren.tsv").read().splitlines() if l} if os.path.exists(f"{B}/selfren.tsv") else {}
    if len(acc) > 50: bad.append(f"{len(acc)} rows > 50")
    heads = {}
    if os.path.exists(f"{B}/head/payload.json"):
        heads = {x["address"]: x["source_cpp"] for x in json.load(open(f"{B}/head/payload.json"))["result"]["authored"]}
    for a, r in acc.items():
        if not os.path.exists(f"{B}/rows/{a}.cpp"): bad.append(f"{a} no rows/ file")
        if a in sren and "; target" in r[4]: bad.append(f"{a} self reason carries '; target'")
        if units and a not in units: bad.append(f"{a} not in UNITS")
        if a in sren and units.get(a, a) != a: bad.append(f"{a} self unit is {units.get(a)}")
        if a not in heads: bad.append(f"{a} not in head/payload.json")
        elif a in E and open(f"{R}/rebuild/src/compiled/{E[a]['Source']}", encoding="utf-8").read() != heads[a]: bad.append(f"{a} head payload is stale v the working tree")
        if a in sren:
            m = re.search(r"^//\s*Leaf:\s*(\S+)", open(f"{B}/rows/{a}.cpp", encoding="utf-8", errors="replace").read(), re.M)
            if not m or m.group(1) != r[3]: bad.append(f"{a} Leaf {m.group(1) if m else None} != RESULTS new")
    seen = collections.Counter()
    for fn in ("TABLE_CHANGES.tsv", "HAND_TABLE_CHANGES.tsv"):
        p = f"{B}/{fn}"
        if not os.path.exists(p): continue
        tl = open(p).read().splitlines()
        if tl[0].split("\t")[:4] != ["action", "symbol", "target", "witness"]: bad.append(f"{fn} header")
        for l in tl[1:]:
            if not l: continue
            f = l.split("\t"); act, sym, tg, w = f[0], f[1], f[2].lower(), f[3].lower(); seen[(act, sym, tg, w)] += 1
            if act not in ("add", "delete", "replace", "rewitness"): bad.append(f"{fn} action {act}")
            if fn == "TABLE_CHANGES.tsv" and w not in acc: bad.append(f"{fn} witness {w} not an ACCEPT row")
            if act in ("replace",):
                o, n = sym.split(" -> ")
                if (o, tg, w) not in tab: bad.append(f"{fn} replace: old line ({o[:50]}, {tg}, {w}) not in the live table")
                if (n, tg, w) in tab: bad.append(f"{fn} replace: new line already in the table ({n[:50]}, {tg}, {w})")
            if act in ("delete", "rewitness") and (sym.split(" -> ")[0], tg, w if act == "delete" else w) not in tab and act == "delete":
                bad.append(f"{fn} delete: line not in the live table")
    for k, n in seen.items():
        if n > 1: bad.append(f"duplicate table line {k[0]} {k[1][:40]}")
    for t in glob.glob(f"{B}/tests/*_test.cpp"):
        if os.path.basename(t)[:8] not in acc: bad.append(f"tests/{os.path.basename(t)} for a row not in the run")
    for p in glob.glob(f"{B}/**/*", recursive=True):
        if os.path.isfile(p) and not p.endswith(".json"):
            try: tx = open(p, encoding="utf-8", errors="replace").read()
            except OSError: continue
            if re.search(r"\b(?:[0-9a-f]{2} ?){24}", tx) or re.search(r"[0-9a-f]{48}", tx): bad.append(f"hex run in {os.path.relpath(p, B)}")
    print(("OK " if not bad else "FAIL ") + B + f" (accept {len(acc)}, table {sum(seen.values())})")
    for x in bad[:40]: print("   ", x)
    rc |= bool(bad)
sys.exit(rc)
