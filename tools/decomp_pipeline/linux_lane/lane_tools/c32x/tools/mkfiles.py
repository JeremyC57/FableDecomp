#!/usr/bin/env python3
"""mkfiles.py <run>: the hand-back folder $A/runs/<run> of a NEW-row run from its evidence in $A/work/run_<run> (tools/mkrun.sh):
rows.txt rows.tsv payload.json rows/ tests/ RESULTS.tsv VERDICTS.tsv SELF_SYMBOLS.tsv TABLE_CHANGES.tsv (adds: the witness pairs the table
lacks) MANIFEST_RELABEL.tsv EXPECTED_MOVES.tsv DEBT.tsv (one R-HOSTMODEL line per model-only test) and header-only NAME_FIXES /
DESCRIPTIVE_NAMES / CATALOG_CHANGES / HAND_TABLE_CHANGES / T3_PULL / BOUNDS; evidence/ (GATES.txt one-line summary per row, GATES_TABLE.tsv,
GRADE_strict / GRADE_nonstrict, LINK_ / PAIRS_ / PK_ / VT_<addr>, OBJCHECK9.txt, TRACKER_SIM.tsv, T3_GREP.txt: the case-insensitive
T3_PORT_QUEUE grep) and a README.md draft to finish by hand. Existing hand-edited files (README.md, DESCRIPTIVE_NAMES, NAME_FIXES,
CATALOG_CHANGES, HAND_TABLE_CHANGES, T3_PULL, BOUNDS, DEBT) are kept. Checks: no file over 400 KB."""
import sys, os, json, re, shutil, glob, csv
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, H); sys.path.insert(0, os.path.join(H, ".."))
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool tree
import c32env as E
from qname import qname
r = sys.argv[1]; K = f"{E.A}/work/run_{r}"; R = f"{E.A}/runs/{r}"; V = f"{R}/evidence"
for d in (R, V, f"{R}/rows", f"{R}/tests"): os.makedirs(d, exist_ok=True)
pay = json.load(open(f"{K}/payload.json"))["result"]["authored"]; addrs = [e["address"] for e in pay]
def tsv(p): return [l.rstrip("\n").split("\t") for l in open(p).read().splitlines()] if os.path.exists(p) else []
def keep(name, header):
    p = f"{R}/{name}"
    if not os.path.exists(p): open(p, "w").write(header + "\n")
gt = {x[0]: dict(zip(tsv(f"{K}/gates.tsv")[0], x)) for x in tsv(f"{K}/gates.tsv")[1:]}
def grades(p):
    g = {}
    for l in open(p, errors="replace") if os.path.exists(p) else []:
        m = re.match(r"^([0-9a-f]{8}) +(\S+) +(\S+) ", l)
        if m and m.group(2) != "WARN": g[m.group(1)] = (m.group(2), m.group(3))
    return g
st, ns = grades(f"{K}/grade.log"), grades(f"{K}/grade_ns.log")
res = ["address\tstrict\tstrict_test\tnonstrict\tnonstrict_test"]; ver = ["address\tclass\tverdict\treason\theaders"]
ss = ["address\tsymbol\tstatus\tleaf_given"]; rel = ["address\tmodule\tname\tmanifest_name_now\tmanifest_module_now"]
debt = ["address\tdebt\tevidence"]; rows = ["address\tmodule\tname\tlength"]; info = {x[0]: x for x in tsv(f"{K}/rows_info.tsv")[1:]}
reserved = {x[0]: x[1] for x in tsv(f"{E.W}/rebuild/candidates/manual/pending/2026-12-10_codex_pass32/RESERVED.tsv")[1:]}
link = {l.split()[0]: l.strip() for l in open(f"{K}/link.out") if l.strip() and not l.startswith(" ")} if os.path.exists(f"{K}/link.out") else {}
pkl = {l.split()[0]: l.split(" ", 1)[1].strip() for l in open(f"{K}/pk.out") if l.strip()} if os.path.exists(f"{K}/pk.out") else {}
vt = {l.split()[0]: l.split(" ", 1)[1].strip() for l in open(f"{K}/vt.out") if l.strip()} if os.path.exists(f"{K}/vt.out") else {}
mv = tsv(f"{K}/moves.tsv"); mvd = {x[0]: x for x in mv[1:]}
summ = ["# C32X gate summary (one line per row): grade strict / non-strict, test, purity src/test, banned text, PDB sets, pk_all counts, link dups, vtgate2, tracker"]
for e in pay:
    a = e["address"]; s, n = st.get(a, ("-", "-")), ns.get(a, ("-", "-")); g = gt.get(a, {})
    t = e.get("test_cpp", ""); kind = "links-row" if re.search(r"^\s*#\s*define\s+FABLE_TEST_LINK_SUBJECT", t, re.M) else ("includes-row" if re.search(r'#\s*include\s*"[^"]*' + a, t) else ("model-only" if t else "none"))
    res.append(f"{a}\t{s[0]}\t{s[1]}\t{n[0]}\t{n[1]}")
    ok = s[0] in ("MATCH", "RELOCATION_MATCH") and n[0] in ("MATCH", "RELOCATION_MATCH") and s[1] == "PASS"
    ver.append(f"{a}\t{e['module']}\t{s[0] if ok else 'HOLD'}\tstrict {s[0]} {s[1]} + non-strict {n[0]} {n[1]}; gates in evidence/GATES.txt; test {kind}\tnone")
    ss.append(f"{a}\t{e['leaf']}\t{s[0]}\t{e['leaf']}")
    q = qname(e["leaf"]) if e["leaf"].startswith("?") else None
    now = reserved.get(a, f"{e['module']}::{e['name']}")
    if q and f"{q[0]}::{q[1]}" != now and not (q[0] == "_global" and now == q[1]): rel.append(f"{a}\t{q[0]}\t{q[1]}\t{now}\t{now.rsplit('::', 1)[0] if '::' in now else '_global'}")
    if kind == "model-only": debt.append(f"{a}\tR-HOSTMODEL: model-only test: it never links the row object (fill in what it models)\truns/{r}/tests/{a}_test.cpp")
    rows.append(f"{a}\t{e['module']}\t{e['name']}\t{info.get(a, ['', '', '', '-'])[3]}")
    sp = f"{E.A}/ovr/{a}.cpp" if os.path.exists(f"{E.A}/ovr/{a}.cpp") else E.codex_row(a)[1]   # the graded source: gp.py's ovr wins
    shutil.copyfile(sp, f"{R}/rows/{a}.cpp") if sp else open(f"{R}/rows/{a}.cpp", "w").write(e["source_cpp"])
    if open(f"{R}/rows/{a}.cpp").read() != e["source_cpp"]: sys.exit(f"{a}: rows/ source differs from the graded payload source")
    if t: open(f"{R}/tests/{a}_test.cpp", "w").write(t)
    for src, dst in ((f"{K}/link/{a}.txt", f"LINK_{a}.txt"), (f"{K}/pairs/{a}.tsv", f"PAIRS_{a}.tsv"), (f"{K}/pk/{a}.tsv", f"PK_{a}.tsv"), (f"{K}/vt_{a}.txt", f"VT_{a}.txt")):
        if os.path.exists(src): shutil.copyfile(src, f"{V}/{dst}")
    m = mvd.get(a); tr = f"{m[1]}-->{m[2]}" if m else "unchanged"
    summ.append(f"{a}\tstrict {s[0]} {s[1]}\tnonstrict {n[0]} {n[1]}\tpurity {g.get('purity_src', '-')}/{g.get('purity_test', '-')}\tbanned {g.get('banned', '-')}\tpdb {g.get('pdb_sets', '-')}\t"
                f"pk [{pkl.get(a, '-')}]\tlink [{link.get(a, '-').split(' ', 1)[-1]}]\tvt [{vt.get(a, '')}]\tself {tr}\twarns {g.get('warns', '-')}\ttest {kind}")
tab = set(tuple(x[:2]) for x in E.table()); adds = ["action\tsymbol\ttarget\twitness\tnote"]; seen = set()
for a in addrs:
    for x in tsv(f"{K}/pairs/{a}.tsv")[1:]:
        if (x[0], x[1]) not in tab and (x[0], x[1]) not in seen: seen.add((x[0], x[1])); adds.append(f"add\t{x[0]}\t{x[1]}\t{a}\trelocation identity pair of the new row {a}")
nsplit = [x for x in mv[1:] if x[2].startswith("split") and not x[1].startswith("split")]
summ.append(f"tracker: {max(len(mv) - 1, 0)} moves, {len(nsplit)} new splits; link: " + (", ".join(f"{a} {v}" for a, v in link.items() if " no_object=0 " not in v + " " or " own_dups=0" not in v) or "0 duplicates, every definer compiled"))
W_ = lambda n, L: open(f"{R}/{n}", "w").write("\n".join(L) + "\n")
W_("RESULTS.tsv", res); W_("VERDICTS.tsv", ver); W_("SELF_SYMBOLS.tsv", ss); W_("MANIFEST_RELABEL.tsv", rel); W_("TABLE_CHANGES.tsv", adds); W_("rows.tsv", rows)
W_("EXPECTED_MOVES.tsv", ["address\told\tnew\trun"] + [f"{x[0]}\t{x[1]}\t{x[2]}\t{r}" for x in mv[1:]]); open(f"{R}/rows.txt", "w").write("\n".join(addrs) + "\n")
shutil.copyfile(f"{K}/payload.json", f"{R}/payload.json")
if not os.path.exists(f"{R}/DEBT.tsv"): W_("DEBT.tsv", debt)
for n, h in (("NAME_FIXES.tsv", "address\told\tnew\tevidence"), ("DESCRIPTIVE_NAMES.tsv", "address\tsymbol\tbasis\tnote"), ("CATALOG_CHANGES.tsv", "address\tfield\tnew\told\tnote"),
             ("HAND_TABLE_CHANGES.tsv", "action\tsymbol\ttarget\twitness\tnote"), ("T3_PULL.tsv", "tag\taddress\tline"), ("BOUNDS.tsv", "start\tlength\tname\tevidence")): keep(n, h)
open(f"{V}/GATES.txt", "w").write("\n".join(summ) + "\n")
for src, dst in (("gates.tsv", "GATES_TABLE.tsv"), ("grade.log", "GRADE_strict.txt"), ("grade_ns.log", "GRADE_nonstrict.txt"), ("objcheck9.txt", "OBJCHECK9.txt"), ("moves.tsv", "TRACKER_SIM.tsv")):
    if os.path.exists(f"{K}/{src}"): shutil.copyfile(f"{K}/{src}", f"{V}/{dst}")
q = f"{E.W}/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv"; hits = []
if os.path.exists(q):
    for l in open(q, errors="replace"):
        if any(a in l.lower() for a in addrs): hits.append(l.rstrip("\n")[:400])
open(f"{V}/T3_GREP.txt", "w").write(f"# case-insensitive grep of T3_PORT_QUEUE.tsv for {' '.join(addrs)}\n" + ("\n".join(hits) if hits else "no line") + "\n")
if not os.path.exists(f"{R}/README.md"):
    open(f"{R}/README.md", "w").write(f"# C32X run {r}: (fill in)\n\n| Row | Leaf | Test |\n|---|---|---|\n" + "".join(f"| 0x{e['address'].upper()} | `{e['leaf']}` | (fill in) |\n" for e in pay) +
        "\n## Landing order\n(fill in)\n\n## Gates (evidence/GATES.txt)\n" + "\n".join("- " + x for x in summ[1:]) + "\n\n## Tracker (evidence/TRACKER_SIM.tsv)\n(fill in)\n\n## T3_PORT_QUEUE lines settled\n" + ("None (case-insensitive grep: no line)." if not hits else "(see evidence/T3_GREP.txt)") + "\n")
big = [p for p in glob.glob(f"{R}/**", recursive=True) if os.path.isfile(p) and os.path.getsize(p) > 400 * 1024]
print("\n".join(summ)); print("files over 400 KB:", " ".join(big) or "none")
