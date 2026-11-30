#!/usr/bin/env python3
"""letters503.py: NF498's 442 pdb_letters rows (UNVERIFIED_TRIAGE.tsv), counted by letter kind (which mangling letters differ between the
landed spelling and the PDB name: access / const / virtual / static / mixed) and by caller count (binders other than self in the current
tracker rec.json), and their status now. Writes LETTERS.tsv (one line per row) and prints the tables."""
import sys, os, re, json, collections
P = "/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-11-29_nf498_handback/UNVERIFIED_TRIAGE.tsv"
rec = json.load(open(sys.argv[1]))
rows = [l.rstrip("\n").split("\t") for l in open(P)][1:]
rows = [r for r in rows if len(r) > 1 and r[1] == "pdb_letters"]
ACC = {"A": ("private", "", "n"), "B": ("private", "far", "n"), "C": ("private", "static", ""), "E": ("private", "virtual", ""),
       "I": ("protected", "", "n"), "K": ("protected", "static", ""), "M": ("protected", "virtual", ""),
       "Q": ("public", "", "n"), "S": ("public", "static", ""), "U": ("public", "virtual", ""), "Y": ("global", "", "")}
def parts(s):
    m = re.match(r"(\?[^@]+@(?:[^@]+@)*@)([A-Z])([A-Z]?)(.*)$", s)
    return m.groups() if m else None
out = ["target\tletter_kind\tcallers\tstatus_now\tlanded\tpdb"]
kc = collections.Counter(); cc = collections.Counter(); x = collections.Counter()
for r in rows:
    t = r[0]; ev = r[3] if len(r) > 3 else ""; cur = rec.get(t, {})
    s = cur.get("self_leaf", "") or r[2]
    m = re.search(r"(\?\S+)", ev); pdb = m.group(1) if m else ""
    a, b = parts(s), parts(pdb)
    kind = "unparsed"
    if a and b and a[0] == b[0]:
        ka, kb = ACC.get(a[1]), ACC.get(b[1]); d = []
        if ka and kb:
            if ka[0] != kb[0]: d.append("access")
            if ka[1] != kb[1]: d.append({"virtual": "virtual", "static": "static"}.get(ka[1] or kb[1], "storage"))
        elif a[1] != b[1]: d.append("class_letter")
        ca = a[2] if ka and ka[2] == "n" else ""; cb = b[2] if kb and kb[2] == "n" else ""
        rest_a = a[3] if not ca else a[3]; rest_b = b[3]
        # thiscall members carry a cv letter (A plain, B const) right after the access letter
        if a[2] != b[2]: d.append("const" if {a[2], b[2]} <= {"A", "B"} else "cv_or_cc")
        if a[3] != b[3]: d.append("signature_tail")
        kind = "+".join(d) or "same_letters"
    elif a and b: kind = "scope_differs"
    n_call = 0
    sp = cur.get("spellings", "")
    for g in re.findall(r"\(([^)]*)\)", sp): n_call += len([z for z in g.split(",") if re.fullmatch(r"[0-9a-f]{8}", z)])
    cb_ = "0" if n_call == 0 else "1" if n_call == 1 else "2-5" if n_call <= 5 else "6+"
    kc[kind] += 1; cc[cb_] += 1; x[(kind, cur.get("status", "-"))] += 1
    out.append("\t".join([t, kind, str(n_call), cur.get("status", "-"), s, pdb]))
open(sys.argv[2], "w").write("\n".join(out) + "\n")
print("rows", len(rows)); print("by letter kind", kc.most_common()); print("by caller count (binders other than self)", sorted(cc.items()))
print("kind x status now", x.most_common(14))
