#!/usr/bin/env python3
"""classify.py: partition every open address of the census NAMING_WORK.tsv (object truth, ec2e9c7464) into PLAN3 families.
Inputs: the census (read as data), idx/rows.tsv + idx/hdr_includers.tsv (index_includes.py), ghidra_out/labels_rtti_port*.tsv (the RTTI
name of rtti_conflict / rtti_identified addresses, as the tracker reads it).
Outputs: out/ADDR_FAMILY.tsv (one line per open address), out/GROUPS.tsv (family x group), out/FAMILY_COUNTS.tsv (measured columns of
FAMILIES.tsv), out/COMPONENTS.tsv (binder-row components of the respell families).  Everything here is MEASURED."""
import collections, json, os, re, sys
import nwlib
C = collections.Counter
d = nwlib.load()
rows = {l.split("\t")[0]: l.rstrip("\n").split("\t") for l in open("idx/rows.tsv")}
hdr = {}
for l in open("idx/hdr_includers.tsv").read().splitlines()[1:]:
    h, a, b = l.split("\t"); hdr[h] = (int(a), int(b))
# RTTI names: the tracker's own source (ghidra_out/labels_rtti_port.tsv member slots, labels_rtti_port_dtors.tsv deleting destructors; first wins)
rec = {}
for fn in ("labels_rtti_port.tsv", "labels_rtti_port_dtors.tsv"):
    for l in open(os.path.join(nwlib.ROOT, "ghidra_out", fn), encoding="utf-8", errors="replace"):
        r = l.rstrip("\r\n").split("\t")
        if len(r) > 1: rec.setdefault(r[0].lower(), {"rtti": r[1]})
# vptr-storing rows per class: the landed rows that bind ??_7<Class>@@6B@ (thin-row candidates for a deleting destructor of that class)
vptr_rows = collections.defaultdict(set)
for a_, e_ in d.items():
    for s_ in e_["sp"]:
        m_ = re.match(r"^\?\?_7(.+?)@@6B@$", s_["s"])
        if m_: vptr_rows[m_.group(1)] |= {b for b in s_["b"] if b != "self"}
def dtor_class(rn):
    m_ = re.match(r"^\?\?_[GE](.+?)@@[QU]AEPAXI@Z$", rn); return m_.group(1) if m_ else ""
sym2a = collections.defaultdict(set); selfof = {}
for a, e in d.items():
    for s in e["sp"]:
        sym2a[s["s"]].add(a)
        if "self" in s["b"]: selfof[a] = s["s"]
ACCESS = re.compile(r"^(\?[^@]+@[^?]*?@@)([A-Z])([A-E]?)(.*)$")
def access_only(a, b):
    ma, mb = ACCESS.match(a), ACCESS.match(b)
    return bool(ma and mb and ma.group(1) == mb.group(1) and ma.group(4) == mb.group(4) and (ma.group(2), ma.group(3)) != (mb.group(2), mb.group(3)))
def head(s):
    m = re.match(r"^(\?\??.*?@@)", s); return m.group(1) if m else s
def cls(c): return "pdb" if c.startswith("pdb") else c
def diffkind(P, X, xc):
    if xc == "compiler_std": return "std"
    if access_only(X, P): return "access"
    if head(X) == head(P): return "signature"
    if xc == "placeholder": return "alias"
    fp, fx, sp, sx = nwlib.fname(P), nwlib.fname(X), nwlib.scope(P), nwlib.scope(X)
    if fp == fx and sp != sx: return "classmove"
    return "other"
KORDER = ["std", "other", "classmove", "alias", "signature", "access"]
E_THUNK = re.compile(r"^_\$E\d+$")
def is_vft(s): return s.startswith("??_7") or "vftable" in s.lower() or "vtbl" in s.lower() or "Vtable" in s
def is_data(s): return (not s.startswith("??")) and bool(re.search(r"^\?[^@]+@(?:[^@]+@)*@[0-9]", s))
DELD = re.compile(r"deleting_destructor|DeletingDestructor|VecDel|ScalarDel|^\?\?_[GE]", re.I)
CPTR = re.compile(r"AutoTinyCountedHandle|CIVCP|CCountedPointer|CIntelligentPointer|CCPtr|CIVCountedPointer|CountedHandle")
def cheader(scope):
    """the shared header of a class scope, if one exists (engine/<Class>.h, with or without the namespace prefix)"""
    if not scope or scope.endswith("<>"):
        scope = scope[:-2] if scope else scope
    for c in (scope.replace("::", "_"), scope.split("::")[-1]):
        for pre in ("engine/", "libpk/", "stlport/", ""):
            h = "%s%s.h" % (pre, c)
            if h in hdr: return h
    return ""
def placeholder_shape(s):
    if not s.startswith("?"): return "cname"
    sc = nwlib.scope(s)
    if sc in ("T", "S") or sc.endswith("::T"): return "class_T"
    if "Unproven" in s: return "class_placeholder"
    if "std@@" in s: return "std_shaped"
    if sc == "": return "free_fn"
    if re.search(r"_[0-9a-fA-F]{6,8}", sc) or re.search(r"[0-9a-f]{6,8}$", sc): return "class_placeholder"
    return "named_class"
out = []
def emit(a, e, fam, group, kind, side, touch, tgt="", flags=""):
    out.append(dict(a=a, st=e["status"], fam=fam, group=group, kind=kind, side=side, touch=sorted(touch), tgt=tgt, flags=flags, nsp=len(e["sp"]), region=nwlib.region(a)))
def binders(e, a, pred):
    t = set()
    for s in e["sp"]:
        if pred(s):
            for b in s["b"]: t.add(a if b == "self" else b)
    return t
for a, e in d.items():
    st = e["status"]; sp = e["sp"]; reg = nwlib.region(a)
    names = [s["s"] for s in sp]
    hasself = a in selfof
    thin = bool(rows.get(a, ["", "", "", ""])[3])
    fl = []
    if thin: fl.append("thin_row")
    if st == "rtti_conflict":
        rn = rec.get(a, {}).get("rtti", ""); s = names[0]
        k = "deldtor" if rn[:4] in ("??_G", "??_E") else "member"
        k += "_classdiff" if nwlib.scope(rn) != nwlib.scope(s) else "_letters"
        vr = sorted(vptr_rows.get(dtor_class(rn), ()))
        emit(a, e, "A1_rtti_conflict", nwlib.scope(rn) or "?", k, "self", {a}, rn, ("vptr_rows:" + "/".join(vr[:4])) if vr else "no_vptr_row")
    elif st == "split_pdb_multi":
        emit(a, e, "A2_pdb_multi", nwlib.scope(names[0]) or "(global)", "identity", "self" if hasself else "no_row", binders(e, a, lambda s: True))
    elif st == "split_fixable":
        PP = [s for s in sp if s["c"].startswith("pdb")]
        if not PP or len(sp) < 2:
            emit(a, e, "B9_fixable_odd", nwlib.scope(names[0]), "odd", "-", binders(e, a, lambda s: True)); continue
        P = PP[0]; ks = {diffkind(P["s"], s["s"], s["c"]) for s in sp if s is not P}
        worst = [k for k in KORDER if k in ks][0]
        side = "P_self" if "self" in P["b"] else ("X_self" if hasself else "no_row")
        touch = binders(e, a, lambda s: s is not P)
        # screens: X is the self of another address (wrong-callee candidate); P is spelled at another address (duplicate identity)
        if any(any(selfof.get(o) == s["s"] for o in sym2a[s["s"]] if o != a) for s in sp if s is not P): fl.append("X_is_self_elsewhere")
        if len(sym2a[P["s"]]) > 1: fl.append("P_at_%d_addresses" % len(sym2a[P["s"]]))
        if any(s["t"] == "y" and s["n"] == 0 and "self" not in s["b"] for s in sp): fl.append("table_only_spelling")
        grp = nwlib.scope(P["s"]) or "(global)"
        if side == "no_row":
            fam = "B7_fixable_vft_data"; worst = ("vft_" if is_vft(P["s"]) else "data_") + worst
        elif worst == "std": fam = "B8_fixable_std"
        elif worst == "access": fam = "B1_fixable_access"
        elif side == "P_self": fam = {"signature": "B2_binder_signature", "alias": "B3_binder_alias", "classmove": "B4_binder_classmove", "other": "B5_binder_other"}[worst]
        else: fam = {"signature": "B6a_self_signature", "alias": "B6b_self_alias", "classmove": "B6c_self_classmove", "other": "B6d_self_other"}[worst]
        emit(a, e, fam, grp, worst, side, touch, P["s"], ",".join(fl))
    elif st == "split_unknown":
        cl = [cls(s["c"]) for s in sp]
        touch_all = binders(e, a, lambda s: True)
        big = max(sp, key=lambda s: (s["n"] + ("self" in s["b"]), s["c"] != "placeholder"))
        minor = binders(e, a, lambda s: s is not big)
        if any(s["t"] == "y" and s["n"] == 0 and "self" not in s["b"] for s in sp): fl.append("table_only_spelling")
        hint = any(s["hint"] for s in sp)
        if hint: fl.append("pdb_scope_hint")
        best = next((s for s in sp if cls(s["c"]) == "descriptive"), None) or next((s for s in sp if cls(s["c"]) == "compiler_std"), None) or next((s for s in sp if cls(s["c"]) == "unverified"), sp[0])
        grp = nwlib.scope(best["s"]) or "(global)"
        if any(E_THUNK.match(n) for n in names): fam, k = "C1_unknown_einit", "einit"
        elif all(n.startswith("??_7") for n in names) or (reg == "data" and any(n.startswith("??_7") for n in names)): fam, k = "C2_unknown_vftable", "vft"
        elif reg == "data" or any(is_data(n) for n in names): fam, k = "C3_unknown_data", "data"
        elif "descriptive" in cl: fam, k = "C4_unknown_onto_descriptive", "respell_onto_registered"; minor = binders(e, a, lambda s: cls(s["c"]) != "descriptive")
        elif all(c == "compiler_std" for c in cl):
            x = sorted(names); lettersonly = len({re.sub(r"@@[A-Z][A-E]?", "@@", re.sub(r"[UV](?=[\?A-Za-z_])", "U", n)) for n in x}) == 1
            fam, k = "C5_unknown_std_only", ("std_key_letters" if lettersonly else "std_variants")
        elif "compiler_std" in cl: fam, k = "C6_unknown_std_mixed", "onto_stlport"; minor = binders(e, a, lambda s: cls(s["c"]) != "compiler_std")
        elif reg == "libpk": fam, k = "C8_unknown_libpk", "class_first"
        elif reg in ("audio_sdk",): fam, k = "C9_unknown_audio_sdk", "class_first"
        elif hint: fam, k = "C7_unknown_pdb_hint", "prove_hint"
        elif all(c == "placeholder" for c in cl): fam, k = "C11_unknown_placeholders", "research"
        else: fam, k = "C10_unknown_unverified", "research"
        emit(a, e, fam, grp, k, "self" if hasself else "no_row", minor, best["s"], ",".join(fl))
    elif st == "standin":
        s = names[0]; n_shared = len(sym2a[s]); touch = binders(e, a, lambda s: True)
        if sp[0]["hint"]: fl.append("pdb_scope_hint")
        grp = nwlib.scope(s) or "(global)"
        if E_THUNK.match(s): fam, k, grp = "D1_standin_einit", "einit", s
        elif s.startswith("??_7") or (reg == "data" and is_vft(s)): fam, k = "D2_standin_vftable", "vft"
        elif reg == "data" or is_data(s): fam, k = "D3_standin_data", "data"
        elif n_shared > 1 and DELD.search(s): fam, k, grp = "D4_shared_deleting_dtor", "shared_spelling", s
        elif n_shared > 1 and CPTR.search(s): fam, k, grp = "D5_shared_counted_pointer", "shared_spelling", s
        elif n_shared > 1: fam, k, grp = "D6_shared_other", "shared_spelling", s
        elif placeholder_shape(s) == "std_shaped": fam, k = "D7_standin_std_shaped", "stl_instance"
        elif reg == "libpk": fam, k = "D8_standin_libpk", "class_first"
        elif reg == "audio_sdk": fam, k = "D9_standin_audio_sdk", "class_first"
        elif reg == "crt": fam, k = "D10_standin_crt", "libsig"
        elif reg in ("scripts", "game_hi"): fam, k = "D11_standin_scripts_einit_area", "class_first"
        else:
            ps = placeholder_shape(s)
            if grp.endswith("<>") or grp.endswith("<>()"): fam, k = "D5b_template_placeholder_arg", "identify_template_argument"
            else: fam, k = ("D12_standin_game_class_placeholder", "class_first") if ps in ("class_placeholder", "class_T") else ("D13_standin_game_named_scope", "member_guess")
        if n_shared > 1: fl.append("shared_%d" % n_shared)
        emit(a, e, fam, grp, k, "self" if hasself else "no_row", touch, s, ",".join(fl))
    elif st == "rtti_identified":
        rn = rec.get(a, {}).get("rtti", ""); s = names[0]
        if rn[:4] in ("??_G", "??_E"): fam, k = "E1_rtti_emit_deleting_dtor", "deldtor"
        elif nwlib.scope(rn) == nwlib.scope(s) and nwlib.fname(rn) == nwlib.fname(s): fam, k = "E2_rtti_emit_letters", "letters_virtual"
        else: fam, k = "E3_rtti_emit_member", "member_onto_class"
        if k == "deldtor":
            vr = sorted(vptr_rows.get(dtor_class(rn), ())); fl.append(("vptr_rows:" + "/".join(vr[:4])) if vr else "no_vptr_row")
        emit(a, e, fam, nwlib.scope(rn) or "?", k, "self", binders(e, a, lambda s: True), rn, ",".join(fl))
    elif st == "agree_unverified" and sp[0]["hint"]:
        emit(a, e, "F1_unverified_pdb_hint", nwlib.scope(names[0]) or "(global)", "prove_hint", "self" if hasself else "no_row", binders(e, a, lambda s: True), names[0], "pdb_scope_hint")
os.makedirs("out", exist_ok=True)
# ---- partition assertion
by = C(o["st"] for o in out)
exp = C(e["status"] for e in d.values())
for st in nwlib.OPEN + ("rtti_identified",): assert by[st] == exp[st], (st, by[st], exp[st])
assert len({o["a"] for o in out}) == len(out)
print("partition ok:", {k: by[k] for k in by})
with open("out/ADDR_FAMILY.tsv", "w") as o:
    o.write("address\tstatus\tfamily\tgroup\tkind\tside\tn_spellings\tregion\tn_rows_touched\trows_touched\ttarget_or_best\tflags\n")
    for x in out: o.write("\t".join([x["a"], x["st"], x["fam"], x["group"], x["kind"], x["side"], str(x["nsp"]), x["region"], str(len(x["touch"])), ",".join(x["touch"][:60]), x["tgt"], x["flags"]]) + "\n")
fam = collections.defaultdict(list)
for x in out: fam[x["fam"]].append(x)
with open("out/FAMILY_COUNTS.tsv", "w") as o, open("out/GROUPS.tsv", "w") as g:
    o.write("family\taddresses\tby_status\tkinds\tbinder_rows\tgroups\tgroups_with_header\thdr_addresses\trows_including_hdr\tmax_hdr_includers\ttop_headers\tthin_rows\tflag_counts\n")
    g.write("family\tgroup\taddresses\tbinder_rows\theader\thdr_transitive_includers\n")
    for f in sorted(fam):
        xs = fam[f]; rws = set(); gr = collections.defaultdict(list)
        for x in xs: rws |= set(x["touch"]); gr[x["group"]].append(x)
        gh = {k: cheader(k) for k in gr}
        hdra = sum(len(v) for k, v in gr.items() if gh[k])
        inc = 0
        for k, v in gr.items():
            if not gh[k]: continue
            for x in v: inc += sum(1 for r in x["touch"] if r in rows and gh[k] in rows[r][2].split(","))
        hs = sorted(((hdr[h][1], h) for h in set(gh.values()) if h), reverse=True)
        fc = C(t.split("_at_")[0] if t.startswith("P_at") else t.split(":")[0] if t.startswith("vptr_rows") else re.sub(r"_\d+$", "", t) for x in xs for t in x["flags"].split(",") if t)
        o.write("\t".join([f, str(len(xs)), " ".join("%s:%d" % kv for kv in C(x["st"] for x in xs).most_common()), " ".join("%s:%d" % kv for kv in C(x["kind"] for x in xs).most_common(6)),
                           str(len(rws)), str(len(gr)), str(sum(1 for k in gr if gh[k])), str(hdra), str(inc), str(hs[0][0] if hs else 0), " ".join("%s(%d)" % (h, n) for n, h in hs[:3]),
                           str(sum(1 for x in xs if "thin_row" in x["flags"])), " ".join("%s:%d" % kv for kv in fc.most_common(6))]) + "\n")
        for k, v in sorted(gr.items(), key=lambda kv: -len(kv[1])):
            r2 = set(); [r2.update(x["touch"]) for x in v]
            g.write("%s\t%s\t%d\t%d\t%s\t%s\n" % (f, k, len(v), len(r2), gh[k], hdr[gh[k]][1] if gh[k] else ""))
# ---- components over (address, binder row) for the in-place respell families: which kits can be prepared independently
RESP = [x for x in out if x["fam"][0] in "BC" and x["fam"] not in ("C1_unknown_einit",)]
par = {}
def find(x):
    while par.setdefault(x, x) != x: par[x] = par[par[x]]; x = par[x]
    return x
for x in RESP:
    for r in x["touch"]: par[find("r" + r)] = find("a" + x["a"])
comp = collections.defaultdict(lambda: [0, set()])
for x in RESP:
    c = comp[find("a" + x["a"])]; c[0] += 1; c[1] |= set(x["touch"])
sz = sorted(((c[0], len(c[1])) for c in comp.values()), reverse=True)
with open("out/COMPONENTS.tsv", "w") as o:
    o.write("addresses\tbinder_rows\n"); [o.write("%d\t%d\n" % s) for s in sz]
print("respell components:", len(sz), "largest (addresses, rows):", sz[:5], "singletons:", sum(1 for s in sz if s[0] == 1))
