#!/usr/bin/env python3
"""gates.py <workdir>: the per-row landing gates of a graded payload, from what the grader left. <workdir> holds payload.json,
oracle.tsv, grade.log (a vgrade / verify_and_land log) and lvw/ (its LANDVERIFY_WORK). Run with the lane env (objdump, FABLE_ROOT).
Out: <workdir>/gates.tsv, one line per row:
  address grade test warns leaf pdb_sets descriptive purity_src purity_test banned own_split pairs new_table split_pairs definers strong_extra name
    grade/test/warns  the log's line and WARN tokens       pdb_sets  name sets holding the leaf (egor / fablewin / egod)
    descriptive       descriptive_names basis for the row's address ('-' none; '!' prefix = a different symbol is registered)
    purity_*          crawl/purity.classify of source / test    banned  __asm / naked / _emit / alternatename / #pragma comment(linker
    own_split         table symbols bound to the row's own address other than the leaf (';'-joined)
    pairs / new_table relocation identity pairs of the leaf (reloc_identity.check, the grader's mapping) / how many the table lacks
    split_pairs       pairs whose target the table binds to another symbol ("sym!=other@target")
    definers          symbols the object defines that a landed row defines or the table binds to a landed address ("sym[sel]@addr")
    strong_extra      symbols other than the leaf that the object defines strongly (non-COMDAT or selection 1)
Also <workdir>/pairs/<addr>.tsv (symbol target witness: the table lines the witness would derive) and defs/<addr>.tsv (every defined
external: symbol sel size sha1), defs/<addr>.definers.tsv and .alldef.tsv (addr definer symbol sel) for tools/linkdup.sh / mkrun.sh."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool or worktree tree
import sys, os, re, json, csv
K = os.path.abspath(sys.argv[1]); HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, ".."))
import coff, c32env as E
R = os.environ.get("FABLE_ROOT") or E.W; sys.path.insert(0, f"{R}/tools/decomp_pipeline"); sys.path.insert(0, f"{R}/tools/decomp_pipeline/crawl")
import verify_and_land as V, reloc_identity as RI, purity as PU
BANNED = re.compile(r"__asm|\bnaked\b|\b_emit\b|alternatename|#\s*pragma\s+comment\s*\(\s*linker")
pay = json.load(open(f"{K}/payload.json"))["result"]["authored"]
orc = {r["address"].lower(): r for r in csv.DictReader(open(f"{K}/oracle.tsv", encoding="utf-8-sig"), delimiter="\t")}
log = open(f"{K}/grade.log", errors="replace").read().splitlines() if os.path.exists(f"{K}/grade.log") else []
G, WARN = {}, {}
for l in log:
    m = re.match(r"^([0-9a-f]{8}) +(\S+) +(\S+)", l)
    if not m: continue
    if m.group(2) == "WARN": WARN.setdefault(m.group(1), []).append(m.group(3).split(":")[0])
    else: G[m.group(1)] = (m.group(2), m.group(3))
tab = E.table(f"{R}/rebuild/oracles/reloc_bindings.tsv")
bytgt, have = {}, set()
for t in tab:
    if len(t) >= 2: bytgt.setdefault(t[1].lower(), set()).add(t[0]); have.add((t[0], t[1].lower()))
sym2tgt = {}
for t in tab:
    if len(t) >= 2: sym2tgt.setdefault(t[0], set()).add(t[1].lower())
selfsym = {}
for l in open(f"{R}/rebuild/oracles/self_symbols.tsv").read().splitlines()[1:]:
    q = l.split("\t")
    if len(q) > 1 and q[1]: selfsym.setdefault(q[1], set()).add(q[0].lower())
ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig").read()
landed = set(a.lower() for a in re.findall(r"Address = '([0-9a-fA-F]{8})'", ps))
desc = {}
for l in open(f"{R}/rebuild/oracles/descriptive_names.tsv").read().splitlines()[1:]:
    q = l.split("\t")
    if len(q) > 2: desc[q[0].lower()] = (q[1], q[2])
PDB = E.pdb_sets()
os.makedirs(f"{K}/pairs", exist_ok=True); os.makedirs(f"{K}/defs", exist_ok=True)
H = "address grade test warns leaf pdb_sets descriptive purity_src purity_test banned own_split pairs new_table split_pairs definers strong_extra name".split()
out = ["\t".join(H)]
for e in pay:
    a = e["address"].lower(); leaf = e.get("leaf", ""); g, test = G.get(a, ("-", "-"))
    o = E.obj(f"{K}/lvw", a) if os.path.isdir(f"{K}/lvw") else None
    pairs = []
    if o and g in ("MATCH", "RELOCATION_MATCH") and a in orc:
        try:
            built = V.obj_text(o, leaf)[0]; _, _, pr = RI.check(R, V.OBJDUMP, o, leaf, a, bytes.fromhex(orc[a]["bytes"]), built=built)
            pairs = sorted({(s, f"{t:08x}") for _, _, s, t in pr})
        except Exception as ex: print(a, "reloc check error:", ex)
    open(f"{K}/pairs/{a}.tsv", "w").write("symbol\ttarget\twitness\n" + "".join(f"{s}\t{t}\t{a}\n" for s, t in pairs))
    defs = coff.defined_externals(o) if o else []
    open(f"{K}/defs/{a}.tsv", "w").write("".join(f"{n}\t{s}\t{z}\t{h}\n" for n, s, z, h in defs))
    dl, strong = [], []
    for n, s, z, h in defs:
        if n == leaf: continue
        if s in (0, 1): strong.append(n)
        for d in sorted((selfsym.get(n, set()) | {t for t in sym2tgt.get(n, set()) if t in landed}) - {a}): dl.append((d, n, s))
    open(f"{K}/defs/{a}.definers.tsv", "w").write("".join(f"{a}\t{d}\t{n}\t{s}\n" for d, n, s in dl))
    open(f"{K}/defs/{a}.alldef.tsv", "w").write("".join(f"{a}\t{d}\t{n}\t{s}\n" for d, n, s in dl))
    ps_ = ",".join(sorted(PDB.get(leaf, ()))) or "-"
    dsc = "-" if a not in desc else (desc[a][1] if desc[a][0] == leaf else "!" + desc[a][1])
    src, tst = e.get("source_cpp", ""), e.get("test_cpp", "")
    ban = sorted(set(BANNED.findall(src + "\n" + tst)))
    own = sorted(s for s in bytgt.get(a, ()) if s != leaf)
    sp = [f"{s}!={x}@{t}" for s, t in pairs for x in sorted(bytgt.get(t, ())) if x != s and not x.startswith("??_7")]
    out.append("\t".join([a, g, test, ",".join(WARN.get(a, [])) or "-", leaf, ps_, dsc, PU.classify(src), PU.classify(tst) if tst else "-",
                          ",".join(ban) or "-", ";".join(own) or "-", str(len(pairs)), str(sum(1 for p in pairs if p not in have)),
                          ";".join(sp) or "-", ";".join(f"{n}[{s}]@{d}" for d, n, s in dl) or "-", ";".join(strong) or "-",
                          f"{e.get('module', '')}::{e.get('name', '')}"]))
open(f"{K}/gates.tsv", "w").write("\n".join(out) + "\n"); print("\n".join(x[:220] for x in out))
