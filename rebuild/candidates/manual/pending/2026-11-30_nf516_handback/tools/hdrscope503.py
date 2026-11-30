#!/usr/bin/env python3
"""hdrscope503.py <PRESCREEN.tsv> <addrs file>: per row, the class C the PDB spelling scopes (?M@C@<scope...>@@) and every shared header
under rebuild/include that DEFINES C (`class|struct C [: ...] {`): the enclosing namespace / class chain at that definition (brace scan
over comment- and string-stripped text). HEADER_OUTSIDE_SCOPE = a header defines C under another chain than the PDB's (one header edit
for every member: the header lane's item); IN_SCOPE = a header already has it in the PDB scope; NO_HEADER = none (the row's local model)."""
import sys, os, re, csv, collections
R = "/home/user/FableDecomp"; INC = f"{R}/rebuild/include"
P = {r["target"]: r for r in csv.DictReader(open(sys.argv[1]), delimiter="\t")}
def strip(t):
    t = re.sub(r"//[^\n]*", "", t); t = re.sub(r"/\*.*?\*/", "", t, flags=re.S); return re.sub(r'"(?:\\.|[^"\\])*"', '""', t)
idx = collections.defaultdict(list)   # class -> [(header, chain)]
for dp, dn, fn in os.walk(INC):
    for f in fn:
        if not f.endswith((".h", ".hpp", ".inl")): continue
        p = os.path.join(dp, f); t = strip(open(p, encoding="utf-8", errors="replace").read())
        stack = []; pend = None; i = 0
        for m in re.finditer(r"\bnamespace\s+(\w+)\s*\{|\b(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?(\w+)\s*(?::[^{;()]*)?\{|\{|\}", t):
            if m.group(1): stack.append(("N", m.group(1)))
            elif m.group(2):
                idx[m.group(2)].append((os.path.relpath(p, INC), "::".join(x[1] for x in stack if x[0] in "NC")))
                stack.append(("C", m.group(2)))
            elif m.group(0) == "{": stack.append(("B", ""))
            else:
                if stack: stack.pop()
out = []
for a in open(sys.argv[2]).read().split():
    new = P[a]["new"]; m = re.match(r"\?\?[0-9A-Z_]|\?(\w+)@", new)
    parts = new.split("@@")[0].split("@")
    chain = parts[1:]           # C, outer..., namespace (innermost first)
    C = chain[0]; want = "::".join(reversed(chain[1:]))
    hs = idx.get(C, [])
    if not hs: v = "NO_HEADER"
    elif any(c == want for h, c in hs): v = "IN_SCOPE"
    else: v = "HEADER_OUTSIDE_SCOPE"
    out.append((a, C, want, v, "; ".join(f"{h} [{c or 'global'}]" for h, c in hs[:6])))
print("address\tclass\tpdb_scope\tverdict\theaders")
for x in out: print("\t".join(x))
