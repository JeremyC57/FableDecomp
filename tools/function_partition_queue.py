#!/usr/bin/env python3
"""Tier the referenced functions that have no manifest row (rebuild/manifest/function_partition/REFERENCED_INCOMPLETE.tsv)
into a work queue: library code, held or conflicting starts, starts with only tail-call evidence (fragment check),
the name the landed callers bind (rebuild/oracles/reloc_bindings.tsv) and whether that name is in a PDB name set.
Usage (repo root): python3 tools/function_partition_queue.py rebuild/manifest/function_partition/REFERENCED_QUEUE.tsv
Tiers: 1 = one bound symbol, in a PDB set, under 64 bytes; 1b = the same, 64 bytes or more; 2 = bound symbol not in a PDB set
or a stand-in; N = no binding (needs a name); F = tail-call / padding evidence only; L = library signature; X = held / conflict."""
D = "rebuild/manifest/function_partition/"
import csv, collections, re, sys
csv.field_size_limit(10**9)
D = "rebuild/manifest/function_partition/"
R = [r for r in csv.DictReader(open(D + "REFERENCED_INCOMPLETE.tsv"), delimiter="\t") if r["manifest_row"] == "no"]
conf = {r["start"] for r in csv.DictReader(open(D + "CONFLICTS.tsv"), delimiter="\t")}
unl = {l.split("\t")[0] for l in open("rebuild/candidates/manual/pending/never_attempted/UNLISTED_STARTS.tsv").readlines()[1:]}
lib = {}
for f in ("rebuild/oracles/library_signatures.tsv", "rebuild/oracles/vendor_signatures.tsv"):
    for r in csv.DictReader(open(f), delimiter="\t"): lib[r["address"]] = (r["lib"], r["symbol"], r["confidence"])
bind = collections.defaultdict(collections.Counter)
for r in csv.DictReader(open("rebuild/oracles/reloc_bindings.tsv"), delimiter="\t"): bind[r["target"].lower()][r["symbol"]] += 1
pdb = collections.defaultdict(set)
for f, tag in (("ghidra_out/egor_pdb_names.tsv", "egor"), ("ghidra_out/fablewin_pdb_names.tsv", "fablewin")):
    for l in open(f, errors="replace"):
        p = l.rstrip("\n").split("\t")
        if len(p) >= 2: pdb[p[1]].add(tag)
for l in open("ghidra_out/egod_carved_names.tsv", errors="replace"):
    if l.startswith("#"): continue
    pdb[l.split("\t")[0]].add("egod")
held_ranges = [(0x00564D80, 0x00565030), (0x00A465E0, 0x00A46680)]
out = []
for r in R:
    a = r["start"]; x = int(a, 16); n = int(r["size"]); ev = set(r["evidence"].split(","))
    syms = bind.get(a, {})
    q = dict(start=a, size=n, evidence=r["evidence"], status=r["status"])
    q["lib"] = "|".join(lib[a][:2]) if a in lib else ""
    q["conflict"] = "yes" if a in conf else ""
    q["unlisted_known"] = "yes" if a in unl else ""
    q["held_gap"] = "yes" if any(lo <= x < hi for lo, hi in held_ranges) else ""
    q["xref_rule"] = "yes" if ev & {"call", "data", "entry", "code_ptr"} else "no"
    q["n_symbols"] = len(syms)
    s = syms.most_common(1)[0][0] if syms else ""
    q["symbol"] = s
    q["pdb_sets"] = ",".join(sorted(pdb.get(s, ()))) if s else ""
    q["standin"] = "yes" if s and re.search(r"(sub_|FUN_|Unproven|_[0-9a-f]{8}\b|_00[0-9a-f]{6}|Stub|Unknown)", s, re.I) else ""
    q["label"] = r["name"]
    q["gaps"] = r["in_manifest_gaps"]; q["ghidra"] = r["in_ghidra_labels"]
    if q["lib"]: t = "L library"
    elif q["conflict"] or q["held_gap"]: t = "X held/conflict"
    elif q["xref_rule"] == "no": t = "F tail-call or padding evidence only (fragment check)"
    elif not s: t = "N no binding"
    elif q["n_symbols"] > 1: t = "C binding conflict"
    elif not q["pdb_sets"] or q["standin"]: t = "2 binding not in PDB / stand-in"
    elif n < 64: t = "1 tier1"
    else: t = "1b bound+PDB, >=64B"
    q["tier"] = t; out.append(q)
cols = list(out[0].keys())
with open(sys.argv[1], "w") as f:
    f.write("\t".join(cols) + "\n")
    for q in sorted(out, key=lambda q: (q["tier"], q["start"])): f.write("\t".join(str(q[c]) for c in cols) + "\n")
c = collections.Counter(q["tier"] for q in out); b = collections.Counter()
for q in out: b[q["tier"]] += q["size"]
for k in sorted(c): print("%-40s %5d %8d" % (k, c[k], b[k]))
print("unlisted_known overlap:", sum(1 for q in out if q["unlisted_known"]))
