#!/usr/bin/env python3
"""vtfinal500.py <b>: finish a vtunit run dir from its gate files (no hand verdicts). A unit is ACCEPT when every vtunit_gates.tsv line,
every census500.tsv line (vftable_definers / old_spellings / ggcopies / newname) of its class and the name gate (NEW FAIL count <= HEAD)
read PASS; otherwise every row of the unit moves to batches/<b>_hold/ (rows, orig, RESULTS with verdict HOLD and the failing gates).
Rewrites rows.txt, RESULTS.tsv, UNITS.tsv, SELF_SYMBOLS.tsv, CATALOG.tsv, head/payload.json for the accepted units, writes
evidence/GATES.tsv (per row, per gate), copies the grade logs and the tracker compare into evidence/, and runs lint499."""
import os, re, sys, json, shutil, subprocess, collections
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = "/home/user/FableDecomp"
CLEAN = f"{R}/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py"
b = sys.argv[1]; B = f"{W}/batches/{b}"; H = f"{W}/batches/{b}_hold"; V = f"{W}/work/vt_{b}"
def lines(p): return [l.split("\t") for l in open(p).read().splitlines() if l]
units = {f[0]: f[1] for f in lines(f"{B}/UNITS.tsv")[1:]}
g = collections.defaultdict(dict); cls = {}
for X, a, gate, v, d in (f[:5] for f in lines(f"{B}/evidence/vtunit_gates.tsv")[1:]): g[a][gate] = v; cls[a] = X
cen = collections.defaultdict(dict)
for X, c, v, d in (f[:4] for f in lines(f"{B}/evidence/census500.tsv")[1:]): cen[X][c] = v
ucls = {u: cls.get(u) or cls.get(next(a for a in units if units[a] == u)) for u in set(units.values())}
for a, u in units.items():
    for c, v in cen[ucls[u]].items(): g[a]["census_" + c] = v
    fh = len(re.findall(r"^\s*FAIL\b", open(f"{B}/evidence/ng500/{a}_h.txt").read(), re.M))
    fn = len(re.findall(r"^\s*FAIL\b", open(f"{B}/evidence/ng500/{a}_n.txt").read(), re.M))
    g[a]["name_gate"] = "PASS" if fn <= fh else f"FAIL {fh}->{fn}"
# s_unit_check (Option S units) on a sandbox that holds the batch's rows, --objdir the thin objects (DEF of every member's Leaf)
import runpy
_sv = sys.argv; sys.argv = ["vtunit500.py", "noop", b]; VT = runpy.run_path(f"{W}/tools/vtunit500.py"); sys.argv = _sv
ent = VT["catalog"](); files = {ent[a]["Source"]: open(f"{B}/rows/{a}.cpp", encoding="utf-8").read() for a in units if os.path.exists(f"{B}/rows/{a}.cpp")}
VT["sandbox"](f"{V}/root_s", files)
su = subprocess.run(["python3", f"{R}/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/s_unit_check.py", f"{V}/root_s", "--objdir", f"{V}/ps/wd"],
                    capture_output=True, text=True).stdout
mine = [l for l in su.splitlines() if any(f"owner {u} " in l for u in set(units.values()))] + [l for l in su.splitlines() if l.startswith("s units")]
open(f"{B}/evidence/s_unit_check.txt", "w").write("\n".join(mine) + "\n")
for a, u in units.items():
    ln = [l for l in mine if f"owner {u} " in l]
    g[a]["s_unit_check"] = "PASS" if ln and ln[0].startswith("OK") and "DEF ok" in ln[0] else "FAIL"
trk = open(f"{W}/work/trkcmp_{b}.txt").read() if os.path.exists(f"{W}/work/trkcmp_{b}.txt") else ""
moved = {l.split()[0] for l in trk.splitlines()[1:] if "->" in l}
for a, u in units.items():
    g[a]["track_dry"] = "PASS" if ((f"{a} rtti_identified -> agree_pdb" in trk) if a != u else (a not in moved)) else "FAIL"
bad_moves = [l for l in trk.splitlines()[1:] if "->" in l and "rtti_identified -> agree_pdb" not in l]
ks = ["vland", "vland_strict_leaf", "s_unit_check", "strict_r449d", "objgate_owner", "xr_callees", "thin_binds", "link", "census_vftable_definers",
      "census_old_spellings", "census_ggcopies", "census_newname", "name_gate", "track_dry"]
hold = {u for a, u in units.items() if any(v != "PASS" and not v.startswith("R500") for v in g[a].values())} | ({u for u in units.values()} if bad_moves else set())
rul = {u: sorted({v for a, uu in units.items() if uu == u for v in g[a].values() if v.startswith("R500")}) for u in set(units.values())}
with open(f"{B}/evidence/GATES.tsv", "w") as o:
    o.write("address\tunit\t" + "\t".join(ks) + "\n")
    for a in units: o.write(a + "\t" + units[a] + "\t" + "\t".join(g[a].get(k, "n/a") for k in ks) + "\n")
for k in ("ph", "pn", "ps", "sh", "sn"):
    if os.path.exists(f"{V}/{k}/vland.log"): shutil.copy(f"{V}/{k}/vland.log", f"{B}/evidence/vland_{k}.log")
if trk: open(f"{B}/evidence/track_dry.txt", "w").write(trk)
res = lines(f"{B}/RESULTS.tsv")
for f in res[1:]:     # a unit that is gate-clean only under a ruling says so in its reason (no exemption without a ruling)
    f[4] = re.sub(r" \[rests on [^\]]*\]$", "", f[4])
    if f[1] == "ACCEPT" and rul.get(units.get(f[0])): f[4] += " [rests on " + ", ".join(rul[units[f[0]]]) + ": see RULINGS_NEEDED.tsv]"
if hold:
    if os.path.exists(H): subprocess.run(["python3", CLEAN, W, H], capture_output=True)
    for d in ("rows", "orig/rows", "orig/tests"): os.makedirs(f"{H}/{d}", exist_ok=True)
    hr = [res[0]]
    for f in res[1:]:
        if units.get(f[0]) in hold:
            why = "; ".join(f"{k} {v}" for k, v in g[f[0]].items() if v != "PASS") or "unit member held"
            hr.append([f[0], "HOLD", f[2], f[3], f"{b}: NF500 vtunit HOLD (unit {units[f[0]]}): {why}"[:400]])
            for p in (f"rows/{f[0]}.cpp", f"orig/rows/{f[0]}.cpp", f"orig/tests/{f[0]}_test.cpp"):
                if os.path.exists(f"{B}/{p}"): shutil.move(f"{B}/{p}", f"{H}/{p}")
    open(f"{H}/RESULTS.tsv", "w").write("".join("\t".join(x) + "\n" for x in hr))
    keep = lambda a: units.get(a) not in hold
    res = [res[0]] + [f for f in res[1:] if keep(f[0])]
    for fn in ("UNITS.tsv", "SELF_SYMBOLS.tsv", "CATALOG.tsv"):
        L = lines(f"{B}/{fn}"); open(f"{B}/{fn}", "w").write("".join("\t".join(x) + "\n" for x in [L[0]] + [f for f in L[1:] if keep(f[0])]))
    rt = open(f"{B}/rows.txt").read().split()      # read before the rewrite (opening for write truncates)
    open(f"{B}/rows.txt", "w").write("".join(a + "\n" for a in rt if keep(a)))
    p = json.load(open(f"{B}/head/payload.json")); p["result"]["authored"] = [x for x in p["result"]["authored"] if keep(x["address"])]
    json.dump(p, open(f"{B}/head/payload.json", "w"))
open(f"{B}/RESULTS.tsv", "w").write("".join("\t".join(x) + "\n" for x in res))
print(b, "units", len(set(units.values())), "held", sorted(hold), "bad tracker moves", bad_moves)
print(subprocess.run(["python3", f"{W}/tools/lint499.py", B], capture_output=True, text=True).stdout.strip())
