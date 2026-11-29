#!/usr/bin/env python3
"""NF498 item 3: why is each T1 address still open?  usage: t1hist.py <rec.json> <outdir>
Per T1 address, every caller that binds a non-PDB spelling (reloc_bindings witness call site -> containing manifest function) is
classified; the address takes the first blocker in this order:
  held      : the address or a wrong-spelling caller is in T3_PORT_QUEUE (column 2 / unit column), under a live lane lock, in an open
              COORDINATION_CLAIMS line, or on the brief's standing held list
  not_landed: a wrong-spelling caller function is not a landed row (nothing to edit)
  header_type: the PDB spelling names a class / enum type that no rebuild/include header declares and the caller source never names
  census    : the PDB spelling is also bound at another target, or another address's own Leaf / measured self is that symbol
  ready     : nothing above blocks it (a scripted binder respell)
"""
import sys, os, re, json, bisect, collections, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); sys.argv_ = sys.argv; sys.argv = [sys.argv[0]]
import ns498 as ns
from fam_base import R, t3_mentions
recp, out = sys.argv_[1], sys.argv_[2]
rec = json.load(open(recp)); ent = ns.landed_rows()
S = os.environ.get("S", "/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad")
starts = sorted(int(l.split("\t")[0], 16) for l in open(R + "/rebuild/manifest/functions.tsv").read().splitlines()[1:] if l)
def func_of(site):
    i = bisect.bisect_right(starts, int(site, 16)) - 1
    return "%08x" % starts[i] if i >= 0 else ""
bind = collections.defaultdict(lambda: collections.defaultdict(set))    # target -> symbol -> caller functions
sym_targets = collections.defaultdict(set)
for l in open(R + "/rebuild/oracles/reloc_bindings.tsv", encoding="utf-8", errors="replace").read().splitlines()[1:]:
    f = l.split("\t")
    if len(f) < 2 or not f[0]: continue
    t = f[1].lower(); sym_targets[ns.norm(f[0])].add(t)
    if len(f) > 2 and f[2]: bind[t][ns.norm(f[0])].add(func_of(f[2].lower()))
self_sym = collections.defaultdict(set)
for t, r in rec.items():
    if r.get("self_leaf"): self_sym[r["self_leaf"]].add(t)
q, men = t3_mentions()
locks = {}
for d in glob.glob(S + "/w22/nflocks/*/owner"):
    o = open(d).read().strip()
    if o and o != "released": locks[d.split("/")[-2]] = o
claims = ""
newest = {}
for l in open(R + "/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv").read().splitlines():
    f = l.split("\t")
    if len(f) > 4: newest[(f[1], f[2])] = l
claims = " ".join(l.lower() for l in newest.values() if l.split("\t")[4] not in ("done", "released"))
HELD = set("00b4d370,00bd3070,00890250,0091c080,0052c7e0,00a254a0,00adc190,00adc250,"
           "00adc4e0,00adcb90,00adce60,00be8e60,00bfbd80,00be6090,00bfb590".split(","))
AUD = {}
_ap = os.path.join(os.path.dirname(os.path.abspath(out + "/x")), "..", "T3_AUDIT.tsv")
for _p in (os.path.dirname(os.path.abspath(__file__)) + "/../T3_AUDIT.tsv", out + "/../T3_AUDIT.tsv"):
    if os.path.exists(_p):
        for l in open(_p).read().splitlines()[1:]:
            f = l.split("\t"); AUD[int(f[0])] = f[4].split(":")[0] + ":" + f[4].split(":")[1].split()[0] if ":" in f[4] else f[3]
        break
if os.environ.get("DROP_STALE"):
    # what-if: the coordinator has closed every T3 line T3_AUDIT.tsv calls stale
    for k in list(men):
        men[k] = [(i, tg) for i, tg in men[k] if not AUD.get(i, "").startswith("stale")]
        if not men[k]: del men[k]
def unit_cat(i):
    u = (q[i - 1][2] if len(q[i - 1]) > 2 else "").lower(); w = (q[i - 1][3] if len(q[i - 1]) > 3 else "").lower()
    if "census" in u: return "port(census)"
    if "stl" in u + w or "std::" in w: return "STL stand-in"
    if "standin_alias" in u or "stand-in" in w: return "stand-in class/type in binder"
    if "self" in u: return "self/unit"
    if "port" in u: return "port"
    return u.split()[0] if u.split() else "other"
def held_why(a):
    if a in men: return "t3:" + ",".join(sorted({tg for _, tg in men[a]}))[:40] + "[" + ",".join(sorted({unit_cat(i) + "/" + AUD.get(i, "?") for i, _ in men[a]}))[:80] + "]"
    if a in locks: return "lock:" + locks[a]
    if a in HELD: return "standing-held"
    if a in claims: return "claim"
    return ""
# types a header declares: class / struct / enum names in rebuild/include (word scan, cached)
hdr_types = set()
for p in glob.glob(R + "/rebuild/include/**/*.h", recursive=True):
    try: txt = open(p, encoding="utf-8", errors="replace").read()
    except OSError: continue
    hdr_types |= set(re.findall(r"\b(?:class|struct|enum|union)\s+([A-Za-z_]\w*)", txt))
def types_in(sym):
    body = sym.split("@@", 1)[1] if "@@" in sym else ""
    return set(re.findall(r"(?:V|U|W4)([A-Za-z_]\w*)@@", body)) - {"std", "_STL"}
srctext = {}
def src_of(a):
    if a not in srctext:
        try: srctext[a] = open(R + "/rebuild/src/compiled/" + ns.owner_source(ent[a]["Source"]), encoding="utf-8", errors="replace").read()
        except Exception: srctext[a] = ""
    return srctext[a]
# PDB type / scope names: every identifier the PDB name sets use as a class / struct / enum / scope
pdbset = ns.pdb_names(); pdbtypes = set()
for sym in pdbset:
    pdbtypes |= set(re.findall(r"(?:V|U|W4)([A-Za-z_]\w*)@", sym))
    m = re.match(r"^\?{1,2}[^@]*@((?:[A-Za-z_]\w*@)+)@", sym)
    if m: pdbtypes |= set(m.group(1).split("@"))
for l in open(R + "/ghidra_out/struct_layouts_egor.tsv", encoding="utf-8", errors="replace"):
    if l.startswith("@STRUCT"): pdbtypes.add(l.split("\t")[1].split("<")[0].split("::")[-1])
def madeup(sym):
    """the identifiers a binder spelling names that no PDB name set or PDB type uses (stand-in classes / scopes / types)"""
    ids = set(re.findall(r"(?:V|U|W4)([A-Za-z_]\w*)@", sym))
    m = re.match(r"^\?{1,2}[^@]*@((?:[A-Za-z_]\w*@)+)@", sym)
    if m: ids |= set(x for x in m.group(1).split("@") if x)
    return sorted(i for i in ids if i not in pdbtypes and i not in ("std", "_STL"))
def is_data(sym):
    return sym.startswith(("??_7", "??_R", "??_8")) or bool(re.match(r"^\?[^?@][^@]*@(?:[^@]+@)*@[0-4]", sym))
rows = []; hist = collections.Counter()
for t, r in sorted(rec.items()):
    if r["tier"] != "T1": continue
    good = r["pdb_spelling"]
    wrong = {s: c for s, c in bind.get(t, {}).items() if s != good}
    callers = set().union(*wrong.values()) if wrong else set()
    reasons = []
    # land_scripted holds the rows it EDITS (the binders), not the target: a target's own T3 line matters only for the binders it names
    # (`binder 0x...`) or, with no binder named (census lines), for all of them
    tl = [i for i, _ in men.get(t, [])]
    named_port = set(); census_line = False
    for i in tl:
        txt = " ".join(q[i - 1][2:4])
        nb = {func_of(x.lower()) for x in re.findall(r"0x([0-9a-fA-F]{8})", " ".join(re.findall(r"binder(?:\(s\))?[^:;]*", txt, re.I)))}
        if nb: named_port |= nb
        elif AUD.get(i, "live").startswith("live"): census_line = True
    for c in sorted(callers):
        hc = held_why(c)
        if hc: reasons.append(("held", c + " " + hc))
        elif c in named_port: reasons.append(("port_line", c + " named as a port binder by the target's live T3 line"))
    nl = [c for c in sorted(callers) if c not in ent]
    if nl: reasons.append(("not_landed", ",".join(nl[:4])))
    if census_line: reasons.append(("port_line", "target's live T3 census line: every binder binds a made-up scope / free function / other class"))
    need = []
    for ty in sorted(types_in(good)):
        if ty in hdr_types: continue
        if any(re.search(r"\b" + re.escape(ty) + r"\b", src_of(c)) for c in callers if c in ent): continue
        need.append(ty)
    if need: reasons.append(("header_type", " ".join(need[:4])))
    others = (sym_targets.get(good, set()) | self_sym.get(good, set())) - {t}
    if others: reasons.append(("census", "symbol also at " + ",".join(sorted(others)[:3])))
    if is_data(good): reasons.append(("data_target", "vftable / RTTI / data symbol: the binder TU's class model or global decides the spelling"))
    mu = sorted(set().union(*[set(madeup(w)) for w in wrong])) if wrong else []
    if mu: reasons.append(("binder_standin", "binder spelling names made-up scope / type " + " ".join(mu[:4])))
    if not wrong and not reasons: reasons.append(("no_binder", "no wrong-spelling caller in the table (self-only split)"))
    order = ["held", "not_landed", "data_target", "port_line", "binder_standin", "header_type", "census", "no_binder"]
    prim = min(reasons, key=lambda x: order.index(x[0]))[0] if reasons else "ready"
    hist[prim] += 1
    cls = r["klass"] or "(none)"
    rows.append((t, prim, cls, r["fix"], good, ",".join(sorted(callers)), len(callers),
                 "; ".join("%s:%s" % x for x in reasons)[:400]))
with open(out + "/T1_BLOCKERS.tsv", "w") as o:
    o.write("target\tblocker\tklass\tfix\tpdb_spelling\twrong_callers\tn_callers\tevidence\n")
    for x in rows: o.write("\t".join(map(str, x)) + "\n")
# scripted-ready, by class, in 50-row batches (rows = the caller functions to edit; a batch closes at 50 caller rows)
ready = [x for x in rows if x[1] == "ready"]
bycls = collections.defaultdict(list)
for x in ready: bycls[x[2]].append(x)
batches = []; cur = []; cur_rows = set(); bn = 1
for cls in sorted(bycls, key=lambda k: (-len(bycls[k]), k)):
    for x in bycls[cls]:
        cr = set(x[5].split(","))
        if cur and len(cur_rows | cr) > 50:
            batches.append((bn, cur)); bn += 1; cur = []; cur_rows = set()
        cur.append(x); cur_rows |= cr
if cur: batches.append((bn, cur))
with open(out + "/T1_READY.tsv", "w") as o:
    o.write("batch\ttarget\tklass\tfix\tpdb_spelling\twrong_callers\tn_callers\n")
    for bn, xs in batches:
        for x in xs: o.write("\t".join(map(str, [bn, x[0], x[2], x[3], x[4], x[5], x[6]])) + "\n")
print("T1", len(rows), dict(hist), "ready batches", len(batches),
      "caller rows in ready", len(set().union(*[set(x[5].split(",")) for x in ready])) if ready else 0)
