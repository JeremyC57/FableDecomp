#!/usr/bin/env python3
"""blind503.py: read-only predictors of a pair-level missing table line over NF501's 991-row sample (batches/w3/PAIRS_bs1.tsv):
per row feature, rows / rows with >= 1 missing pair / rate. Features: audit (row in rebuild/oracles/reloc_audit.tsv), era (source mtime:
the 2026-11-23 restart checkout v a later landing day), tool / era marker in the row text, row kind (from the Leaf / catalog name),
missing-pair kind and self_check. No bytes."""
import sys, os, re, csv, collections, time
R = "/home/user/FableDecomp"; P = f"{R}/rebuild/candidates/manual/pending/2026-11-29_nf501_handback/batches/w3"
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
pairs = [l.rstrip("\n").split("\t") for l in open(f"{P}/PAIRS_bs1.tsv")][1:]
rows = [l.split()[0] for l in open(f"{P}/rows_covered.tsv") if len(l.split()) > 1 and l.split()[1] in ("MATCH", "RELOCATION_MATCH")]
miss = collections.defaultdict(list)
for p in pairs:
    if p[5] == "missing": miss[p[0]].append(p)
audit = {l.split("\t")[0].lower() for l in open(f"{R}/rebuild/oracles/reloc_audit.tsv", encoding="utf-8", errors="replace")}
tab_w = collections.Counter(l.rstrip("\n").split("\t")[2] for l in open(f"{R}/rebuild/oracles/reloc_bindings.tsv", encoding="utf-8") if l.count("\t") >= 2)
def feats(a):
    src = nf.src_of(a); t = open(src, encoding="utf-8", errors="replace").read() if src and os.path.exists(src) else ""
    mt = time.strftime("%Y-%m-%d", time.gmtime(os.path.getmtime(src))) if src and os.path.exists(src) else "-"
    f = {}
    f["in_reloc_audit"] = a in audit
    f["witness_lines_in_table"] = "0" if not tab_w.get(a) else ("1-2" if tab_w[a] <= 2 else "3+")
    f["src_mtime"] = "2026-11-23 (restart checkout)" if mt == "2026-11-23" else ("later: " + mt[:7] if mt != "-" else "-")
    if "generated for a repeated body shape" in t: tool = "auto-tiny generator"
    elif re.search(r"\bCodex\b|\bpass ?\d+\b|Pass\d+", t): tool = "Codex pass"
    elif re.search(r"\bchunk \d+", t): tool = "chunk pool"
    elif re.search(r"agentNF\d+|\bNF\d{2,3}\b|\bHP\d\b", t): tool = "naming / header agent (NF / HP)"
    elif re.search(r"Plan phase", t): tool = "plan phase wave"
    elif re.search(r"\bq\d{4,6}\b", t): tool = "queue item (q####)"
    else: tool = "unmarked"
    f["tool_marker"] = tool
    lf = re.search(r"^// Leaf:\s*(\S+)", t, re.M); lf = lf.group(1) if lf else ""
    f["leaf_line"] = "full ?.." if lf.startswith("?") else ("_$E" if lf.startswith("_$E") else ("bare" if lf else "none"))
    f["kind"] = ("ctor" if lf.startswith("??0") else "dtor" if lf.startswith("??1") else "ddtor" if lf.startswith(("??_G", "??_E")) else
                 "operator" if lf.startswith("??") else "_$E" if lf.startswith("_$E") else "member/free" if lf else "no-leaf")
    f["standin_text"] = bool(re.search(r"_[0-9a-fA-F]{6,8}\b|AutoTiny|Retail[A-Z]", t))
    f["combo (witness lines 1-2, stand-in text, restart-era source)"] = str((f["witness_lines_in_table"] == "1-2", f["standin_text"], f["src_mtime"].startswith("2026-11-23")))
    return f
tot = collections.defaultdict(collections.Counter); hit = collections.defaultdict(collections.Counter)
for a in rows:
    for k, v in feats(a).items():
        tot[k][v] += 1
        if a in miss: hit[k][v] += 1
print("rows graded", len(rows), "rows with >= 1 missing pair", sum(1 for a in rows if a in miss))
for k in tot:
    print(f"\n## {k}\n| value | rows | with missing | rate |\n|---|---:|---:|---:|")
    for v, n in sorted(tot[k].items(), key=lambda x: -x[1]): print(f"| {v} | {n} | {hit[k][v]} | {100.0 * hit[k][v] / n:.1f}% |")
mk = collections.Counter((p[2], p[6], p[8]) for a in rows for p in miss.get(a, []))
print("\n## missing pairs by (reloc kind, self_check, target status)\n| kind | self_check | target status | pairs |\n|---|---|---|---:|")
for (x, y, z), n in mk.most_common(): print(f"| {x} | {y} | {z} | {n} |")
sym = collections.Counter("stand-in-shaped" if re.search(r"_[0-9a-fA-F]{6,8}@|AutoTiny|Retail|Dtor@|_dtor@|dtor_|@T@@", p[3]) else ("std" if "@std@@" in p[3] else "other") for a in rows for p in miss.get(a, []))
print("\n## missing-pair symbol shape\n" + "\n".join(f"- {k}: {v}" for k, v in sym.most_common()))
