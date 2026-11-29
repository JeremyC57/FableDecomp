#!/usr/bin/env python3
"""ssbackfill.py <batches.txt> [--apply]: backfill rebuild/oracles/self_symbols.tsv for rows landed by the listed batches (F507-3, R507-4).
<batches.txt> lists batch rows.txt paths in landing order. For each batch, the landed rows (rows.txt) take their graded symbol and status
from the batch's own logs/recheck.log WINS lines (`  addr STATUS Module::symbol`; the symbol is the text after the last `::`); a later
batch wins. Each is cross-checked against the row's current `// Leaf:` line when that line is a full mangled spelling. Prints the counts;
--apply replaces each row's existing line(s) in place (first kept, later duplicates dropped) or appends one. Repo root, python3 -I -B."""
import sys, os, re
bl = [l.strip() for l in open(sys.argv[1]) if l.strip()]; apply = "--apply" in sys.argv
bc = open("rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); src = {}
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}", bc, re.S):
    d = dict(re.findall(r"(\w+) = '([^']*)'", m.group(1)))
    if "Address" in d and d.get("Source"): src[d["Address"].lower().replace("0x", "")] = "rebuild/src/compiled/" + d["Source"]
new = {}; moved = {}
for rp in bl:
    b = os.path.dirname(rp); land = {l.split()[0].lower() for l in open(rp) if l.strip()}
    import subprocess
    cm = subprocess.run(["git", "log", "--format=%H", "--diff-filter=A", "-1", "--", rp], capture_output=True, text=True).stdout.strip()
    lg = os.path.join(b, "logs", "recheck.log")
    if not os.path.exists(lg): print("NO_LOG", b); continue
    for l in open(lg, errors="replace"):
        m = re.match(r"^  ([0-9a-f]{8}) (MATCH|RELOCATION_MATCH) (\S+)\s*$", l)
        if m and m.group(1) in land:
            sym = m.group(3).split("::")[-1]; a = m.group(1)
            if not sym.startswith("?"): continue   # a short Leaf prints the demangled name, not the symbol: no measurement
            ch = subprocess.run(["git", "diff", "--quiet", cm, "HEAD", "--", src.get(a, "-")]).returncode if cm else 1
            if ch: moved[a] = os.path.basename(b); new.pop(a, None); continue
            moved.pop(a, None); new[a] = (sym, m.group(2), os.path.basename(b))
sp = "rebuild/oracles/self_symbols.tsv"; ls = open(sp, encoding="utf-8").read().splitlines()
cur = {}
for l in ls[1:]:
    f = l.split("\t"); cur[f[0].lower()] = f
agree = leafdiff = changed = added = same = 0; diffs = []
for a, (sym, stt, b) in sorted(new.items()):
    t = open(src[a], encoding="utf-8", errors="replace").read() if a in src else ""
    lm = re.search(r"^//\s*Leaf:\s*(\S+)", t, re.M); leaf = lm.group(1) if lm else ""
    if leaf.startswith("?") and "@" in leaf:
        if leaf == sym: agree += 1
        else: leafdiff += 1; diffs.append(f"LEAFDIFF {a} {b} graded {sym} leaf {leaf}")
    c = cur.get(a)
    if c is None: added += 1
    elif len(c) > 2 and c[1] == sym and c[2] == stt: same += 1
    else: changed += 1; diffs.append(f"CHANGE {a} {b} {c[1] if len(c) > 1 else ''} -> {sym}")
print(f"rows {len(new)} same {same} changed {changed} added {added} | leaf agree {agree} leaf differs {leafdiff}")
for d in diffs: print(d)
for a, b in sorted(moved.items()): print("SKIP_CHANGED_SINCE", a, b)
if apply:
    rep = {a: f"{a}\t{s}\t{st}\t{s}" for a, (s, st, b) in new.items()}; seen = set(); out = [ls[0]]
    for l in ls[1:]:
        k = l.split("\t", 1)[0].lower()
        if k in rep:
            if k in seen: continue
            seen.add(k); out.append(rep[k] if not (cur[k][1:3] == [new[k][0], new[k][1]]) else l)
        else: out.append(l)
    out += [rep[a] for a in sorted(rep) if a not in seen]
    open(sp, "w", encoding="utf-8").write("\n".join(out) + "\n"); print("applied")
