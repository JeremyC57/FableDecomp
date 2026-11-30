#!/usr/bin/env python3
"""NF498 item 4: triage every agree_unverified address.  usage: triage_unv.py <rec.json> <sdk_syms.tsv> <out.tsv>
For the address's one spelling, search (first hit wins, strongest first):
  pdb_letters   a PDB name (Ego_r / FableWin / Ego_d, all lines) with the same qualified name and parameter list, other access /
                virtual / static / const letters (identity-neutral, R496-4)
  pdb_cc        ... also another calling-convention letter
  pdb_classkey  ... equal once class / struct (V / U) markers are ignored
  pdb_wchar     ... equal once native wchar_t `_W` is read as `G` (R495-W: one flag wave, not per row)
  egod_raw      the exact spelling is an Ego_d line the tracker does not read (llvm-undname rejects it, or a std / stdext name)
  sdk_exact / sdk_letters   the GameCODA SDK libs ($S/sdk/gamecoda/.../Win32/*.lib) define it, exactly / under other letters
  anniv_class_agrees / anniv_class_differs   the address is a slot of an RTTI-less vftable the Anniversary RTTI names, and the spelled
                class equals / differs from it
  fse_name      the member name is an FSE script-API function name (name only: the manifest has no addresses)
  pdb_sig       a PDB name with the same qualified name and another signature (overload or revision difference: research)
  pdb_scope     the same function name in a PDB set under another class / namespace path ending in the same class (nesting)
  none          nothing
Evidence column: the matching name (one) and its set. Names only, no bytes."""
import sys, os, re, json, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); A = sys.argv; sys.argv = [A[0]]
from fam_base import R
rec = json.load(open(A[1]))
INST = set("ABEFIJMNQRUV"); STAT = set("CDKLST"); GLOB = set("YZ")
QUAL = re.compile(r"^(\?\??[^@]*@(?:[^@]*@)*?@)(.*)$")
def split(sym):
    """(qual, kind, cc, rest) for a function symbol; None for data / unparsable"""
    if not sym.startswith("?"): return None
    m = re.match(r"^(\?{1,2}(?:\$[^@]*@(?:[^@]*@)*?@|[^@?]*@|[0-9A-Z_][^@]*@)?(?:[^@]+@)*@)([A-Z])(.*)$", sym)
    if not m: return None
    q, a, rest = m.groups()
    if a in INST and len(rest) >= 2: return q, "m", rest[1], rest[2:]
    if (a in STAT or a in GLOB) and len(rest) >= 1: return q, "s", rest[0], rest[1:]
    return None
def ck(s): return re.sub(r"(?<=[A-Z0-9_@$])[VU](?=[A-Za-z_]\w*@)", "U", s)
def wk(s): return s.replace("_W", "G")      # native wchar_t (_W, the PDBs) v unsigned short (G, the lane's VC7.1 default): R495-W
idx = {k: {} for k in ("exact", "letters", "cc", "classkey", "wchar", "sig", "fname")}
def add(sym, src):
    idx["exact"].setdefault(sym, src)
    sp = split(sym)
    if not sp: return
    q, kind, cc, rest = sp
    idx["letters"].setdefault((q, cc, rest), (sym, src)); idx["cc"].setdefault((q, rest), (sym, src))
    idx["classkey"].setdefault((ck(q), ck(rest)), (sym, src)); idx["wchar"].setdefault((wk(ck(q)), wk(ck(rest))), (sym, src)); idx["sig"].setdefault(q, (sym, src))
    parts = q.strip("?").split("@"); parts = [p for p in parts if p]
    if len(parts) >= 2: idx["fname"].setdefault((parts[0], parts[1]), (sym, src))
for fn, tag in (("egor_pdb_names.tsv", "Ego_r"), ("fablewin_pdb_names.tsv", "FableWin")):
    for l in open(R + "/ghidra_out/" + fn, encoding="utf-8", errors="replace"):
        f = l.rstrip("\n").split("\t")
        if len(f) > 1: add(f[1], tag)
egod_raw = set()
for l in open(R + "/ghidra_out/egod_carved_names.tsv", encoding="utf-8", errors="replace"):
    if l.startswith("#"): continue
    f = l.rstrip("\n").split("\t")
    if not f[0]: continue
    tracked = len(f) > 2 and f[2] == "1" and "@std@@" not in f[0] and "@stdext@@" not in f[0]
    if not tracked: egod_raw.add(f[0])
    add(f[0], "Ego_d" if tracked else "Ego_d(raw)")
sdk = {}; sdkl = {}
for l in open(A[2]):
    s, lib = l.rstrip("\n").split("\t")
    sdk.setdefault(s, lib); sp = split(s)
    if sp: sdkl.setdefault((sp[0], sp[2], sp[3]), (s, lib)); sdkl.setdefault((sp[0], "*", sp[3]), (s, lib))
vc = set()
for fn in ("vendor_signatures.tsv",):
    for l in open(R + "/rebuild/oracles/" + fn, encoding="utf-8", errors="replace").read().splitlines()[1:]:
        f = l.split("\t")
        if len(f) > 4: vc |= set(re.findall(r"@(C[A-Za-z0-9_]+)@@", f[4]))
vcls = "|".join(sorted(vc))
# FSE manifest (refs/fse_api_manifest.json): 947 script-API functions, names and scopes only (the file carries no addresses)
fse = {}
for f_ in json.load(open(R + "/refs/fse_api_manifest.json"))["functions"]: fse.setdefault(f_["name"], f_.get("scope", ""))
# Anniversary RTTI class names for TLC's RTTI-less vftables (docs/re_reference/FABLE_ANNIVERSARY.md), by slot (tools/anniv_vt.py)
anv = collections.defaultdict(set)
_ap = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "work", "anniv_slots.tsv")
if os.path.exists(_ap):
    for l in open(_ap).read().splitlines()[1:]:
        f_ = l.split("\t"); anv[f_[0]].add((f_[3], f_[4]))
def cls_path(sym):
    m = re.match(r"^\?\??[^@]*@((?:[A-Za-z_]\w*@)+)@", sym)
    return "::".join(reversed([x for x in m.group(1).split("@") if x])) if m else ""
def member(sym):
    m = re.match(r"^\?([A-Za-z_]\w*)@", sym); return m.group(1) if m else ""
out = []; cnt = collections.Counter()
for t, r in sorted(rec.items()):
    if r["status"] != "agree_unverified": continue
    s = r["names"][0]; sp = split(s); b, ev = "none", ""
    if sp:
        q, kind, cc, rest = sp
        hit = idx["letters"].get((q, cc, rest))
        if hit and hit[0] != s: b, ev = "pdb_letters", "%s [%s]" % hit
        elif idx["cc"].get((q, rest)) and idx["cc"][(q, rest)][0] != s: b, ev = "pdb_cc", "%s [%s]" % idx["cc"][(q, rest)]
        elif idx["classkey"].get((ck(q), ck(rest))) and idx["classkey"][(ck(q), ck(rest))][0] != s:
            b, ev = "pdb_classkey", "%s [%s]" % idx["classkey"][(ck(q), ck(rest))]
        elif idx["wchar"].get((wk(ck(q)), wk(ck(rest)))) and idx["wchar"][(wk(ck(q)), wk(ck(rest)))][0] != s:
            b, ev = "pdb_wchar", "%s [%s]" % idx["wchar"][(wk(ck(q)), wk(ck(rest)))]
    if b == "none" and s in egod_raw: b, ev = "egod_raw", s + " [Ego_d line not read by the tracker]"
    if b == "none" and s in sdk: b, ev = "sdk_exact", "%s [%s]" % (s, sdk[s])
    if b == "none" and sp and (sdkl.get((sp[0], sp[2], sp[3])) or sdkl.get((sp[0], "*", sp[3]))):
        h = sdkl.get((sp[0], sp[2], sp[3])) or sdkl.get((sp[0], "*", sp[3])); b, ev = "sdk_letters", "%s [%s]" % h
    an = anv.get(t, set())
    if b == "none" and an:
        cp = cls_path(s); names = {c for c, _ in an}
        if cp and (cp in names or any(n.endswith("::" + cp) or cp.endswith("::" + n) for n in names)):
            b, ev = "anniv_class_agrees", "Anniversary RTTI class %s for this vftable slot [%s]" % (sorted(names)[0], sorted({x for _, x in an})[0])
        else:
            b, ev = "anniv_class_differs", "Anniversary RTTI class %s v spelled class %s [%s]" % (sorted(names)[0], cp or "-", sorted({x for _, x in an})[0])
    if b == "none" and member(s) in fse:
        b, ev = "fse_name", "FSE API function %s (scope %s; the manifest has no addresses, so a name match only)" % (member(s), fse[member(s)])
    if b == "none" and sp and idx["sig"].get(sp[0]): b, ev = "pdb_sig", "%s [%s]" % idx["sig"][sp[0]]
    if b == "none" and sp:
        parts = [p for p in sp[0].strip("?").split("@") if p]
        if len(parts) >= 2 and idx["fname"].get((parts[0], parts[1])):
            h = idx["fname"][(parts[0], parts[1])]
            if h[0].split("@@")[0] != sp[0].rstrip("@"): b, ev = "pdb_scope", "%s [%s]" % h
    if b == "none":
        a = int(t, 16)
        if 0x00C086C0 <= a < 0x00C89C10 or re.search(r"@PKC|^\?\??\w*@?PKC", s): b = "none:libpk_coda"
        elif re.search(r"_(?:0x)?[0-9a-fA-F]{6,7}(?![0-9a-fA-F])|[A-Z][0-9a-fA-F]{8}@|_[A-Z]@@|_[A-Z]$", s):
            b = "none:standin_missed"      # an address-suffix stand-in the tracker's STANDIN pattern does not catch (6-7 hex digits, C<8 hex>)
        elif re.match(r"^\?\??[0-9A-Z_]?C[A-Za-z0-9]+_[A-Za-z0-9_]+@@Y", s) or "_0x" in s or re.search(r"Deleting_?Destructor|scalar_deleting|Dest_val|Member[0-9A-F]{2,}", s):
            b = "none:flattened_or_madeup"
        elif vcls and re.search(r"@(%s)@@" % vcls, s): b = "none:vendor_class"
        else: b = "none:other"
    cnt[b] += 1
    an = anv.get(t, set())
    out.append((t, b, s, ev[:300], r.get("klass", ""), r["landed"], member(s) if member(s) in fse else "",
                ";".join(sorted(c for c, _ in an))[:120]))
with open(A[3], "w") as o:
    o.write("target\tbucket\tspelling\tevidence\tklass\tlanded\tfse_name\tanniversary_class\n")
    for x in out: o.write("\t".join(map(str, x)) + "\n")
print(len(out), dict(cnt.most_common()))
