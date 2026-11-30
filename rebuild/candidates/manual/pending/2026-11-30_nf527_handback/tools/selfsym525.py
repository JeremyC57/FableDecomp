#!/usr/bin/env python3
"""selfsym525.py <batch> <vland_new.log> <reason>: SELF_SYMBOLS.tsv (address, new // Leaf:, vland status, leaf_given, current self_symbols line)
and RESULTS.tsv (one header; old = HEAD // Leaf: or the rec dump self, new = the new // Leaf:; an unchanged self in both columns)."""
import sys, re, json, os
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); b, vl, reason = sys.argv[1:4]; B = f"{W}/batches/{b}"
rec = json.load(open(f"{W}/work/trk_base0/rec.json"))
st = {}
for l in open(vl, errors="replace"):
    m = re.match(r"^([0-9a-f]{8})\s+(MATCH|RELOCATION_MATCH|\S+)\s+(PASS|FAIL|-)\s", l)
    if m and m.group(2) in ("MATCH", "RELOCATION_MATCH"): st[m.group(1)] = m.group(2)
cur = {}
for l in open("/home/user/FableDecomp/rebuild/oracles/self_symbols.tsv", encoding="utf-8"):
    f = l.rstrip("\n").split("\t"); cur[f[0]] = " | ".join(f)
def leaf(p):
    m = re.search(r"^//\s*Leaf:\s*(\S+)", open(p, encoding="utf-8", errors="replace").read(), re.M); return m.group(1) if m else None
ss = ["address\tsymbol\tstatus\tleaf_given\tcurrent_line"]; rs = ["address\tverdict\told\tnew\treason"]
for a in open(f"{B}/rows.txt").read().split():
    new = leaf(f"{B}/rows/{a}.cpp"); old = rec.get(a, {}).get("self_leaf") or leaf(f"{B}/orig/rows/{a}.cpp")
    if new and old and old != new and old.startswith(new): new = old      # a prefix // Leaf: (pk / vland prefix match): the full self
    ss.append(f"{a}\t{new}\t{st.get(a, 'MISSING')}\t{new}\t{cur.get(a, '-')}")
    rs.append(f"{a}\tACCEPT\t{old}\t{new}\t{reason}")
open(f"{B}/SELF_SYMBOLS.tsv", "w").write("\n".join(ss) + "\n"); open(f"{B}/RESULTS.tsv", "w").write("\n".join(rs) + "\n")
print("\n".join(rs))
