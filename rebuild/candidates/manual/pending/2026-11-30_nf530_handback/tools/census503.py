#!/usr/bin/env python3
"""census503.py <batch...>: old- and new-name census for thunk503 units. Old: every identifier the HEAD owner / thin texts define (the
stand-in static, its struct, the thunk's function, the stand-in datum global) grepped whole-word in every landed source and test outside the
unit, plus every reloc_bindings.tsv line naming those symbols. New: every landed source outside the unit that DEFINES the datum (a
`Type Scope::Member;` / namespace definition line, or an `_$E` row binding the datum address) and every object symbol definer via the table.
Also the HEAD v NEW `??_7` / `??_G` / `??_E` definer sets of the unit objects, with a planted control (a fake `??_7CPlanted@@6B@` DEF)."""
import sys, os, re, json, subprocess, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, W + "/tools"); import nf
R = "/home/user/FableDecomp"; C = f"{R}/rebuild/src/compiled"; TS = f"{R}/rebuild/tests"
files = []
for root in (C, TS):
    for dp, dn, fn in os.walk(root):
        for f in fn:
            if f.endswith(".cpp"): files.append(os.path.join(dp, f))
texts = {}
def txt(p):
    if p not in texts: texts[p] = open(p, encoding="utf-8", errors="replace").read()
    return texts[p]
tab = [l.rstrip("\n").split("\t") for l in open(f"{R}/rebuild/oracles/reloc_bindings.tsv", encoding="utf-8")][1:]
for b in sys.argv[1:]:
    B = f"{W}/batches/{b}"; V = f"{W}/work/th_{b}"; prep = json.load(open(f"{V}/prep.json"))
    side = {l.split("\t")[0]: l.split("\t") for l in open(f"{B}/DATUM_WITNESSES.tsv").read().splitlines()[1:]}
    out = []
    for own, th, dat in prep["pairs"]:
        unit = {str(nf.src_of(own)), str(nf.src_of(th)), str(nf.test_of(own)), str(nf.test_of(th))}
        ot, tt = txt(str(nf.src_of(own))), txt(str(nf.src_of(th)))
        ids = set(re.findall(r"^(?:struct|class)\s+(\w+)", ot, re.M) + re.findall(r"^\w[\w\s\*]*?\b(g_\w+)\s*;", ot, re.M))
        ids |= set(re.findall(r"\b(Release_[0-9a-f]{8}|DisplayProgress|GlobalMethodTailThunk_[0-9a-f]{8})\s*\(\s*\)\s*$", tt, re.M))
        ids |= set(re.findall(r"\b(g_pointer_[0-9a-f]{8})\b", tt))
        hits = collections.defaultdict(list)
        for p in files:
            if p in unit: continue
            t = txt(p)
            for i in ids:
                if i in t and re.search(r"\b" + re.escape(i) + r"\b", t): hits[i].append(os.path.relpath(p, R))
        th_lines = [f for f in tab if any(re.search(r"\b" + re.escape(i) + r"\b", f[0]) for i in ids) and f[2] not in (own, th)]
        sym = side[th][2]; m = re.match(r"\?(\w+)@(.*?)@@[0-9]", sym); member = m.group(1); scope = m.group(2).split("@")[0]
        defs = []
        for p in files:
            if p in unit or "/tests/" in p: continue
            t = txt(p)
            if member in t and re.search(r"^[^/\n]*\b" + re.escape(member) + r"\s*;", t, re.M) and re.search(r"^[^/\n(]*(?:" + re.escape(scope) + r"\s*(?:<[^>]*>)?\s*::\s*)" + re.escape(member) + r"\s*;", t, re.M):
                defs.append(os.path.relpath(p, R))
        out.append(f"{own}/{th}\told identifiers {sorted(ids)}: source/test hits outside the unit {dict(hits) or 'none'}; table lines outside the unit {[(f[0][:40], f[2]) for f in th_lines] or 'none'}\tnew datum {sym}: other landed definers {defs or 'none'}")
        # ??_7 / ??_G / ??_E definers HEAD v NEW (+ planted control)
        def vt(o): return {x[4:] for x in nf.ext_syms(o) if x.startswith("DEF ??_7") or x.startswith("DEF ??_G") or x.startswith("DEF ??_E")}
        def obj(k, a): return f"{V}/{k}/wd/{a[:2]}/{a[2:4]}/{a}/{a}.obj"
        h = vt(obj("ph", own)) | vt(obj("ph", th)); n = vt(obj("pn", own))
        plant = n | {"??_7CPlanted@@6B@"}
        out.append(f"{own}/{th}\tvftable / deleting-dtor definers HEAD {sorted(h) or 'none'} NEW {sorted(n) or 'none'}: {'EQUAL' if h == n else 'DIFFER'}; planted control {'FLAGS' if plant != h else 'MISSED'}")
    open(f"{B}/evidence/census.txt", "w").write("\n".join(out) + "\n"); print("\n".join(out))
