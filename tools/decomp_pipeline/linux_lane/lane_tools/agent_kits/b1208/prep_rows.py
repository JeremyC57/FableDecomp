#!/usr/bin/env python3
"""prep_rows.py: stage Account B's 2026-12-08 hand-authoring pool (every `parked` row of UNMATCHED_ROWS.tsv) on the lane.

    S=/opt/fable_lane python3 tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/b1208/prep_rows.py [--only addr,...]

For each row it writes (LANE ONLY, never the repo):
  $S/w22/b1208/<addr>/  differ/<addr>.cpp + draft_original.cpp (closest_version), hdr/, prior/ (copies of every pending/batch file
                        naming the address, newest first, capped), HINTS.md, rows.tsv, dis_all.txt (retail listing)
  $S/batch/b1208_oracle.tsv  (address, module::name, length, bytes) -- retail bytes, scratch only
  $S/w22/b1208/POOL.tsv      (address, module, name, length, length_source, best, grades, priority, draft)
Retail length, first source that has it: DIFFER(XvY) Y of the record, park50 RESULTS retail_bytes, never_attempted EXTENTS length,
boundary-overrides-pending corrected_length, else bounds/extent.py (validated against the rows that have a Y: see the printed check).
"""
import csv, glob, os, re, shutil, subprocess, sys
ROOT = "/home/user/FableDecomp"; os.chdir(ROOT)
S = os.environ["S"]; B = f"{S}/w22/b1208"
sys.path.insert(0, ROOT + "/tools/decomp_pipeline/linux_lane/lane_tools/bounds")
only = None
if "--only" in sys.argv: only = set(sys.argv[sys.argv.index("--only") + 1].lower().split(","))
P = "rebuild/candidates/manual/pending"
U = [r for r in csv.DictReader(open("rebuild/candidates/manual/UNMATCHED_ROWS.tsv"), delimiter="\t") if r["status"].startswith("parked")]
if only: U = [r for r in U if r["address"].lower() in only]
known = {}
for r in csv.DictReader(open(f"{P}/2026-12-02_park50/RESULTS.tsv"), delimiter="\t"):
    if r["retail_bytes"].isdigit(): known.setdefault(r["address"].lower(), (int(r["retail_bytes"]), "park50"))
for r in csv.DictReader(open(f"{P}/never_attempted/EXTENTS.tsv"), delimiter="\t"):
    if (r.get("length") or "").isdigit(): known.setdefault(r["address"].lower(), (int(r["length"]), "never_attempted/EXTENTS"))
for l in open("rebuild/oracles/boundary-overrides-pending.tsv"):
    c = l.rstrip("\n").split("\t")
    if len(c) >= 3 and c[2].isdigit(): known.setdefault(c[0].lower().replace("0x", ""), (int(c[2]), "boundary-overrides-pending"))
# Checked by hand 2026-12-08: the record's Y overruns the int3 pad (0x00C72200: 741 = end of its inline index table at 0x00C724E5)
# or is 0 (0x00970DF0). 0x0132D470 is not in .text (no extent): dropped from the pool.
OVERRIDE = {"00c72200": (741, "extent.py (record Y 770 overruns the pad)"), "00970df0": (307, "extent.py (record Y is 0)")}
U = [r for r in U if r["address"].lower() != "0132d470"]
from extent import Exe
E = Exe()
exe = open(os.environ["FABLE_EXE"], "rb").read()
import struct
pe = struct.unpack_from("<I", exe, 0x3c)[0]; nsec = struct.unpack_from("<H", exe, pe + 6)[0]; opt = struct.unpack_from("<H", exe, pe + 20)[0]
secs = [struct.unpack_from("<IIII", exe, pe + 24 + opt + 40 * i + 8)[1:] for i in range(nsec)]
def rd(va, n):
    for sva, rs, ro in secs:
        if sva <= va - 0x400000 < sva + rs: o = va - 0x400000 - sva + ro; return exe[o:o + n]
# index of pending / batch files that mention each address (for prior/)
want = {r["address"].lower() for r in U}
mention = {}
files = [f for f in glob.glob(f"{P}/**/*", recursive=True) if os.path.isfile(f) and os.path.getsize(f) < 400000 and not f.endswith((".obj", ".exe", ".bin"))]
pat = re.compile(r"(?i)(?:0x)?(00[0-9a-f]{6})")
for f in files:
    try: t = open(f, errors="replace").read()
    except Exception: continue
    for m in set(x.lower() for x in pat.findall(t)) & want: mention.setdefault(m, []).append(f)
os.makedirs(B, exist_ok=True); os.makedirs(f"{S}/batch", exist_ok=True)
orc = [] ; pool = []; chk = [0, 0]
for r in U:
    a = r["address"].lower(); va = int(a, 16)
    m = re.search(r"DIFFER\((\d+)v(\d+)\)", r["best_grade_on_record"] or "")
    try: ext = E.scan(va)["extent"]
    except Exception: ext = None
    if a in OVERRIDE: n, src = OVERRIDE[a]
    elif m and int(m.group(2)) > 0:
        n, src = int(m.group(2)), "DIFFER record"
        if ext is not None: chk[0] += 1; chk[1] += (ext == n)
    elif a in known: n, src = known[a]
    elif ext: n, src = ext, "extent.py"
    else: n, src = int(r["length_estimate"] or 0), "length_estimate (UNVERIFIED)"
    W = f"{B}/{a}"
    for d in ("differ", "hdr", "prior"): os.makedirs(f"{W}/{d}", exist_ok=True)
    draft = r["closest_version"]
    if draft and os.path.isfile(draft) and draft.endswith(".cpp") and ".test." not in draft and not draft.endswith("_test.cpp"):
        if not os.path.exists(f"{W}/differ/{a}.cpp"): shutil.copy(draft, f"{W}/differ/{a}.cpp")
        shutil.copy(draft, f"{W}/draft_original.cpp")
    else: draft = draft + " (not a source: write from the listing)" if draft else "(none)"
    ms = sorted(mention.get(a, []), key=lambda f: os.path.basename(os.path.dirname(f)) + f, reverse=True)
    with open(f"{W}/prior/WHERE.txt", "w") as fh: fh.write("\n".join(ms) + "\n")
    for f in ms[:40]:
        dst = f"{W}/prior/" + f[len(P) + 1:].replace("/", "__")
        if not os.path.exists(dst): shutil.copy(f, dst)
    b = rd(va, n); orc.append(f"{a}\t{r['module']}::{r['name']}\t{n}\t{b.hex()}")
    open(f"{W}/rows.tsv", "w").write(f"address\tmodule\tname\tlength\tsource\n{a}\t{r['module']}\t{r['name']}\t{n}\t{draft}\n")
    if not os.path.exists(f"{W}/dis_all.txt"):
        with open(f"{W}/dis_all.txt", "w") as fh:
            subprocess.run(["python3", f"{S}/tools/xdis.py", a, hex(n)], stdout=fh, stderr=subprocess.STDOUT)
    st = r["status"]
    with open(f"{W}/HINTS.md", "w") as fh:
        fh.write(f"# 0x{a.upper()} {r['module']}::{r['name']} ({n} bytes; length from {src}; extent.py says {ext})\n")
        fh.write(f"- UNMATCHED_ROWS status: {st[:600]}\n- best grade on record: {r['best_grade_on_record'] or '(none)'} ({r['grades_on_record']} grades on record)\n")
        fh.write(f"- closest_version on record: {draft} (copied to differ/{a}.cpp when it is a source). It is often NOT the newest draft:\n")
        fh.write(f"  prior/WHERE.txt lists every pending file naming this address ({len(ms)}); prior/ holds copies of the newest 40.\n")
        fh.write("- dis_all.txt is the retail listing (grep it, never dump it).\n")
    g = int(r["grades_on_record"] or 0)
    res = abs(int(m.group(1)) - int(m.group(2))) if m else None
    pri = (0 if "HELD_EXACT" in " ".join(open(f).read() for f in ms[:3] if f.endswith(".tsv")) else 1, 0 if m else 1, res if res is not None else n, n)
    pool.append([a, r["module"], r["name"], str(n), src, r["best_grade_on_record"] or "", str(g), str(pri), draft])
with open(f"{S}/batch/b1208_oracle.tsv", "w") as fh: fh.write("address\tname\tlength\tbytes\n" + "\n".join(orc) + "\n")
if not only:
    with open(f"{B}/POOL.tsv", "w") as fh:
        fh.write("address\tmodule\tname\tlength\tlength_source\tbest\tgrades\tpriority\tdraft\n")
        for p in pool: fh.write("\t".join(p) + "\n")
print(f"rows {len(U)}; extent.py agrees with the DIFFER Y on {chk[1]}/{chk[0]}")
import collections; print(collections.Counter(p[4] for p in pool))
