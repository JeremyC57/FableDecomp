#!/usr/bin/env python3
"""kits.py: from out/ADDR_FAMILY.tsv build (1) the row-sweep kits (kits/Sxx.tsv), (2) the first hand / generator kits (kits/Kxx.tsv),
(3) FAMILIES.tsv (measured counts from out/FAMILY_COUNTS.tsv joined with the plan's metadata), (4) out/KIT_QUEUE.tsv.
Counts are measured; yields, kit and landing counts are ESTIMATES (the model is printed in out/MODEL.txt)."""
import collections, math, os, re
import nwlib
C = collections.Counter
A = [dict(zip("address status family group kind side nsp region nrows rows target flags".split(), l.rstrip("\n").split("\t"))) for l in open("out/ADDR_FAMILY.tsv")][1:]
for x in A: x["rows"] = [r for r in x["rows"].split(",") if r]
os.makedirs("kits", exist_ok=True)
FLOOR, PER_ROW = 6.0, 4.2 / 60          # landfit.py: minutes = 6.03 + 0.070 * rows
def land_min(rows): return FLOOR + PER_ROW * rows
# ---------------- sweep set: scripted in-place respell, proof = objeq_rename per owner row
SWEEP = {"B2_binder_signature", "B3_binder_alias", "B4_binder_classmove", "B5_binder_other", "B6a_self_signature",
         "B6b_self_alias", "B6c_self_classmove", "B6d_self_other", "B7_fixable_vft_data", "B9_fixable_odd", "C4_unknown_onto_descriptive", "E2_rtti_emit_letters"}
def identity_flag(x): return "X_is_self_elsewhere" in x["flags"] or "P_at_" in x["flags"]
sw = [x for x in A if (x["family"] in SWEEP or (x["family"] == "C5_unknown_std_only" and x["kind"] == "std_key_letters")) and not identity_flag(x) and x["rows"] and int(x["nrows"]) <= 60]
idq = [x for x in A if (x["family"] in SWEEP) and identity_flag(x)]
big = [x for x in A if (x["family"] in SWEEP) and not identity_flag(x) and int(x["nrows"]) > 60]
GH = {(l.split("\t")[0], l.split("\t")[1]): l.split("\t")[4] for l in open("out/GROUPS.tsv").read().splitlines()[1:]}
def route(x):
    """header_test_first: the PDB class has a shared header and the edit would (re)name a row-local class or member onto it, so the row must first be tried
    on the header (CLAUDE.md shared-header rule; n13 was held for adding local models). respell_existing_model: letters / signature of a model the row
    already has, or no shared header exists for the class."""
    h = GH.get((x["family"], x["group"]), "")
    return "header_test_first" if h and x["kind"].split("_")[-1] in ("alias", "classmove", "other") else "respell_existing_model"
for x in A: x["route"] = route(x)
rowset = sorted({r for x in sw for r in x["rows"]})
# cut that halves the rows (agent N1 below, N2 at or above)
CUT = rowset[len(rowset) // 2][:4] + "0000"
KIT_ROWS = 60
def pack(rs):
    kits = []; cur = []; d0 = None
    bydir = collections.OrderedDict()
    for r in rs: bydir.setdefault(r[:4], []).append(r)
    for dname, v in bydir.items():
        if cur and len(cur) + len(v) > KIT_ROWS * 1.2: kits.append(cur); cur = []
        cur += v
        while len(cur) > KIT_ROWS * 1.2: kits.append(cur[:KIT_ROWS]); cur = cur[KIT_ROWS:]
    if cur: kits.append(cur)
    return kits
lo = pack([r for r in rowset if r < CUT]); hi = pack([r for r in rowset if r >= CUT])
kitof = {}
sweeps = []
for agent, ks in (("N1", lo), ("N2", hi)):
    for i, k in enumerate(ks):
        kid = "S%s_%02d" % (agent[1], i + 1); sweeps.append((kid, agent, k))
        for r in k: kitof[r] = kid
closes = collections.defaultdict(list); strad = []
for x in sw:
    ks = sorted({kitof[r] for r in x["rows"]})
    if len(ks) == 1: closes[ks[0]].append(x)
    else: strad.append((x, ks))
with open("out/SWEEP_KITS.tsv", "w") as o:
    o.write("kit\tagent\trow_from\trow_to\trows\taddresses_wholly_inside\theader_test_first\tby_family\test_landing_min\n")
    for kid, agent, k in sweeps:
        xs = closes[kid]
        o.write("%s\t%s\t%s\t%s\t%d\t%d\t%d\t%s\t%.1f\n" % (kid, agent, k[0], k[-1], len(k), len(xs), sum(1 for x in xs if x["route"] == "header_test_first"), " ".join("%s:%d" % (f.split("_")[0], n) for f, n in sorted(C(x["family"] for x in xs).items())), land_min(len(k))))
        with open("kits/%s.tsv" % kid, "w") as f:
            f.write("# sweep kit %s (%s): owner rows %s..%s; every line = one (owner row, target, wrong spelling class) to respell; an address closes when all its lines pass\n" % (kid, agent, k[0], k[-1]))
            f.write("address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n")
            for x in sorted(xs, key=lambda x: x["address"]): f.write("\t".join([x["address"], x["family"], x["kind"], x["side"], x["route"], x["target"], ",".join(x["rows"]), x["flags"]]) + "\n")
with open("kits/S_straddle.tsv", "w") as f:
    f.write("# addresses whose owner rows fall in more than one sweep kit: each row is edited in its own kit; the address closes (table line deleted, EXPECTED_MOVES) in the LAST kit listed\n")
    f.write("address\tfamily\tkits\towner_rows\n")
    for x, ks in strad: f.write("%s\t%s\t%s\t%s\n" % (x["address"], x["family"], ",".join(ks), ",".join(x["rows"])))
with open("kits/I_identity_screen.tsv", "w") as f:
    f.write("# respell-family addresses that need the callee-identity screen before any edit (X is the landed self of another address, or the PDB spelling is bound at 2+ addresses)\n")
    f.write("address\tfamily\tkind\tside\ttarget_spelling\towner_rows\tflags\n")
    for x in sorted(idq, key=lambda x: (x["group"], x["address"])): f.write("\t".join([x["address"], x["family"], x["kind"], x["side"], x["target"], ",".join(x["rows"]), x["flags"]]) + "\n")
with open("kits/H_hub_targets.tsv", "w") as f:
    f.write("# respell-family addresses with more than 60 owner rows (hub callees): one kit each or a few together, after the sweeps\n")
    f.write("address\tfamily\tkind\tn_owner_rows\ttarget_spelling\n")
    for x in sorted(big, key=lambda x: -int(x["nrows"])): f.write("\t".join([x["address"], x["family"], x["kind"], x["nrows"], x["target"]]) + "\n")
# ---------------- concrete early kits
def dump(kid, title, xs, extra=""):
    rs = {r for x in xs for r in x["rows"]}
    with open("kits/%s.tsv" % kid, "w") as f:
        f.write("# %s: %s (%d addresses, %d owner rows)%s\n" % (kid, title, len(xs), len(rs), extra))
        f.write("address\tstatus\tfamily\tgroup\tkind\tside\ttarget_or_best\towner_rows\tflags\n")
        for x in sorted(xs, key=lambda x: (x["group"], x["address"])): f.write("\t".join([x["address"], x["status"], x["family"], x["group"], x["kind"], x["side"], x["target"], ",".join(x["rows"]), x["flags"]]) + "\n")
    return len(xs), len(rs)
Q = []
def add(kid, agent, family, fixkind, n, rows, moves, cost, dep, note): Q.append((kid, agent, family, fixkind, n, rows, moves, cost, "%.1f" % land_min(rows), dep, note))
# K01: table truth from the census (TRACKER_DIFF + NEVER_RECORDED)
td = [l.rstrip("\n").split("\t") for l in open(os.path.join(nwlib.CENSUS, "TRACKER_DIFF.tsv"))][1:]
gain = {("split_unknown", "agree_std"), ("split_fixable", "agree_pdb"), ("split_unknown", "agree_unverified"), ("split_pdb_multi", "agree_pdb"), ("split_fixable", "agree_std"), ("standin", "agree_std"), ("split_unknown", "agree_descriptive")}
with open("kits/K01.tsv", "w") as f:
    f.write("# K01 table truth: every census TRACKER_DIFF address (tracker status on HEAD v object truth). `closes` = the tracker is open only through a table / self line no landed object binds\n")
    f.write("address\ttracker_status\tobject_status\tcloses\n")
    for r in td: f.write("%s\t%s\t%s\t%s\n" % (r[0], r[1], r[2], "y" if (r[1], r[2]) in gain else ""))
nclose = sum(1 for r in td if (r[1], r[2]) in gain)
add("K01", "coord", "T0_table_truth", "table-only", len(td), 0, "%d addresses close (stale lines); %d open addresses become visible; 37 clean never-recorded pairs added" % (nclose, sum(1 for r in td if r[1].startswith("agree") and r[2].startswith("split"))), "S", "-", "census TRACKER_DIFF.tsv + NEVER_RECORDED.tsv; vftable-emitter check before any delete")
a1 = [x for x in A if x["family"] == "A1_rtti_conflict"]
cand = [x for x in a1 if "vptr_rows" in x["flags"]]; nov = [x for x in a1 if "vptr_rows" not in x["flags"]]
n, r = dump("K02", "rtti_conflict with a landed vptr-storing row of the RTTI class (flags column): thin-row candidates. A candidate is a thin row only if that unit emits the destructor as a pick-any COMDAT equal to retail; else it joins K02b", cand)
dump("K02b", "rtti_conflict with no landed vptr-storing row of the RTTI class: the class goes in a shared header (plus K02's failed candidates)", nov)
add("K02", "N1", "A1_rtti_conflict", "thin row (Option S) of the vptr-storing unit; no row-local subclass", n, r, "up to %d rtti_conflict -> agree_pdb (3 proven by n13: 0x00A3A360, 0x00A63320, 0x00B43B30)" % n, "M", "n13 decision", "n13 held: 67 of 75 are the generated `return new <Base>` shape (naming agent); 73 are deleting destructors (measured)")
add("K02b", "N1", "A1_rtti_conflict", "binder port onto a shared subclass header (header round)", len(nov), len(nov), "%d plus K02's failed candidates -> agree_pdb" % len(nov), "M", "K02; header rounds", "subclass declared in engine/<Sub>.h with its real vftable (retail slot count from rtti-vtables.tsv); vtgate2 must read the full table")
codex = ["00726610", "004b73a0", "00429160", "004f9cfc", "00c10940", "01237f1c", "01253f18", "0124f2f4", "00a4ef90"]
with open("kits/K03.tsv", "w") as f:
    f.write("# K03 Codex Q5 identity lines not yet landed (n08 took 0x00900720 / 0x0063A390, n12 0x012A803C, n10 the 0x006D7550 duplicate self). Each claim is re-proved from the exe.\naddress\n" + "".join(a + "\n" for a in codex))
add("K03", "N2", "A0_codex_q5", "identity (hand)", 9, 12, "about 7 addresses (split / wrong witness -> agree)", "M", "-", "IDENTITY.tsv lines 00726610 004b73a0 00429160 004f9cfc/00c10940 01237f1c 01253f18/0124f2f4 00a4ef90")
a2 = [x for x in A if x["family"] == "A2_pdb_multi"]
g1 = [x for x in a2 if x["group"] in ("CArray<>",)]; g2 = [x for x in a2 if x["group"] in ("CCountedPointer<>", "vector<>", "pair<>")]; g3 = [x for x in a2 if x not in g1 and x not in g2]
for kid, t, xs in (("K04", "split_pdb_multi, CArray<> instances", g1), ("K05", "split_pdb_multi, CCountedPointer<> / vector<> / pair<>", g2), ("K06", "split_pdb_multi, the rest", g3)):
    n, r = dump(kid, t, xs)
    add(kid, "N2", "A2_pdb_multi", "identity ruling, then respell", n, min(r, 60), "%d split_pdb_multi -> agree_pdb or split_fixable" % n, "L", "-", "one name per address by order / RTTI / caller types; the displaced name gets a NAME_FIXES line")
b1 = [x for x in A if x["family"] == "B1_fixable_access"]
n, r = dump("K07", "access leftovers (virtual / non-member / header-declared), with n06/TARGETS.tsv `left`", b1)
add("K07", "N1", "B1_fixable_access", "in-place respell (hand)", n, r, "about 20 of 35 split_fixable -> agree_pdb", "M", "-", "n06 left 22: 9 virtual, 8 non-member, 2 same-TU copy, 3 header-declared")
for kid, agent, k in sweeps:
    xs = closes[kid]
    add(kid, agent, "sweep", "row-range respell (agent edit, objeq / 7d proof)", len(xs), len(k), "est. %d to %d of %d addresses close on the first pass" % (round(len(xs) * 0.3), round(len(xs) * 0.6), len(xs)), "M", "tools G1 G2", "owner rows %s..%s" % (k[0], k[-1]))
with open("out/KIT_QUEUE.tsv", "w") as o:
    o.write("kit\tagent\tfamily\tfix_kind\taddresses\towner_rows\texpected_moves\tcost\test_landing_min\tdepends_on\tnote\n")
    for q in Q: o.write("\t".join(str(v) for v in q) + "\n")
# ---------------- FAMILIES.tsv
M = {}  # id: (fix_kind, evidence, cost, depends_on, order, kit_size_addresses, yield_est, screens, expected_move)
def m(i, *v): M[i] = v
m("A1_rtti_conflict", "thin row (Option S) where a landed unit emits the subclass destructor; else binder port onto a shared subclass header", "RTTI slot owner + PDB name", "M", "n13 decision", 2, 25, 0.8, "definer census (which landed unit emits ??_G<Sub>); vtgate2 full slot count; no row-local subclass model", "rtti_conflict -> agree_pdb")
m("A2_pdb_multi", "identity ruling, then in-place respell", "2+ PDB names; order, RTTI, caller types", "L", "-", 3, 16, 0.7, "callee identity (required); neighbour order v PDB order", "split_pdb_multi -> agree_pdb")
m("B1_fixable_access", "in-place respell (hand); 9 virtual ones are binder ports", "PDB self", "M", "-", 4, 35, 0.6, "objeq; friend / access rule (owner decision n08 F1)", "split_fixable -> agree_pdb")
for i, k_ in (("B2_binder_signature", "in-place respell of the binder's declaration (sweep)"), ("B3_binder_alias", "in-place respell: local stand-in class renamed (sweep)"), ("B4_binder_classmove", "in-place respell: member moved to its PDB class in the local model (sweep)")):
    m(i, k_, "PDB self (address settled)", "M", "G1 G2", 5, 0, 0.45, "header-test screen, then objeq_rename", "split_fixable -> agree_pdb")
m("B5_binder_other", "in-place respell of a mislabelled callee (sweep); flagged lines to the identity screen", "PDB self (address settled)", "M", "G1 G2", 5, 0, 0.45, "callee identity for flagged lines; objeq_rename", "split_fixable -> agree_pdb")
for i, k_ in (("B6a_self_signature", "self respell in place (sweep)"), ("B6b_self_alias", "self respell: stand-in class renamed (sweep; 7d when the model changes)"), ("B6c_self_classmove", "owner/class rename of the self (sweep; 7d)"), ("B6d_self_other", "self rename (sweep); 151 flagged lines to the identity screen")):
    m(i, k_, "PDB name bound by the callers", "M", "G1 G2", 5, 0, 0.45, "callee identity (is the callers' name this body?); objeq_rename / COMDAT 7d; LNK2005 census of the new name", "split_fixable -> agree_pdb")
m("B7_fixable_vft_data", "emitter respell (vftable / datum has no row; every referencing row is edited)", "PDB + RTTI for ??_7; PDB for data", "M", "G1 G2", 5, 0, 0.5, "GOTCHAS 586 (??_7 of stand-in classes); vtgate2; multi-inheritance `6B<base>@` spelling from RTTI", "split_fixable -> agree_pdb")
m("B8_fixable_std", "STLport unification: decide PDB (Lionhead template) v STLport spelling, then respell", "PDB v vendor STLport 4.6.2", "M", "G3", 9, 60, 0.6, "GOTCHAS 586 / 630 std screen; element types from two call sites", "split_fixable -> agree_pdb or agree_std")
m("B9_fixable_odd", "hand", "PDB / descriptive target", "M", "-", 5, 4, 0.5, "read each", "split_fixable -> agree")
m("C1_unknown_einit", "table / datum naming (`_$E` closes through its datum)", "PDB `dynamic initializer for 'X'` order (Ego_r 714, FableWin 2,187)", "M", "D1 method", 7, 100, 0.5, "CRT$XCU table order v PDB order; one datum one name", "split_unknown -> agree_std")
m("C2_unknown_vftable", "class-first: name the class, respell every emitter", "RTTI where present; else base / strings / style", "L", "class kits", 12, 30, 0.6, "GOTCHAS 586; vtgate2", "split_unknown -> agree_std / agree_descriptive")
m("C3_unknown_data", "datum named with the family that owns it", "PDB data names by use; style", "L", "owner class kit", 13, 40, 0.5, "one address one name; initialiser row", "split_unknown -> agree_pdb / agree_descriptive")
m("C4_unknown_onto_descriptive", "in-place respell onto the registered descriptive name (sweep)", "descriptive_names.tsv line", "S", "G1 G2", 5, 0, 0.6, "objeq_rename", "split_unknown -> agree_descriptive")
m("C5_unknown_std_only", "STLport unification: 131 key-letter cases in the sweep; 531 variant cases by template", "vendor STLport 4.6.2 + caller element types", "S/M", "G3", 9, 60, 0.6, "std screen 586 / 630; callee identity (which instance)", "split_unknown -> agree_std")
m("C6_unknown_std_mixed", "STLport unification: non-std binders respelt / ported onto the STLport spelling", "vendor STLport 4.6.2 + caller element types", "M", "G3", 9, 60, 0.5, "std screen 586 / 630; callee identity (Clone screen found 6 of 427 wrong); header-test screen against stlport/fable_containers.h", "split_unknown -> agree_std")
m("C7_unknown_pdb_hint", "research (prove the same-scope PDB hint), then respell", "PDB hint + a second source", "M", "-", 10, 40, 0.5, "second source per address (slot, ret N, string)", "split_unknown -> agree_pdb")
m("C8_unknown_libpk", "SDK / libpk class-first family", "PKC* assert strings, GameCODA SDK, style", "L", "D8 (same class kits)", 11, 30, 0.7, "class before member; descriptive line", "split_unknown -> agree_descriptive")
m("C9_unknown_audio_sdk", "SDK class-first family", "GameCODA 2.10 CODAApi.lib, DXUT / DirectShow / EAX SDK", "L", "D9 (same class kits)", 11, 30, 0.7, "class before member; descriptive line one-source:<sdk>", "split_unknown -> agree_descriptive")
m("C10_unknown_unverified", "research then best guess (one spelling chosen, binders respelt)", "none proven; behaviour + sibling style", "L", "style tables", 14, 40, 0.8, "evidence sweep (RULINGS Q6); descriptive line", "split_unknown -> agree_descriptive")
m("C11_unknown_placeholders", "research then best guess", "none; behaviour + sibling style", "L", "style tables", 14, 40, 0.8, "class first; descriptive line", "split_unknown -> agree_descriptive")
m("D1_standin_einit", "datum naming (no row rename): `_$E1` / `_$E2` close through the datum", "PDB `dynamic initializer for 'X'` / `dynamic atexit destructor for 'X'` order", "M", "-", 7, 100, 0.5, "CRT$XCU order v PDB order; einit_anchors / einit_thunks hashes", "standin -> agree_std")
m("D2_standin_vftable", "class-first (the vftable names the class)", "RTTI absent: base, strings, style", "L", "class kits", 12, 30, 0.7, "vtgate2; class before members", "standin -> agree_descriptive")
m("D3_standin_data", "datum named with its owner family", "PDB data by use; style", "L", "owner class kit", 13, 40, 0.5, "one address one name", "standin -> agree_pdb / agree_descriptive")
m("D4_shared_deleting_dtor", "slot-owner scan names the class; then the E1 routes (thin row of the vptr-storing unit, else shared header)", "vftable slot scan + RTTI / PDB class", "M", "G4; E1", 6, 40, 0.5, "slot owner unique; same as E1", "standin -> agree_pdb / agree_std")
m("D5_shared_counted_pointer", "generated self rename: template argument from the callers", "PDB template instance names + caller types", "M", "G4", 8, 80, 0.5, "callee identity (which instance); one name per address", "standin -> agree_pdb / agree_descriptive")
m("D5b_template_placeholder_arg", "same job as D5: known template, placeholder argument", "PDB template instance names + caller types", "M", "G4", 8, 80, 0.5, "callee identity", "standin -> agree_pdb / agree_descriptive")
m("D6_shared_other", "per shared spelling: a generator where the body shape names the member, else best guess", "RTTI slot, caller class, style", "L", "G4", 13, 60, 0.6, "one name per address; class first", "standin -> agree_pdb / agree_descriptive")
m("D7_standin_std_shaped", "STLport unification of stand-in std classes", "vendor STLport 4.6.2 + caller element types", "M", "G3", 9, 60, 0.6, "std screen; callee identity", "standin -> agree_std")
m("D8_standin_libpk", "SDK / libpk class-first family", "PKC* strings, GameCODA SDK, style", "L", "-", 11, 30, 0.8, "class before member; descriptive line", "standin -> agree_descriptive")
m("D9_standin_audio_sdk", "SDK class-first family", "GameCODA / DXUT / DirectShow / EAX SDK", "L", "-", 11, 30, 0.8, "class before member; descriptive line", "standin -> agree_descriptive")
m("D10_standin_crt", "toolchain library proof (libsig)", "VS 2003 CRT objects", "M", "-", 13, 21, 0.7, "lib_verify", "standin -> agree_std")
m("D11_standin_scripts_einit_area", "class-first (script classes; NScript style)", "Aeon Lua ports, FSE manifest, style", "L", "-", 13, 40, 0.8, "class before member", "standin -> agree_descriptive")
m("D12_standin_game_class_placeholder", "research then best guess, class-first", "RTTI / base / strings / style", "L", "style tables", 14, 40, 0.8, "class before member; descriptive line", "standin -> agree_descriptive")
m("D13_standin_game_named_scope", "research then best guess (member of a named scope)", "sibling style", "L", "style tables", 14, 40, 0.8, "descriptive line", "standin -> agree_descriptive")
m("E1_rtti_emit_deleting_dtor", "thin row (Option S) of a landed vptr-storing unit (750 of 763 have one); else the class in a shared header. No row-local class", "RTTI slot + PDB name", "M", "K02 pilot (n13 routes)", 6, 40, 0.5, "does the unit emit ??_G / ??_E <Class> as a pick-any COMDAT equal to retail (pk); vtgate2 full slot count", "rtti_identified -> agree_pdb")
m("E2_rtti_emit_letters", "in-place self respell: virtual / const / return letters (sweep)", "RTTI slot + PDB name", "S", "G1 G2", 5, 0, 0.6, "objeq_rename; vtgate2 if the model gains a vftable", "rtti_identified -> agree_pdb")
m("E3_rtti_emit_member", "self port onto the RTTI class (free function / stand-in class -> member)", "RTTI slot + PDB name", "M", "G4", 6, 80, 0.5, "header-test screen; COMDAT 7d", "rtti_identified -> agree_pdb")
m("F1_unverified_pdb_hint", "upgrade: prove the same-scope PDB hint, respell", "PDB hint + a second source", "M", "-", 10, 40, 0.5, "second source per address", "agree_unverified -> agree_pdb")
PKG = {"T0": "P0", "A0": "P3 (identity method)", "A1": "P7", "A2": "P3", "B1": "P9 / P8", "B2": "P8 / P4", "B3": "P8 / P5a", "B4": "P8 / P5a", "B5": "P8", "B6a": "P6", "B6b": "P6", "B6c": "P6", "B6d": "P6",
       "B7": "P7", "B8": "P10 / P11", "B9": "P13", "C1": "P0b", "C2": "P7 / P13", "C3": "P13", "C4": "P13", "C5": "P10", "C6": "P10 / P11", "C7": "P13", "C8": "P14", "C9": "P14", "C10": "P13", "C11": "P13",
       "D1": "P0b", "D2": "P13", "D3": "P13", "D4": "P12", "D5": "P11 / P12", "D5b": "P11", "D6": "P12 / P13", "D7": "P10", "D8": "P14", "D9": "P14", "D10": "P13", "D11": "P13", "D12": "P13", "D13": "P13",
       "E1": "P7", "E2": "P9", "E3": "P7 / P5a", "F1": "P13 (fact 5)"}
fc = {l.split("\t")[0]: l.rstrip("\n").split("\t") for l in open("out/FAMILY_COUNTS.tsv").read().splitlines()[1:]}
insweep = C(x["family"] for x in sw)
tot_k = tot_l = 0.0; tot_a = 0
lines = []
for f, r in fc.items():
    fk, ev, cost, dep, order, ks, y, screens, move = M[f]
    n = int(r[1]); rws = int(r[4])
    nsw = insweep.get(f, 0); rest = n - nsw
    k = math.ceil(rest / ks) if ks else 0
    if f in ("B5_binder_other", "B6d_self_other", "B6b_self_alias", "B6c_self_classmove", "B2_binder_signature", "B3_binder_alias", "B4_binder_classmove", "B6a_self_signature", "B7_fixable_vft_data", "C4_unknown_onto_descriptive", "E2_rtti_emit_letters"):
        k = math.ceil(rest / 30) + math.ceil(nsw * (1 - y) / 30)      # identity / hub lines + the sweep's leftovers, as hand kits of 30
    lines.append((order, f, fk, ev, n, rws, r[10] or "-", r[9], cost, dep, order, r[3], r[5], nsw, k, screens, move, r[11], "%.2f" % y))
    tot_a += n
lines.sort(key=lambda x: (x[0], x[1]))
with open("FAMILIES.tsv", "w") as o:
    o.write("id\tfix_kind\tevidence\taddresses\tbinder_rows\theaders\tincluders\tcost\tdepends_on\torder\tkinds\tgroups\taddresses_in_sweep\tfamily_kits_est\tscreens\texpected_move\tthin_rows\tyield_est\tplan2_package\n")
    o.write("T0_table_truth\ttable-only\tcensus object truth\t%d\t0\t-\t0\tS\t-\t1\ttracker_diff\t1\t0\t1\tvftable-emitter check before a delete; second-target check before an add\t%d close, others become visible\t0\t1.00\tP0\n" % (len(td), nclose))
    o.write("A0_codex_q5\tidentity (hand)\tCodex Q5 claims, re-proved from the exe\t9\t12\t-\t0\tM\t-\t2\tidentity\t7\t0\t1\tcallee identity\tsplit / wrong witness -> agree\t0\t0.80\tP3 (identity method)\n")
    for l in lines: o.write("\t".join(str(v) for v in l[1:]) + "\t" + PKG[l[1].split("_")[0]] + "\n")
nk = sum(l[14] for l in lines) + 2 + len(sweeps)
with open("out/MODEL.txt", "w") as o:
    o.write("open addresses classified: %d (standin 6,626 + split_unknown 6,404 + split_fixable 3,775 + split_pdb_multi 48 + rtti_conflict 75 = 16,928; plus rtti_identified 1,556 and agree_unverified-with-hint 616)\n" % tot_a)
    o.write("families: %d (+ T0 table truth, A0 Codex Q5)\n" % len(lines))
    o.write("sweep routes: %s\n" % dict(C(x["route"] for x in sw)))
    o.write("sweep: %d addresses, %d owner rows, cut at 0x%s -> %d kits for N1, %d for N2 (%d rows a kit); straddlers %d; identity-flagged %d; hub targets (>60 rows) %d\n" % (len(sw), len(rowset), CUT, len(lo), len(hi), KIT_ROWS, len(strad), len(idq), len(big)))
    o.write("sweep landing time est: %.0f min in all (%.1f min a kit) [landfit: 6.0 min + 4.2 s a row]\n" % (sum(land_min(len(k)) for _, _, k in sweeps), sum(land_min(len(k)) for _, _, k in sweeps) / len(sweeps)))
    o.write("kits estimated (prep units): %d = %d sweep + %d family kits + 2\n" % (nk, len(sweeps), nk - len(sweeps) - 2))
    o.write("by order step: " + "; ".join("%s: %d addresses, %d kits" % (st, sum(l[4] for l in lines if l[0] == st), sum(l[14] for l in lines if l[0] == st)) for st in sorted({l[0] for l in lines})) + "\n")
print(open("out/MODEL.txt").read())
print(open("out/SWEEP_KITS.tsv").read())
