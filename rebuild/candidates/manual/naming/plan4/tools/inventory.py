#!/usr/bin/env python3
"""inventory.py REC_JSON ADDR_FAMILY SWEEP_KITS_DIR REPO OUT_DIR
PLAN4 inventory: every tracker record with an open status (plus agree_unverified / agree_descriptive) gets one family.
  REC_JSON        naming_status.py --dump-rec at the tip (tracker truth; the sums below are asserted against it)
  ADDR_FAMILY     plan3/classify.py output re-run on the census in the repo (object truth per address at the census commit)
  SWEEP_KITS_DIR  plan3/kits.py output folder (S1_*/S2_* files give each sweep line its route)
  REPO            a checkout at the tip (T3 queue, kit LEFT.tsv files, E1 emitter grades)
Writes OUT_DIR/INVENTORY.tsv (family x tracker status, asserted), FAMILY_DETAIL.tsv (kinds, routes, tried / booked / untried, range),
E1_SPLIT.tsv, T3_CLASSES.tsv, T3_STRIKE_CANDIDATES.tsv and (not committed, large) ADDR_INVENTORY.tsv.
Read-only on the repo."""
import collections, glob, json, os, re, sys
REC, AF, KD, REPO, OUT = sys.argv[1:6]
os.makedirs(OUT, exist_ok=True)
OPEN = ("split_fixable", "split_unknown", "split_pdb_multi", "rtti_conflict", "rtti_identified", "standin", "unmeasured")
SIDE = ("agree_unverified", "agree_descriptive")
rec = json.load(open(REC))
fam = {}
for l in open(AF, encoding="utf-8", errors="replace").read().splitlines()[1:]:
    x = l.split("\t"); fam[x[0]] = x
def names(x): return x.get("names") or [s.split(" (")[0] for s in x.get("spellings", "").split(" || ") if s]
byname = collections.defaultdict(list)
for a, x in rec.items():
    for n in names(x): byname[n].append(a)
# sweep routes
route = {}
for f in glob.glob(os.path.join(KD, "S[12]_*.tsv")):
    for l in open(f, encoding="utf-8", errors="replace"):
        if l.startswith("#") or l.startswith("address"): continue
        x = l.rstrip("\n").split("\t")
        if len(x) > 4: route[x[0]] = x[4]
# T3
HEX = re.compile(r"0x([0-9A-Fa-f]{8})")
t3 = collections.defaultdict(list); t3lines = []
def t3class(src, unit, reason):
    u = unit.lower(); s = src.lower()
    if u.startswith("shared-name cluster"): return "shared-name cluster"
    if "pick-any debt" in u or u.startswith("debt") or "copy defect" in u or "scaffolding" in u: return "copy / debt booking"
    if s.startswith("flatten"): return "flatten (catalog / unit hygiene)"
    if "identity" in u or s.startswith("route4-identity"): return "identity research"
    if "standin_alias" in u: return "standin_alias port"
    if "header" in u or "clone header" in u: return "header port / round"
    if u.startswith("held") or "hold" in u: return "held"
    if "self respell" in u or u in ("self", "self port", "respell", "name", "callee respell") or "signature respell" in u: return "self / binder respell"
    if u.startswith("port (census)"): return "port (census)"
    if u.startswith("port"): return "port"
    if "thin-row" in u or "thin row" in u or u.startswith("unit") or "drectve" in u: return "unit / thin row"
    if "alloc pdb symbol" in u or "strong definer" in u or "duplicate ctor" in u: return "strong definer (LNK2005)"
    if u in ("note", "done", "comment", "tools", "tests", "test", "hygiene", "catalog", "table", "ruling", "rejected", "verifier", "relabel"): return "note / tools / table"
    return "other"
for i, l in enumerate(open(os.path.join(REPO, "rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv"), encoding="utf-8", errors="replace")):
    if i == 0: continue
    x = l.rstrip("\n").split("\t") + ["", "", "", ""]
    cls = t3class(x[0], x[2], x[3]); ad = [h.lower() for h in HEX.findall(x[1])]
    t3lines.append((x[0], ad, x[2], cls))
    for a in ad: t3[a].append((x[0], cls))
# LEFT lines of the PLAN3 kits (target column 2 when present, else column 1)
left = collections.defaultdict(list)
for f in glob.glob(os.path.join(REPO, "rebuild/candidates/manual/pending/2026-12-15_plan3/*/LEFT.tsv")):
    kit = f.split("/")[-2]
    for i, l in enumerate(open(f, encoding="utf-8", errors="replace")):
        x = l.rstrip("\n").split("\t")
        if i == 0 or len(x) < 2: continue
        for c in x[:2]:
            c = c.lower().replace("0x", "")
            if re.fullmatch(r"[0-9a-f]{8}", c): left[c].append(kit)
# E1 emitter grades
e1 = {}
p = os.path.join(REPO, "rebuild/candidates/manual/naming/plan3/out/E1_EMITTER_GRADES.tsv")
for i, l in enumerate(open(p, encoding="utf-8", errors="replace")):
    x = l.rstrip("\n").split("\t")
    if i and len(x) >= 5: e1[x[0].lower()] = x[4].split("/")[0]
def side_rows(rows):
    lo = hi = 0
    for r in rows.split(","):
        r = r.strip()
        if not re.fullmatch(r"[0-9a-f]{8}", r): continue
        if int(r, 16) < 0x00840000: lo += 1
        else: hi += 1
    return lo, hi
inv = collections.defaultdict(collections.Counter)
det = collections.defaultdict(lambda: collections.defaultdict(collections.Counter))
addr_out = []; e1split = collections.Counter(); strikes = []
for a, x in sorted(rec.items()):
    st = x["status"]
    if st not in OPEN and st not in SIDE: continue
    kind = grp = rows = flags = ""; note = ""
    if a in fam:
        f = fam[a]; family, grp, kind, rows, flags = f[2], f[3], f[4], f[9], f[11] if len(f) > 11 else ""
        if f[1] != st: note = "census_status=" + f[1]
    else:
        family = None
        if st == "standin":
            for b in byname[names(x)[0]] if names(x) else []:
                if b != a and b in fam: family, note, kind = fam[b][2], "funclet_record_of=" + b, fam[b][4]; break
        if family is None:
            family = {"agree_unverified": "F2_unverified_no_hint", "agree_descriptive": "G1_agree_descriptive", "unmeasured": "U0_unmeasured"}.get(st, "R0_not_in_census_partition")
    if st == "agree_descriptive": family = "G1_agree_descriptive"
    inv[family][st] += 1
    d = det[family]
    d["kind"][kind or "-"] += 1
    if a in route: d["route"][route[a]] += 1
    booked = a in t3; tried = a in left
    d["state"]["t3_booked" if booked else "left_tried" if tried else "untried"] += 1
    lo, hi = side_rows(rows)
    d["range"]["rows<0x840000"] += lo; d["range"]["rows>=0x840000"] += hi
    d["range"]["addr<0x840000" if int(a, 16) < 0x00840000 else "addr>=0x840000"] += 1
    if note.startswith("funclet"): d["flag"]["funclet_record"] += 1
    elif note: d["flag"]["status_moved_since_census"] += 1
    if family.startswith("E1_"):
        v = e1.get(a, "NO_EMITTER_OR_NOT_GRADED"); e1split[(v, "t3_booked" if booked else "open")] += 1
    addr_out.append((a, st, family, kind, grp, route.get(a, ""), "t3" if booked else "", ",".join(sorted(set(left.get(a, [])))), note))
# asserts: the inventory equals the tracker
tot = collections.Counter(x["status"] for x in rec.values())
for st in OPEN + SIDE:
    s = sum(c[st] for c in inv.values()); assert s == tot[st], (st, s, tot[st])
with open(os.path.join(OUT, "INVENTORY.tsv"), "w") as o:
    o.write("family\t" + "\t".join(OPEN + SIDE) + "\topen_total\n")
    for f in sorted(inv):
        c = inv[f]; o.write(f + "\t" + "\t".join(str(c[s]) for s in OPEN + SIDE) + "\t%d\n" % sum(c[s] for s in OPEN))
    o.write("TOTAL (= tracker)\t" + "\t".join(str(tot[s]) for s in OPEN + SIDE) + "\t%d\n" % sum(tot[s] for s in OPEN))
with open(os.path.join(OUT, "FAMILY_DETAIL.tsv"), "w") as o:
    o.write("family\trecords\tkinds\tsweep_routes\tstate\trange\tflags\n")
    for f in sorted(det):
        d = det[f]; j = lambda c: " ".join("%s:%d" % kv for kv in c.most_common(8))
        o.write("\t".join([f, str(sum(inv[f].values())), j(d["kind"]), j(d["route"]), j(d["state"]), j(d["range"]), j(d["flag"])]) + "\n")
with open(os.path.join(OUT, "E1_SPLIT.tsv"), "w") as o:
    o.write("emitter_grade_at_110a0fe10b\tt3_state\taddresses\n")
    for k, v in sorted(e1split.items()): o.write("%s\t%s\t%d\n" % (k[0], k[1], v))
# T3 classes, and lines whose every address already agrees (strike candidates for the coordinator; content must still be read)
tc = collections.Counter(); ts = collections.Counter()
AG = ("agree_pdb", "agree_std", "agree_descriptive")
for src, ad, unit, cls in t3lines:
    tc[cls] += 1
    sts = [rec[a]["status"] for a in ad if a in rec]
    if ad and sts and len(sts) == len(ad) and all(s in AG for s in sts) and cls in ("port", "port (census)", "self / binder respell", "standin_alias port", "header port / round", "identity research"):
        ts[cls] += 1; strikes.append((src, " ".join("0x" + a.upper() for a in ad), unit[:60], cls))
with open(os.path.join(OUT, "T3_CLASSES.tsv"), "w") as o:
    o.write("class\tlines\tlines_whose_addresses_all_agree_now\n")
    for k, v in tc.most_common(): o.write("%s\t%d\t%d\n" % (k, v, ts[k]))
with open(os.path.join(OUT, "T3_STRIKE_CANDIDATES.tsv"), "w") as o:
    o.write("source\taddresses\tunit\tclass\n")
    for s in strikes: o.write("\t".join(s) + "\n")
with open(os.path.join(OUT, "ADDR_INVENTORY.tsv"), "w") as o:
    o.write("address\ttracker_status\tfamily\tkind\tgroup\tsweep_route\tt3\tleft_in_kits\tnote\n")
    for r in addr_out: o.write("\t".join(r) + "\n")
print("inventory ok:", {s: tot[s] for s in OPEN + SIDE}, "families", len(inv))
