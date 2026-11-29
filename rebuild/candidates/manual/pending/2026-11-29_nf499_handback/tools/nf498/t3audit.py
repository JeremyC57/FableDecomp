#!/usr/bin/env python3
"""NF498 item 6: audit T3_PORT_QUEUE.tsv against the HEAD tracker.  usage: t3audit.py <rec.json> <out.tsv>
Per queue line: the column-2 address's HEAD status; the binders the line names (`binder 0x...` / `0x...` in the unit / reason text) and
whether each still binds a non-PDB spelling at that address (reloc_bindings call site -> manifest function); verdict:
  stale:done          the address is agree_pdb / agree_std / agree_descriptive now
  stale:unbound       the address no longer appears in the table or as a landed Leaf (nothing binds it)
  stale:binder_fixed  every binder the line names now binds only the PDB spelling (or nothing) at the address, and the address's open
                      status does not come from the line's self part (the line names no self / unit work)
  stale:self_fixed    the line is a self respell / self-only line and the row's Leaf now equals the PDB spelling (T1 or agree)
  live                otherwise (evidence: status, tier, the binders still wrong)
"""
import sys, os, re, json, bisect, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); A = sys.argv; sys.argv = [A[0]]
import ns498 as ns
from fam_base import R
rec = json.load(open(A[1])); out = A[2]
starts = sorted(int(l.split("\t")[0], 16) for l in open(R + "/rebuild/manifest/functions.tsv").read().splitlines()[1:] if l)
def func_of(site):
    i = bisect.bisect_right(starts, int(site, 16)) - 1
    return "%08x" % starts[i] if i >= 0 else ""
bind = collections.defaultdict(lambda: collections.defaultdict(set))
for l in open(R + "/rebuild/oracles/reloc_bindings.tsv", encoding="utf-8", errors="replace").read().splitlines()[1:]:
    f = l.split("\t")
    if len(f) > 2 and f[0] and f[2]: bind[f[1].lower()][ns.norm(f[0])].add(func_of(f[2].lower()))
q = [l.split("\t") for l in open(R + "/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv").read().splitlines()]
DONE = ("agree_pdb", "agree_std", "agree_descriptive")
cnt = collections.Counter(); rows = []
for i, r in enumerate(q[1:], 2):
    if len(r) < 2: continue
    tag = r[0]; a = r[1].lower().replace("0x", "").strip(); unit = r[2] if len(r) > 2 else ""; why = r[3] if len(r) > 3 else ""
    if not re.match(r"^[0-9a-f]{8}$", a):
        rows.append((i, tag, r[1], "live", "column 2 is not one address (family / free-text line): not audited")); cnt["live:free"] += 1; continue
    x = rec.get(a)
    if x is None:
        v, ev = "stale:unbound", "no table binding and no landed row at this address"
    elif x["status"] in DONE:
        v, ev = "stale:done", "HEAD status %s (%s)" % (x["status"], (x.get("self_leaf") or x.get("pdb_spelling") or "")[:90])
        # guard 1: the line names its own column-2 address as the binder: its concern is a CALLEE of that row, which the row's own
        # agreeing spelling says nothing about
        selfbind = {b.lower() for b in re.findall(r"binder(?:\(s\))? 0x([0-9a-fA-F]{8})", unit + " " + why, re.I)}
        others = {b.lower() for b in re.findall(r"0x([0-9a-fA-F]{8})", unit + " " + why)} - {a}
        still_open = sorted(o for o in others if o in rec and rec[o]["status"] not in DONE)
        callers_only_self = all(c == {"self"} or c == set() for c in [set()]) and x.get("spellings", "").endswith("(self)")
        if re.search(r"reauthor|DIFFER|NOT_GENUINE|bytes differ", unit + " " + why, re.I):
            v, ev = "check:bytes", "the spelling agrees now, but the line records a byte / grade problem of the row (e.g. DIFFER, reauthor)"
        elif re.search(r"identity|same /O2 body|fold", unit + " " + why, re.I) and x.get("spellings", "").endswith("(self)"):
            v, ev = "check:identity_self_only", "agree only through the row's own Leaf (no caller confirms it) and the line is an identity question"
        elif re.search(r"^(test|class-model|declaration|family unit|header|layout|vtable|vftable)|FAMILY UNIT|self-contained|proves nothing", unit, re.I) or re.search(r"FAMILY UNIT", unit + why):
            v, ev = "check:nonnaming", "the spelling agrees now, but the line's unit is not a naming fix (test / class model / declaration / family unit / header)"
        elif re.search(r"converge|class text|ctor decl-only", unit + " " + why, re.I):
            v, ev = "check:class_text", "the spelling agrees now, but the line is about a class model / text convergence"
        elif a in selfbind:
            v, ev = "check:binder_is_address", "the line is about a callee the row at this address binds; HEAD status of the address itself: " + x["status"]
        # guard 2: the line names other addresses that are still open (land_scripted reserves every address a line names)
        elif selfbind and not ({func_of(b) for b in selfbind} & set().union(*bind.get(a, {}).values())):
            v, ev = "check:binder_absent", "address agrees now, but the binder the line names no longer binds this address at all (its table line moved or was dropped)"
        elif still_open:
            v, ev = "check:unit_open", "address agrees now, but the line also names open %s" % ",".join(still_open[:4])
    else:
        good = x["pdb_spelling"]
        # only addresses the line calls a binder (a call site or a function start; both map to the containing manifest function)
        named = {func_of(b.lower()) for b in re.findall(r"binder(?:\(s\))? 0x([0-9a-fA-F]{8})", unit + " " + why, re.I)}
        for m in re.finditer(r"binder(?:\(s\))? (0x[0-9a-fA-F]{8}(?:\s*(?:/|,|and)\s*0x[0-9a-fA-F]{8})+)", unit + " " + why, re.I):
            named |= {func_of(b.lower()) for b in re.findall(r"0x([0-9a-fA-F]{8})", m.group(1))}
        named.discard(a)       # the line's own address as the binder: it binds a callee, not this address
        wrong = {s: c for s, c in bind.get(a, {}).items() if s != good}
        wrong_callers = set().union(*wrong.values()) if wrong else set()
        selfish = bool(re.search(r"\bself\b|own leaf|self respell|self row", unit + " " + why, re.I))
        still = sorted(b for b in named if b in wrong_callers)
        if named and not still and not selfish:
            v, ev = "check:binder_fixed", "named binders %s bind no wrong spelling now; HEAD %s %s" % (",".join(sorted(named))[:60], x["status"], x["tier"])
        elif selfish and unit.strip().startswith("self") and x.get("self_leaf") and x["self_leaf"] == good and not named:
            v, ev = "stale:self_fixed", "self Leaf now the PDB spelling; HEAD %s %s" % (x["status"], x["tier"])
        else:
            v = "live"
            ev = "HEAD %s %s%s%s" % (x["status"], x["tier"], (" binders still wrong: " + ",".join(still)[:60]) if still else "",
                                    (" (%d wrong callers)" % len(wrong_callers)) if wrong_callers else "")
    # a line about a link / byte debt (LNK2005, pick-any copy, strong same-TU copy, duplicate definition) is not answered by the
    # spelling agreeing: the debt can remain (keep it for the coordinator to check by hand)
    if v.startswith("stale") and re.search(r"LNK\d|pick-?any|\bdebt\b|duplicate|strong (?:same-TU )?copy|second strong", unit + " " + why + " " + tag, re.I):
        v, ev = "check:debt", "spelling answered (" + ev + ") but the line records a link / byte debt"
    if v == "stale:done":
        # the subset whose whole concern is a binder's or the self's spelling (census / stand-in binder ports, shared-name clusters,
        # closed records): the samples found no false stale here; the other units were 2 false in 20 (header / same-TU body work)
        if re.search(r"census|standin_alias|skipped-port|shared-name|^done|binder", unit + " " + why[:120], re.I) and not re.search(r"same-TU|opt-in body|shared header", unit + " " + why, re.I):
            v = "stale:done_binder"
        else:
            v = "stale:done_other"
    cnt[v] += 1; rows.append((i, tag, "0x" + a.upper(), {"stale": "stale", "check": "check"}.get(v.split(":")[0], "live"), v + ": " + ev))
with open(out, "w") as o:
    o.write("line\ttag\taddress\tlive_stale\tevidence\n")
    for x in rows: o.write("\t".join(map(str, x)) + "\n")
print(len(rows), dict(cnt))
