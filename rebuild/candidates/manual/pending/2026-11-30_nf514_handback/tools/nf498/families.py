#!/usr/bin/env python3
"""NF498 item 1: FAMILIES.tsv (every open address by family = class / template stem x tracker status) + stream counts.
usage: families.py <rec.json> <T1_BLOCKERS.tsv> <T3_AUDIT.tsv> <out dir>
Address blocker (first that applies):
  T1 / T2 rows        : T1_BLOCKERS.tsv (item 3); T2 = `scripted-ready` (access letters on the self)
  ruling              : split_pdb_multi, rtti_conflict
  t3:<unit kind>      : a LIVE T3_PORT_QUEUE line names the address (column 2 or unit column)
  identity:shared     : a shared made-up name (one non-PDB spelling on several addresses)
  identity            : standin / split_unknown with no PDB spelling (the name itself is unknown)
  unit:<n> rows       : split_fixable T3 (the self + every wrong-spelling caller move together) / rtti_identified with a landed self
  binders-only        : rtti_identified with no landed self row (callers respell onto the RTTI name)
`header` column: engine/<stem>.h exists under rebuild/include."""
import sys, os, re, json, bisect, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); A = sys.argv; sys.argv = [A[0]]
import ns498 as ns
from fam_base import R, OPENST, t3_mentions, stream_of
rec = json.load(open(A[1])); out = A[4]
t1 = {l.split("\t")[0]: l.split("\t") for l in open(A[2]).read().splitlines()[1:]}
aud = {int(l.split("\t")[0]): l.split("\t") for l in open(A[3]).read().splitlines()[1:]}
q, men = t3_mentions()
starts = sorted(int(l.split("\t")[0], 16) for l in open(R + "/rebuild/manifest/functions.tsv").read().splitlines()[1:] if l)
def func_of(site):
    i = bisect.bisect_right(starts, int(site, 16)) - 1
    return "%08x" % starts[i] if i >= 0 else ""
bind = collections.defaultdict(lambda: collections.defaultdict(set))
for l in open(R + "/rebuild/oracles/reloc_bindings.tsv", encoding="utf-8", errors="replace").read().splitlines()[1:]:
    f = l.split("\t")
    if len(f) > 2 and f[0] and f[2]: bind[f[1].lower()][ns.norm(f[0])].add(func_of(f[2].lower()))
def unit_kind(i):
    u = (q[i - 1][2] if len(q[i - 1]) > 2 else "").lower()
    for k in ("census", "standin_alias", "self", "unit", "port", "identity", "debt", "vtable", "data"):
        if k in u: return k
    return "other"
fam = collections.defaultdict(lambda: dict(addrs=[], rows=set(), blk=collections.Counter(), t3=collections.Counter(), stream=collections.Counter()))
streams = collections.Counter(); sblk = collections.defaultdict(collections.Counter)
for t, r in rec.items():
    if r["status"] not in OPENST: continue
    stem = r["klass"] or "(none)"
    key = (stem, r["status"], r["tier"] or "-")
    s = stream_of(t, r)
    good = r["pdb_spelling"]
    wrong_callers = set().union(*[c for sp, c in bind.get(t, {}).items() if sp != good]) if bind.get(t) else set()
    rows = set(wrong_callers) | ({t} if r["landed"] == "y" and r["tier"] != "T1" else set())
    live = [i for i, _ in men.get(t, []) if not aud.get(i, ["", "", "", "live"])[3] in ("stale",)]
    if r["tier"] == "T1": b = t1[t][1] if t in t1 else "?"
    elif r["tier"] == "T2": b = ("t3:" + unit_kind(live[0])) if live else "scripted-ready"
    elif r["status"] in ("split_pdb_multi", "rtti_conflict"): b = "ruling"
    elif live: b = "t3:" + unit_kind(live[0])
    elif str(r.get("fix", "")).startswith("shared name"): b = "identity:shared"
    elif r["status"] in ("standin", "split_unknown"): b = "identity"
    elif r["status"] == "split_fixable": b = "unit:%s" % ("1-2" if len(rows) <= 2 else "3-5" if len(rows) <= 5 else "6+")
    elif r["status"] == "rtti_identified": b = ("unit:%s" % ("1-2" if len(rows) <= 2 else "3-5" if len(rows) <= 5 else "6+")) if r["landed"] == "y" else "binders-only"
    else: b = "?"
    F_ = fam[key]; F_["addrs"].append(t); F_["rows"] |= rows; F_["blk"][b] += 1; F_["stream"][s] += 1
    for i, tg in men.get(t, []): F_["t3"][tg] += 1
    streams[s] += 1; sblk[s][b] += 1
with open(out + "/FAMILIES.tsv", "w") as o:
    o.write("stream\tfamily\tstatus\ttier\tn_addresses\tn_rows_touched\theader\tn_t3_lines\tt3_tags\tblockers\tsample_addresses\n")
    for (stem, st, tier), F_ in sorted(fam.items(), key=lambda kv: (kv[1]["stream"].most_common(1)[0][0], -len(kv[1]["addrs"]), kv[0])):
        hdr = "engine/%s.h" % stem if os.path.exists(R + "/rebuild/include/engine/%s.h" % stem) else ""
        o.write("\t".join(map(str, [
            "/".join("%s:%d" % kv for kv in F_["stream"].most_common()) if len(F_["stream"]) > 1 else F_["stream"].most_common(1)[0][0],
            stem, st, tier, len(F_["addrs"]), len(F_["rows"]), hdr, sum(F_["t3"].values()),
            " ".join("%s:%d" % kv for kv in F_["t3"].most_common(4)),
            " ".join("%s:%d" % kv for kv in F_["blk"].most_common()), ",".join(sorted(F_["addrs"])[:8])])) + "\n")
with open(out + "/work/streams.tsv", "w") as o:
    o.write("stream\taddresses\tblockers\n")
    for s, n in sorted(streams.items()): o.write("%s\t%d\t%s\n" % (s, n, " ".join("%s:%d" % kv for kv in sblk[s].most_common())))
print(dict(sorted(streams.items())), "families", len(fam))
for s in sorted(sblk): print(s, streams[s], dict(sblk[s].most_common()))
