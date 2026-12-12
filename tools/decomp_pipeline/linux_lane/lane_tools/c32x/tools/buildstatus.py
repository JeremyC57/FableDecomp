#!/usr/bin/env python3
"""buildstatus.py [--state DIR] [--out DIR]: rebuild STATUS.tsv, HELD.tsv and UNITS.tsv for the open Codex pass 32 rows.

Usage:  S=... python3 -I $A/c32x/tools/buildstatus.py            (writes $A/STATUS.tsv HELD.tsv UNITS.tsv)
Inputs (paths from $S / c32env, nothing hard-coded):
  RESERVED  $W/rebuild/candidates/manual/pending/2026-12-10_codex_pass32/RESERVED.tsv   open = note not starting "landed"
  X         c32env.X: rows/<a>/ or t1b/<a>/ via c32env.codex_row (verify/ROWS_C32.tsv `source` decides), STATUS.tsv (Codex
            grade), verify/ROWS_C32.tsv (bucket, coordinator parity / test), c32v + c32w AGENT_HELD.tsv (last RECORDED gate,
            from before C32X: not recomputed)
  T3        $W/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv, case-insensitive address grep
  batches   $W/rebuild/candidates/manual/batches/*_landing_c32x_*/ README.md AGENT_README.md *.tsv: case-insensitive address grep
            -> c32x_refs (the batch tags that mention the row)
  state     <state>/NOTES_MEMORY.tsv (address slice note) and <state>/UNITS_KNOWN.tsv (unit kind open_rows landed state;
            open_rows `@<slice>` = the NOTES rows of that slice). Default state dir: c32x/state next to this tool.
STATUS columns: address name set length bucket codex_grade coord_parity coord_test row_dir test_kind test_alternatename
                c32v_c32w_gate t3 c32x_refs slice note
HELD: every open row without a slice: address name bucket gate next c32x_refs note detail(c32v/c32w, cut to 240)
UNITS: UNITS_KNOWN expanded, plus RECOMPUTE (the rows without a slice; units.py / own.py are not rewritten).
Codex files are read as text only, never executed.
"""
import os, re, sys, csv, glob
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(H, ".."))
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool tree
import c32env as E
args = sys.argv[1:]; out = E.A; state = os.path.join(E.C, "state")
while args:
    a = args.pop(0)
    if a == "--out": out = args.pop(0)
    elif a == "--state": state = args.pop(0)
    else: sys.exit(__doc__)
M = f"{E.W}/rebuild/candidates/manual"


def tsv(path, key):
    d = {}
    if os.path.exists(path):
        with open(path, newline="", encoding="utf-8", errors="replace") as f:
            for r in csv.DictReader(f, delimiter="\t", quoting=csv.QUOTE_NONE):
                k = (r.get(key) or "").lower().replace("0x", "")
                if k: d[k] = r
    return d


def lines(path):
    if not os.path.exists(path): return []
    return [l.rstrip("\n").split("\t") for l in open(path, encoding="utf-8") if l.strip()][1:]


res = tsv(f"{M}/pending/2026-12-10_codex_pass32/RESERVED.tsv", "address")
open_rows = sorted(a for a, r in res.items() if not r["note"].startswith("landed"))
st = tsv(f"{E.X}/STATUS.tsv", "address"); rc = tsv(f"{E.X}/verify/ROWS_C32.tsv", "address")
hv = tsv(f"{E.X}/c32v/AGENT_HELD.tsv", "address"); hw = tsv(f"{E.X}/c32w/AGENT_HELD.tsv", "address")
t3 = open(f"{M}/naming/T3_PORT_QUEUE.tsv", encoding="utf-8", errors="replace").read().lower()
notes = {p[0].lower(): (p[1] if len(p) > 1 else "-", p[2] if len(p) > 2 else "-") for p in lines(f"{state}/NOTES_MEMORY.tsv")}
btext = {}
for d in sorted(glob.glob(f"{M}/batches/*_landing_c32x_*/")):
    tag = os.path.basename(d.rstrip("/")).split("_landing_c32x_", 1)[1]
    txt = []
    for f in glob.glob(d + "README.md") + glob.glob(d + "AGENT_README.md") + glob.glob(d + "*.tsv"):
        txt.append(open(f, encoding="utf-8", errors="replace").read().lower())
    btext[tag] = "\n".join(txt)


def test_kind(t, a):
    if not t: return "none", "-"
    s = open(t, encoding="utf-8", errors="replace").read()
    alt = "yes" if "alternatename" in s else "no"
    if re.search(r"^\s*#\s*define\s+FABLE_TEST_LINK_SUBJECT", s, re.M): return "links-row", alt
    if re.search(r'#\s*include\s+"[^"]*' + a + r'\.cpp"', s): return "includes-row", alt
    return "model-only", alt


rows = []
for a in open_rows:
    r = res[a]; d, src, t = E.codex_row(a)
    tk, alt = test_kind(t, a)
    g = hw.get(a) or hv.get(a)
    gate = (g.get("deciding_gate") or g.get("gate")) if g else "-"
    det = (g.get("missing_evidence") or g.get("detail") or "-")[:240] if g else "-"
    c = rc.get(a, {}); n = notes.get(a, ("-", "-"))
    refs = ",".join(k for k, v in btext.items() if a in v) or "-"
    rows.append(dict(address=a, name=r["name"], set=r["set"], length=r["length"], bucket=c.get("bucket") or "-",
                     codex_grade=(st.get(a) or {}).get("grade") or "-", coord_parity=c.get("coord_parity") or "-",
                     coord_test=c.get("coord_test") or "-", row_dir=os.path.relpath(d, E.X) if d else "-", test_kind=tk,
                     test_alternatename=alt, c32v_c32w_gate=gate or "-", t3="yes" if a in t3 else "no", c32x_refs=refs,
                     slice=n[0] or "-", note=n[1] or "-", detail=det))
os.makedirs(out, exist_ok=True)
cols = ["address", "name", "set", "length", "bucket", "codex_grade", "coord_parity", "coord_test", "row_dir", "test_kind",
        "test_alternatename", "c32v_c32w_gate", "t3", "c32x_refs", "slice", "note"]
clean = lambda s: str(s).replace("\t", " ").replace("\n", " ")
with open(f"{out}/STATUS.tsv", "w", encoding="utf-8") as f:
    f.write("\t".join(cols) + "\n")
    for r in rows: f.write("\t".join(clean(r[k]) for k in cols) + "\n")

held = [r for r in rows if r["slice"] == "-"]
with open(f"{out}/HELD.tsv", "w", encoding="utf-8") as f:
    f.write("address\tname\tbucket\tgate\tnext\tc32x_refs\tnote\tdetail\n")
    for r in held:
        b = r["bucket"]
        if b.startswith("A_"):
            g, nxt = r["c32v_c32w_gate"], f"unit or fix for the {r['c32v_c32w_gate']} gate (last recorded gate; recheck after grading)"
        elif b.startswith("B_"):
            g, nxt = "test_port", f"port the test to the repo contract ({r['coord_test']}" + (", alternatename" if r["test_alternatename"] == "yes" else "") + ")"
        elif b.startswith("C_"):
            g, nxt = "no_test", "write a repo-contract test"
        elif b.startswith("D_"):
            g, nxt = r["coord_parity"].split("(")[0], f"fix the {r['coord_parity']} gate, then the test ({r['coord_test']})"
        else:
            g, nxt = "not_matched", "Codex HAND-AUTHORED TRIAL, no byte match (not in verify/ROWS_C32.tsv): last phase"
        f.write("\t".join(clean(x) for x in (r["address"], r["name"], b, g, nxt, r["c32x_refs"], r["note"], r["detail"])) + "\n")

byslice = {}
for r in rows: byslice.setdefault(r["slice"], []).append(r["address"])
with open(f"{out}/UNITS.tsv", "w", encoding="utf-8") as f:
    f.write("unit\tkind\topen_rows\tlanded_rows_touched\tstate\n")
    for p in lines(f"{state}/UNITS_KNOWN.tsv"):
        if len(p) > 2 and p[2].startswith("@"): p[2] = " ".join(byslice.get(p[2][1:], [])) or "-"
        f.write("\t".join(p) + "\n")
    f.write("\t".join(["RECOMPUTE", "to be derived after grading (units.py, own.py not rewritten)",
                       " ".join(r["address"] for r in held), "-", "see HELD.tsv for each row's gate"]) + "\n")
print(f"open {len(rows)}  sliced {len(rows) - len(held)}  held {len(held)}  -> {out}/STATUS.tsv HELD.tsv UNITS.tsv")
