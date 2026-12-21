#!/usr/bin/env python3
"""naming_status.py [--out DIR] [--history]: the naming tracker (owner 2026-11-22: "make it easier to track our naming progress
and which are done and which aren't, and batch items that are easier to work together").

Generated, never hand-edited. Reads only committed files:
  rebuild/oracles/reloc_bindings.tsv      the spelling each landed caller binds at a retail target (one witness line per spelling)
  rebuild/build_candidates.ps1            landed rows (Address -> Source)
  rebuild/src/compiled/**/<Source>        each landed row's `// Leaf:` line = the spelling the row itself defines
  rebuild/oracles/auto-re-candidates.tsv  catalog names
  ghidra_out/egor_pdb_names.tsv, fablewin_pdb_names.tsv   the two retail-era PDB name sets (names only)
  ghidra_out/egod_carved_names.tsv   Ego_d.pdb names, demangling lines without std names (owner ruling 2026-11-25)
  rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv   the queue (free-text log; lines in NAME_FIXES shape are tracked)

A retail address's spellings = every symbol the table binds at it plus its landed row's own Leaf. What this measures is spelling
agreement and PDB-name membership, by NAME only: a PDB name on the wrong body (the nf265 Delete trio) still reads as agreeing.
Self leaves of the ~16k landed rows without a Leaf line and vtable-slot-only references are not seen (v1 limits; the census in an
agent pass is object-level and remains the proof).

Status of an address (measured, not "done"):
  agree_pdb        one spelling, and it is a PDB name                       -> nothing to do
  agree_std        one spelling, not a PDB name, std:: / compiler-generated / C name  -> nothing to do (no PDB spelling expected)
  agree_unverified one spelling, not a PDB name, no stand-in marker          -> check later (often a cross-build signature difference)
  agree_descriptive one spelling, not a PDB name, listed in rebuild/oracles/descriptive_names.tsv (best-guess name, owner 2026-11-25)
                    or a PDB name whose placement on this copy is a best guess, listed in rebuild/oracles/placement_guesses.tsv
  generated_linkonly one spelling, a generated link-only stand-in `<stem>_<addr>` listed in descriptive_names.tsv with basis
                    `generated:link-only` (owner 2026-12-21 "Allow generated names": no name evidence anywhere) -> links, not named; counted apart
  agree_proc       one spelling, an anonymous-namespace static whose initializer both PDBs place (R10, einit_anchors `P` line) -> done, counted apart
  standin          one spelling with a stand-in marker (struct T, _<addr>, Native::, DAT_, ...) -> open
  split_fixable    2+ spellings, exactly one a PDB name                      -> open, the target spelling is known
  split_pdb_multi  2+ spellings, 2+ of them PDB names                        -> ruling (byte-identical bodies folded by the linker?)
  split_unknown    2+ spellings, none a PDB name                             -> open, needs research
Tier of an open address (what the fix touches; batch by class within a tier):
  T0 metadata      catalog name is a stand-in while every code spelling is the PDB one (catalog / file rename only, no compile)
  T1 binders       the PDB spelling is the row's own leaf (or no landed row): only callers bind wrong spellings (in-place respell)
  T2 self-access   the row's own leaf is wrong and differs from the PDB spelling only in the access / virtual / const letters
  T3 unit          anything else (self rename with a new class or signature, data / vtable targets, ports, folds)
Outputs (deterministic, sorted): <out>/OPEN.tsv, <out>/BATCHES.tsv, <out>/QUEUE_STATUS.tsv, <out>/SUMMARY.md; with --history,
<out>/HISTORY.tsv (table-only split count at each day's first commit, from git; the comparable long-run trend).
"""
import argparse, collections, os, re, subprocess, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
P = lambda *a: os.path.join(ROOT, *a)

STANDIN = re.compile(r"(?:_[0-9a-fA-F]{8}(?![0-9a-fA-F])|@T@@|^\?\w+@T@@|@S@@|^\?\?_?[0-9A-Z][TS]@@|DAT_|FUN_|_vtbl|Unproven|@Native@@|ForwardTarget_|g_obj_|"
                     # @S@@ / ??1T@@ / ??0S@@: the placeholder classes T and S (no PDB class has either name; finish plan route 0)
                     r"_Retail@@|Methods@@|\bv\d\d@|Virtual\d+@|LAB_|thunk_)")
CAT_STANDIN = re.compile(r"(?:_[0-9a-fA-F]{8}(?![0-9a-fA-F])|FUN_|DAT_|::void |Unproven|Virtual\d+|\bT::)")
# MSVC function access/storage letter after the name@scope@@ : A-H private/protected/public member (Q..Z for publics etc.)
ACCESS = re.compile(r"^(\?[^@]+@[^?]*?@@)([A-Z])([A-E]?)(.*)$")


def read_tsv(path):
    with open(path, encoding="utf-8", errors="replace") as f:
        return [l.rstrip("\r\n").split("\t") for l in f]


def egod_names():
    """Ego_d.pdb names carved from the PDB (ghidra_out/egod_carved_names.tsv), the third PDB name set (owner ruling 2026-11-25, research
    A2): only lines llvm-undname demangles (column 3 = 1), and no std / stdext names, since Ego_d is a VC10 Dinkumware build whose STL
    spellings are not retail's STLport."""
    s = set()
    p = P("ghidra_out", "egod_carved_names.tsv")
    if not os.path.exists(p): return s
    for r in read_tsv(p):
        if len(r) > 2 and r[2] == "1" and not r[0].startswith("#") and "@std@@" not in r[0] and "@stdext@@" not in r[0]: s.add(r[0])
    return s


def pdb_names():
    s = set()
    for fn in ("egor_pdb_names.tsv", "fablewin_pdb_names.tsv"):
        for r in read_tsv(P("ghidra_out", fn)):
            if len(r) > 1: s.add(r[1])
    s |= egod_names()
    # NF500 (R499-6 / R500-4): the deleting-destructor alias pair counts as one name. VC7.1 writes a vftable slot as a weak `??_E<tail>`
    # that defaults to `??_G<tail>`, and a PDB may record either; every spelling the tracker compares is already norm()-ed (??_E -> ??_G),
    # so a PDB `??_E<tail>` also stands for its `??_G<tail>` here.
    return _PdbNames(s | {norm(x) for x in s if x.startswith("??_E")})


class _PdbNames(set):
    """the PDB name set, plus (PLAN5 FILE_STATIC) the C-shape datum `_X` / the C++ function `?F@@Y..` of a file-scope static that
    Ego_r and FableWin both list (rebuild/oracles/file_statics.tsv): the PDBs record such a static undecorated in its module's symbols,
    so the name sets above never hold its mangled form, yet two PDBs prove it"""
    def __contains__(self, s):
        if set.__contains__(self, s): return True
        return _fs_name(s) in FILE_STATICS or _ls_key(s) in LOCAL_STATICS


def pdb_sets():
    """{name: frozenset of the PDB sets that hold it} over the same names as pdb_names() ("egor", "fablewin", "egod"; the ??_E -> ??_G alias
    carries its sets). Owner ruling 2026-11-30 ("One pdb, use the name but note that it is one"): a name in one set counts as agree_pdb
    and is noted, through the `pdb_sets` record field and status/ONE_PDB.tsv, not demoted."""
    d = collections.defaultdict(set)
    for fn, lab in (("egor_pdb_names.tsv", "egor"), ("fablewin_pdb_names.tsv", "fablewin")):
        for r in read_tsv(P("ghidra_out", fn)):
            if len(r) > 1: d[r[1]].add(lab)
    for x in egod_names(): d[x].add("egod")
    for x in [x for x in d if x.startswith("??_E")]: d[norm(x)] |= d[x]
    return {k: frozenset(v) for k, v in d.items()}


def landed_rows():
    ps = open(P("rebuild", "build_candidates.ps1"), encoding="utf-8-sig", errors="replace").read()
    ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
        a = kv.get("Address", "").lower().replace("0x", "")
        if a and kv.get("Source"): ent[a] = kv
    return ent


# Rows that compile another row's file (option S, owner ruling 2026-11-24; NF376 pilot, NF379 tools). A THIN row is comments, its own
# `// Leaf:` and one `#include "../src/compiled/<owner Source>"` (EH funclets, the nf251 0x00B2AB10 fold, option S members); a FOLD row
# includes another row's file and adds code of its own (0x00BEB490). Both re-grade when the included file changes; only a thin row
# hands its edits to the owner.
_COMPILED_INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"\.\./src/compiled/([^"]+)"', re.M)


def _row_text(src):
    try:
        with open(P("rebuild", "src", "compiled", src), encoding="utf-8", errors="replace") as f: return f.read()
    except OSError:
        return None


def owner_source(src):
    """The catalog Source that holds a row's code: a thin row resolves to the file it includes, any other row to itself. Tools that
    EDIT a row's text (respells, retypes, access / unit fixes, NAME_FIXES) must edit owner_source(src); then every row in
    includers_of(owner) re-grades (recheck.py --with-includers; land_scripted.py does it at landing)."""
    t = _row_text(src)
    if t is None: return src
    code = re.sub(r"//[^\n]*", "", t)
    m = _COMPILED_INC.findall(code)
    return m[0] if len(m) == 1 and not re.sub(r'#[ \t]*include[ \t]+"[^"]+"', "", code).strip() else src


def row_sha1(src):
    """The hash the hash-keyed oracle lists (datum_witnesses.tsv, einit_anchors.tsv, einit_thunks.tsv) carry for a row (R503-6). A row with
    no `#include "../src/compiled/..."` line: sha1 over its raw file bytes. A thin or fold row: sha1 over its raw bytes followed by the raw
    bytes of every `../src/compiled/` file it includes, depth first in include order (each file once), so an edit to the owner opens the
    line too. "" when a file cannot be read."""
    import hashlib
    h = hashlib.sha1(); seen = set()
    def walk(f):
        if f in seen: return True
        seen.add(f)
        try:
            with open(P("rebuild", "src", "compiled", f), "rb") as fh: b = fh.read()
        except OSError:
            return False
        h.update(b)
        for inc in _COMPILED_INC.findall(re.sub(r"//[^\n]*", "", b.decode("utf-8", "replace"))):
            if not walk(inc): return False
        return True
    return h.hexdigest() if walk(src) else ""


_INCLUDERS = {}
def includers_map(ent=None):
    """{included Source: [addresses of the landed rows that include it, directly]}, one pass over the landed sources (cached per catalog)."""
    ent = ent or landed_rows(); key = id(ent)
    if key not in _INCLUDERS:
        m = {}
        for a, kv in ent.items():
            t = _row_text(kv.get("Source", ""))
            if not t or "../src/compiled/" not in t: continue
            for inc in set(_COMPILED_INC.findall(re.sub(r"//[^\n]*", "", t))):
                if inc != kv["Source"]: m.setdefault(inc, []).append(a)
        _INCLUDERS.clear(); _INCLUDERS[key] = (ent, m)      # keep `ent` alive so its id is not reused
    return _INCLUDERS[key][1]


def includers_of(src, ent=None):
    """The landed addresses whose Source compiles <src> through `#include "../src/compiled/<src>"`, thin or fold, transitively, sorted.
    A change to <src> must re-grade every one of them."""
    ent = ent or landed_rows(); m = includers_map(ent); out = set(); todo = [src]
    while todo:
        for a in m.get(todo.pop(), []):
            if a not in out:
                out.add(a); todo.append(ent[a]["Source"])
    return sorted(out)


def leaf_of(src):
    p = P("rebuild", "src", "compiled", src)
    try:
        with open(p, encoding="utf-8", errors="replace") as f:
            for i, l in enumerate(f):
                if l.startswith("// Leaf:"):
                    t = l[8:].strip().split()
                    return t[0] if t else ""
                if i > 400: break
    except OSError:
        pass
    return ""


_LIBSYMS = None
def lib_symbols():
    """symbols of proven toolchain / vendor library code (libsig: library_signatures.tsv, vendor_signatures.tsv `symbol` columns)."""
    global _LIBSYMS
    if _LIBSYMS is None:
        _LIBSYMS = set()
        for f in ("library_signatures.tsv", "vendor_signatures.tsv"):
            p = P("rebuild", "oracles", f)
            if not os.path.exists(p): continue
            rows = read_tsv(p)
            if not rows or "symbol" not in rows[0]: continue
            k = rows[0].index("symbol")
            _LIBSYMS.update(r[k] for r in rows[1:] if len(r) > k and r[k])
    return _LIBSYMS


_LIBADDR = None
def lib_symbol_at(addr):
    """the libsig symbol proven at <addr> (library_signatures.tsv first, then vendor_signatures.tsv), '' when there is none."""
    global _LIBADDR
    if _LIBADDR is None:
        _LIBADDR = {}
        for f in ("library_signatures.tsv", "vendor_signatures.tsv"):
            p = P("rebuild", "oracles", f)
            if not os.path.exists(p): continue
            rows = read_tsv(p)
            if not rows or "symbol" not in rows[0]: continue
            ai = rows[0].index("address") if "address" in rows[0] else 0
            k = rows[0].index("symbol")
            for r in rows[1:]:
                if len(r) > max(ai, k) and r[k]: _LIBADDR.setdefault(r[ai].lower().replace("0x", "").zfill(8), r[k])
    return _LIBADDR.get(addr.lower().replace("0x", "").zfill(8), "")


_LIBPROVEN = None
def lib_proven_at(addr):
    """the libsig symbol at <addr> when its row is confidence `high` with no contradicted relocation ('' otherwise). A decorated name
    that equals it is proven at that address (owner 2026-11-26: vendor names libsig proved count as done; medium / low rows do not)."""
    global _LIBPROVEN
    if _LIBPROVEN is None:
        _LIBPROVEN = {}
        for f in ("library_signatures.tsv", "vendor_signatures.tsv"):
            p = P("rebuild", "oracles", f)
            if not os.path.exists(p): continue
            rows = read_tsv(p)
            if not rows or "symbol" not in rows[0] or "confidence" not in rows[0]: continue
            h = rows[0]; ai = h.index("address") if "address" in h else 0; k = h.index("symbol"); ci = h.index("confidence")
            bi = h.index("reloc_bad") if "reloc_bad" in h else -1
            for r in rows[1:]:
                if len(r) <= max(ai, k, ci) or not r[k]: continue
                a = r[ai].lower().replace("0x", "").zfill(8)
                if a in _LIBPROVEN: continue
                ok = r[ci] == "high" and (bi < 0 or (len(r) > bi and r[bi] in ("", "0")))
                _LIBPROVEN[a] = r[k] if ok else ""
    return _LIBPROVEN.get(addr.lower().replace("0x", "").zfill(8), "")


# R498 tracker rules (advisor rulings 2026-11-29, BRIEF_NF_BATCH.md). NAMING_R498 lists the rules in force (default all; "none" turns them off), so each rule's
# movement can be measured on its own (coordinator/trkcmp.py).
R498 = set((os.environ.get("NAMING_R498") or "2,3,4,9").replace(" ", "").split(","))


def toolchain_claim_symbol(src):
    """R498-3: the symbol of a toolchain_library row's own `// Toolchain-library:` / `// Vendor-library:` claim line, read only when
    crawl/purity grades the row toolchain_library ('' otherwise). The lane may lack the import libraries / vendor trees that let
    lib_verify reproduce the bytes; the claim line is what the grade counts, so the tracker reads the same symbol."""
    text = _row_text(src)
    if not text or ("Toolchain-library:" not in text and "Vendor-library:" not in text): return ""
    sys.path.insert(0, os.path.join(ROOT, "tools", "decomp_pipeline", "crawl"))
    sys.path.insert(0, os.path.join(ROOT, "tools", "decomp_pipeline", "libsig"))
    import purity, lib_verify
    if purity.classify(text) != "toolchain_library": return ""
    for l in text.splitlines():
        c = lib_verify.parse_claim(l.strip())
        if c and c["tag"] in ("Toolchain-library", "Vendor-library"): return c["symbol"]
    return ""


_IMPSLOT = None
def import_slot_at(addr):
    """R498-4: the IAT slot an import thunk at <addr> jumps through (library_signatures.tsv kind import_thunk, its +2 DIR32 relocation
    target), '' when <addr> is not a proven import thunk."""
    global _IMPSLOT
    if _IMPSLOT is None:
        _IMPSLOT = {}
        rows = read_tsv(P("rebuild", "oracles", "library_signatures.tsv"))
        if rows and "kind" in rows[0] and "relocations" in rows[0]:
            h = rows[0]; ai, ki, ri, ci = h.index("address"), h.index("kind"), h.index("relocations"), h.index("confidence")
            for r in rows[1:]:
                if len(r) <= max(ai, ki, ri, ci) or r[ki] != "import_thunk" or r[ci] != "high": continue
                m = re.match(r"\+2:DIR32:(\S+?)=(0x[0-9A-Fa-f]{8})\[ok\]", r[ri])
                if m: _IMPSLOT[r[ai].lower().zfill(8)] = m.group(2).lower()
    return _IMPSLOT.get(addr.lower().replace("0x", "").zfill(8), "")


_HEXRUN = re.compile(r"(?<![0-9a-fA-F])[0-9a-fA-F]{6,8}(?![0-9a-fA-F])")
def address_standin(sym, addr):
    """R498-9: a name that embeds its own address as a 6-8 digit hex run (`?g_displaySwitch_13b863c@@3EA` at 0x013B863C) is a stand-in.
    Anchored on the address so a real name made of hex letters (`Facade`) never matches."""
    a = int(addr, 16)
    return any(int(m.group(0), 16) == a for m in _HEXRUN.finditer(sym))


_E_THUNK = re.compile(r"^_\$E\d+$")
_DATA_SYM = re.compile(r"\?[^@]+@(?:[^@]+@)*@[0-4]")


def is_std(sym):
    # A C name (no `?`) counts only when it is a proven library symbol (finish plan route 0, 2026-11-23: is_std used to accept every C
    # name, so 1,270 made-up C names such as `_Construct` / `@VecDelDtor@12` counted as done).
    # Import-table names (`__imp__GetFileSize@8`) and SDK GUID data (`_GUID_SysMouse`, `_IID_...`) are the real names. `_$E1` / `_$E2`
    # are the compiler's placeholder for a dynamic initializer whose PDB name is `dynamic initializer for 'X'`: open.
    if not sym.startswith("?"):
        return sym in lib_symbols() or sym.startswith("__imp_") or re.match(r"_(GUID|IID|CLSID|DIID|LIBID)_\w+$", sym) is not None
    if sym.startswith("??_7"):   # owner 2026-12-15 (PLAN3 decision 4): a vftable is named by its class, so it is std only when the class is
        return "@std@@" in sym or "@_STL@@" in sym
    return "@std@@" in sym or "@_STL@@" in sym or sym.startswith("??_")


def klass(sym):
    """the batch key of a mangled name: its innermost class / namespace (a template's base name, e.g. vector), '' for free names."""
    if not sym.startswith("?"): return ""
    if sym.startswith("??$"):                      # a function template ??$name@<args>@scope@@: key on the template name
        m = re.match(r"^\?\?\$([^@]+)@", sym); return m.group(1) if m else ""
    if sym.startswith("??_") and len(sym) > 4:     # ??_G / ??_7 / ??_E <type>@@
        rest = sym[4:]
    elif sym.startswith("??") and len(sym) > 3:    # ??0 ctor, ??1 dtor, ??R operator(), ??4 operator= ... <class>@@
        rest = sym[3:]
    else:                                          # ?name@scope@...@@
        m = re.match(r"^\?[^@]*@", sym)
        if not m: return ""
        rest = sym[m.end():]
        if rest.startswith("@"): return ""         # a free function ?name@@...
    if rest.startswith("?$"):
        m = re.match(r"^\?\$([^@]+)@", rest); return m.group(1) if m else ""
    m = re.match(r"^([^@?]+)@", rest)
    return m.group(1) if m else ""


def access_only(a, b):
    """True when two mangled function names differ only in the access / virtual / const letters after @@."""
    ma, mb = ACCESS.match(a), ACCESS.match(b)
    if not (ma and mb): return False
    return ma.group(1) == mb.group(1) and ma.group(4) == mb.group(4) and (ma.group(2), ma.group(3)) != (mb.group(2), mb.group(3))


FIXORDER = {"catalog": -1, "access": 0, "standin_alias": 1, "signature": 2, "other": 3, "standin": 4, "-": 5}


def fix_kind(good, wrong):
    """how the wrong spellings differ from the PDB one: access (access / virtual / const letters only), standin_alias (a stand-in
    name), signature (same ?name@scope@@, other parameter / return types), other."""
    if not wrong: return "other"
    ks = set()
    for w in wrong:
        if access_only(w, good): ks.add("access")
        elif STANDIN.search(w): ks.add("standin_alias")
        elif w.split("@@")[0] == good.split("@@")[0]: ks.add("signature")
        else: ks.add("other")
    return min(ks, key=lambda k: FIXORDER[k]) if len(ks) == 1 else "other"


def table_spellings(text):
    by = collections.defaultdict(lambda: collections.defaultdict(set))
    lines = text.split("\n")
    for l in lines[1:]:
        f = l.rstrip("\r").split("\t")
        if len(f) >= 3 and f[0] and f[1]: by[f[1].lower()][f[0]].add(f[2].lower())
        elif len(f) >= 2 and f[0] and f[1]: by[f[1].lower()][f[0]]
    return by


ANON = re.compile(r"\?A0x[0-9a-fA-F]{8}@")   # per-TU anonymous-namespace hash (see the merge in main)


PER_TU_COMPILER = re.compile(r"^_\$[ES]\d+$")   # compiler-numbered per-TU C names (`?$S1@?..@??F..` guards are function-scoped: not these)
# VC7.1 gives a file-scope static datum the C-shape symbol `_X` (storage class STATIC, no C++ decoration: agent C's cl 13.10.3077 probe,
# P5C, and the landed 0x01224620's `_WATER_MESH_VERT_SPAN_SINE`); a static function keeps its global-scope C++ name `?F@@Y..`
_FS_CXX = re.compile(r"^(?:_([A-Za-z_]\w*)|\?([A-Za-z_]\w*)@@Y\S*)$")
def _fs_name(s):
    m = _FS_CXX.match(s) if isinstance(s, str) else None
    return (m.group(1) or m.group(2)) if m else None
FILE_STATIC_SETS = {}   # bare name -> frozenset of the PDB sets that list it at module scope ("egor", "fablewin")
def _file_statics():
    """bare name -> module count, from rebuild/oracles/file_statics.tsv (both PDBs: the smaller count) and file_statics_one_pdb.tsv
    (one PDB, owner 2026-11-30 "use the name but note that it is one": that PDB's count); compiler `$` names excluded"""
    d = {}
    for fn, one in (("file_statics.tsv", False), ("file_statics_one_pdb.tsv", True)):
        p = P("rebuild", "oracles", fn)
        if not os.path.exists(p): continue
        for l in open(p, encoding="utf-8").read().splitlines()[1:]:
            f = l.split("\t")
            if len(f) < 3 or not f[0] or "$" in f[0] or not (f[1].isdigit() and f[2].isdigit()) or f[0] in d: continue
            e, w = int(f[1]), int(f[2])
            if one:
                ss = frozenset(x for x, n in (("egor", e), ("fablewin", w)) if n); n = max(e, w)
            else:
                ss = frozenset(("egor", "fablewin")); n = min(e, w)
            if n: d[f[0]] = n; FILE_STATIC_SETS[f[0]] = ss
    return d
FILE_STATICS = _file_statics()
# PLAN5 LOCAL_STATIC (P5C_TOOLS_FS3): a function-local static datum `?NAME@?<scope>@??FUNC@<Class@...>@<sig>@4<type>` (free function:
# `??FUNC@@Y..`). The PDBs list NAME as S_LDATA32 inside the proc, never the decorated form, so the name sets above cannot hold it.
# rebuild/oracles/local_statics.tsv (name proc pdb_sets module scope) proves it when NAME is listed inside CLASS::FUNC; the scope
# number is the compiler's (the row's OBJEQ proves it), not checked against the PDB. One set = one PDB, noted, not demoted.
_LS = re.compile(r"^\?([A-Za-z_]\w*)@\?(?:[0-9]|[A-P]+@)\?\?([A-Za-z_]\w*)@((?:[A-Za-z_]\w*@)*)@\S*@4\S+$")
def _ls_key(s):
    m = _LS.match(s) if isinstance(s, str) else None
    if not m: return None
    q = [x for x in m.group(3).split("@") if x]
    return (m.group(1), "::".join(q[::-1] + [m.group(2)]))
def _local_statics():
    d = {}; p = P("rebuild", "oracles", "local_statics.tsv")
    if not os.path.exists(p): return d
    lab = {"fablewin": "fablewin", "ego_r": "egor", "egor": "egor", "ego_d": "egod", "egod": "egod"}
    for l in open(p, encoding="utf-8").read().splitlines()[1:]:
        f = l.split("\t")
        if len(f) < 3 or not f[0] or not f[1]: continue
        ss = frozenset(lab[x] for x in f[2].split(",") if x in lab)
        if ss: d[(f[0], f[1])] = d.get((f[0], f[1]), frozenset()) | ss
    return d
LOCAL_STATICS = _local_statics()
_REAL = re.compile(r"^__real@([0-9a-f]{8}|[0-9a-f]{16})$")
_EXE = []
def _retail_bytes(va_hex, n):
    """n bytes of retail Fable.exe at the VA (hex string), or None without FABLE_EXE / outside every section"""
    import struct
    if not _EXE:
        p = os.environ.get("FABLE_EXE", ""); secs = []; data = b""
        if p and os.path.exists(p):
            data = open(p, "rb").read(); pe = struct.unpack_from("<I", data, 0x3c)[0]
            ns = struct.unpack_from("<H", data, pe + 6)[0]; opt = struct.unpack_from("<H", data, pe + 20)[0]
            base = struct.unpack_from("<I", data, pe + 24 + 28)[0]; sh = pe + 24 + opt
            for i in range(ns):
                vs, va, rs, ra = struct.unpack_from("<IIII", data, sh + 40 * i + 8); secs.append((base + va, max(vs, rs), ra, rs))
        _EXE[:] = [data, secs]
    data, secs = _EXE
    va = int(va_hex, 16)
    for sva, size, ra, rs in secs:
        if sva <= va and va + n <= sva + size:
            off = va - sva
            return data[ra + off: ra + off + n] if off + n <= rs else None
    return None
_PDB_ANON = [None, {}]
def _pdb_anon(pdb):
    """hash-stripped signature -> the first PDB spelling (sorted) of every PDB name carrying an anonymous-namespace hash"""
    if _PDB_ANON[0] is not pdb:
        m = {}
        for s in sorted(pdb):
            if "?A0x" in s: m.setdefault(ANON.sub("?A0x@", s), s)
        _PDB_ANON[:] = [pdb, m]
    return _PDB_ANON[1]


def anonymous_aliases(names, pdb, descriptive="", self_leaf=""):
    """Resolve TU-hash variants using measurements and curated donor evidence at one address."""
    groups = collections.defaultdict(list)
    for name in names:
        if ANON.search(name):
            groups[ANON.sub("?A0x@", name)].append(name)
    aliases = {}
    for signature, variants in groups.items():
        if descriptive in pdb and ANON.sub("?A0x@", descriptive) == signature:
            aliases.update((s, descriptive) for s in variants if s != descriptive)
            continue
        # (PLAN5 TRUTH X2) a PDB name that differs from every landed variant only by the per-TU hash proves the name: the hash
        # comes from the source path, which no rebuild reproduces, so no descriptive line is needed to bridge it.
        if not any(s in pdb for s in variants):
            pv = _pdb_anon(pdb).get(signature)
            if pv:
                aliases.update((s, pv) for s in variants)
                continue
        if len(variants) < 2:
            continue
        representative = next((s for s in variants if s in pdb), None)
        if not representative:
            representative = next((s for s in (descriptive, self_leaf) if s in variants), variants[0])
        aliases.update((s, representative) for s in variants if s != representative)
    return aliases



# P4B_TOOLS_PROC (PLAN4 ruling R10, design approved by the coordinator 2026-12-16): `P` lines of rebuild/oracles/einit_anchors.tsv
# (`row  P  egor_object  X  fablewin_object  datum_symbol  row_sha1  basis`). A pool (3) initializer whose static is in an anonymous
# namespace: the PDBs name its proc `anonymous namespace'::`dynamic initializer for 'X'`, and an order-only placement (the row's own name
# withheld) put the retail row on it. datum_symbol is the static's mangled data symbol with the per-TU hash stripped (`?A0x@`): no hash is
# stored, compared or asserted (retail's RTTI hashes differ from the PDBs' TPI hashes). The datum's address takes status agree_proc (done,
# counted apart, AGREE_PROC.tsv) when every spelling there is that symbol modulo the hash and it would otherwise be agree_unverified (a
# descriptive line still present keeps it agree_descriptive: the kit that adds the line retires it); R498-2 then treats agree_proc as
# agree_pdb for that initializer row and its Option S thin `_$E2` thunk only. The gate's step 4p (coordinator/kit/einit_proc_anchor.py)
# imports these same functions, so the tracker and the gate cannot drift.
def anon_strip(sym):
    """the symbol with every per-TU anonymous-namespace hash stripped: `?X@?A0x1234abcd@@3V..` -> `?X@?A0x@@3V..`"""
    return ANON.sub("?A0x@", sym)


def datum_key(sym):
    """the source name of a data symbol, scopes outermost first, anonymous scopes dropped (anchor502 key_of): `?X@?A0x@@3V..` -> `X`,
    `?P@CFoo@@2..` -> `CFoo::P`, `_X` -> `X`; "" for anything else"""
    if re.match(r"^_[A-Za-z]\w*$", sym) and not sym.startswith("_$"): return sym[1:]
    m = re.match(r"^\?([^@?]+)@((?:[^@]+@)*)@[0-4]", sym)
    if not m: return ""
    return "::".join(list(reversed([s for s in m.group(2).split("@") if s and not s.startswith("?A0x")])) + [m.group(1)])


_INIT_PROCS = {}
def init_procs():
    """{'egor' | 'fablewin': {X: [(object, scope prefix)]}}: every `dynamic initializer for 'X'` proc of the two PDB object lists"""
    if not _INIT_PROCS:
        for k, fn in (("egor", "egor_obj_functions.tsv"), ("fablewin", "fablewin_obj_functions.tsv")):
            s = collections.defaultdict(list)
            for l in open(P("ghidra_out", fn), encoding="utf-8", errors="replace"):
                q = l.rstrip("\n").split("\t")
                if len(q) > 5 and "dynamic initializer for '" in q[5]:
                    pre, x = q[5].split("`dynamic initializer for '", 1) if "`dynamic initializer for '" in q[5] else ("?", q[5].split("dynamic initializer for '", 1)[1])
                    s[x[:-2]].append((q[0], pre))
            _INIT_PROCS[k] = s
    return _INIT_PROCS


_PROC_DATA = re.compile(r"^\?[^@?]+@(?:[^@]+@)*@[0-4]")
def proc_anchor_line(x, ent, procs=None):
    """The line-level check of one einit_anchors `P` line (fields x). Returns (row, X, datum_symbol, "") when it holds, else
    (row, X, datum_symbol, reason) with the first failing condition, in this order: kind; landed row; datum symbol form (mangled data
    symbol, an anonymous scope, no hash); hash-stripped source name == X; X in exactly one object in Ego_r, that object, an anonymous proc;
    the same in FableWin; same object basename; row_sha1 of the row's text now."""
    procs = procs or init_procs()
    if len(x) < 7: return "", "", "", "short line"
    r = x[0].strip().lower().replace("0x", "").zfill(8); kind = x[1].strip(); o, X, fo, ds, h = x[2].strip(), x[3].strip(), x[4].strip(), x[5].strip(), x[6].strip()
    if kind != "P": return r, X, ds, "kind %s is not P" % kind
    if r not in ent: return r, X, ds, "not a landed row"
    if not _PROC_DATA.match(ds) or "?A0x@" not in ds or ANON.search(ds): return r, X, ds, "datum_symbol is not a hash-stripped anonymous-namespace data symbol"
    if datum_key(ds) != X: return r, X, ds, "hash-stripped source name %s != X %s" % (datum_key(ds), X)
    for k, want, lab in (("egor", o, "Ego_r"), ("fablewin", fo, "FableWin")):
        ps = procs[k].get(X, [])
        objs = sorted({p[0] for p in ps})
        if len(objs) != 1: return r, X, ds, "X in %d %s objects (%s)" % (len(objs), lab, ", ".join(objs[:3]))
        if len(ps) != 1: return r, X, ds, "X has %d %s initializer procs in its object" % (len(ps), lab)
        if objs[0] != want: return r, X, ds, "%s object is %s, the line says %s" % (lab, objs[0], want)
        if not ps[0][1].startswith("`anonymous namespace'::"): return r, X, ds, "%s proc scope %r is not the anonymous namespace" % (lab, ps[0][1])
    if o.replace("\\", "/").split("/")[-1].lower() != fo.replace("\\", "/").split("/")[-1].lower(): return r, X, ds, "basename mismatch"
    hh = row_sha1(ent[r]["Source"])
    if not hh or hh != h: return r, X, ds, "row_sha1 %s != the row's now (%s)" % (h[:12], hh[:12])
    return r, X, ds, ""


def proc_anchor_datum(r, ds, by, datum_targets):
    """The datum-level check: the row binds exactly one datum (datum_targets, its bound data targets), some spelling there is ds modulo
    the hash, and every spelling there is. Returns (datum address, "") or ("", reason)."""
    hit = sorted(d for d in datum_targets if any(anon_strip(s) == ds for s in by.get(d, {})))
    if len(hit) != 1: return "", "the row binds %d datums spelled %s" % (len(hit), ds)
    if set(datum_targets) != set(hit): return "", "the row binds another datum: " + ", ".join(sorted(set(datum_targets) - set(hit)))
    other = sorted(s for s in by.get(hit[0], {}) if anon_strip(s) != ds)
    if other: return "", "another spelling at %s: %s" % (hit[0], ", ".join(other)[:200])
    return hit[0], ""


_VFT = re.compile(r"^\?\?_7(.+?)@@6B")
_VFT_BASE = re.compile(r"^\?\?_7(.+?)@@6B(.+)@$")   # `6BCBase@@@`, or `6BCBase@1@@` with a back-referenced scope
_AN0 = re.compile(r"\?A0x[0-9a-f]{8}")


def vft_scope(sym):
    """the mangled class scope of a ??_7 vftable name (`??_7CFoo@NScript@@6B@` -> `CFoo@NScript`; a multiple-inheritance table's
    `6B<base>@@@` tail is not part of the class); None for any other name"""
    m = _VFT.match(sym)
    return m.group(1) if m else None


_UND = {}


def _demangle_class(sym, sc):
    """the class of a ??_7 name as rtti-vtables.tsv spells it: `CFoo@NScript` -> `NScript::CFoo`; a template class through llvm-undname
    (`??_7?$CArray@H@@6B@` -> `CArray<int>`), spaces removed; None when it cannot be read"""
    if not sc.startswith("?$") and "?$" not in sc:
        return "::".join(reversed([x for x in sc.split("@") if x]))
    if sym not in _UND:
        try:
            o = subprocess.run(["llvm-undname", sym], capture_output=True, text=True).stdout.strip().splitlines()
            m = re.match(r"^(?:const )?(.*)::`vftable'", o[-1]) if o else None
            _UND[sym] = m.group(1).replace(" ", "") if m else None
        except OSError:
            _UND[sym] = None
    return _UND[sym]


_VFT_CTX = {}


def vft_context():
    """(PDB class scopes, RTTI class by vftable address, descriptive class scopes): the three name sources a ??_7 is classed by"""
    if _VFT_CTX: return _VFT_CTX["v"]
    scopes = set()
    head = re.compile(r"^\?\?(?:_[0-9A-Z]|[0-9A-Z])(.+?)@@|^\?[^?@]+@(.+?)@@")
    for n in pdb_names():
        m = head.match(n)
        if m: scopes.add(m.group(1) or m.group(2))
    rtti = {}
    rp = P("rebuild", "manifest", "rtti-vtables.tsv")
    if os.path.exists(rp):
        for r in read_tsv(rp)[1:]:
            if len(r) > 1 and r[1]: rtti.setdefault(r[1].lower().zfill(8), _AN0.sub("?A0x", r[0]))
    dsc = set()
    dp = P("rebuild", "oracles", "descriptive_names.tsv")
    if os.path.exists(dp):
        for l in open(dp, encoding="utf-8").read().splitlines()[1:]:
            f = l.split("\t")
            if len(f) > 1:
                m = head.match(f[1].strip())
                if m: dsc.add(m.group(1) or m.group(2))
    _VFT_CTX["v"] = (scopes, rtti, dsc, {x.replace(" ", "") for x in rtti.values()})
    return _VFT_CTX["v"]


_VFT_TD = {}
def vft_typedescs():
    """{vftable address: the mangled classes of its retail RTTI type descriptors} from rebuild/manifest/rtti-vtables-full.tsv (column 6, e.g.
    `.?AV?$CPersistContext_TransferableComponent@W4EHeroTrainingStatus@@@@` -> `?$CPersistContext_TransferableComponent@W4EHeroTrainingStatus@@@@`).
    Unlike rtti-vtables.tsv it keeps a template's arguments (tools02d, PLAN3 K03-2)."""
    if "v" in _VFT_TD: return _VFT_TD["v"]
    td = collections.defaultdict(set)
    fp = P("rebuild", "manifest", "rtti-vtables-full.tsv")
    if os.path.exists(fp):
        for r in read_tsv(fp)[1:]:
            if len(r) > 5 and r[1] and r[5][:4] in (".?AV", ".?AU"): td[r[1].lower().zfill(8)].add(_AN0.sub("?A0x", r[5][4:]))
    _VFT_TD["v"] = td
    return td


_VFT_MCLASS = re.compile(r"^\?\?_7(.+?@@)6B")


def vft_basis(sym, addr):
    """how a ??_7 name is classed (owner 2026-12-15, PLAN3 decision 4; GOTCHAS 586): by its CLASS name, not as a compiler name.
    'std' (a std / STLport class), 'rtti_other' (retail RTTI at this address names another class), 'rtti' (RTTI names this class),
    'pdb_class' (a PDB name set holds a member of this class scope), 'descriptive' (a registered best-guess name has this class),
    'standin' (the tracker's stand-in shapes), 'unverified' (none). None for a name that is not a vftable."""
    sc = vft_scope(sym)
    if sc is None: return None
    if "@std@@" in sym or "@_STL@@" in sym: return "std"
    scopes, rtti, dsc, rclasses = vft_context()
    rn = rtti.get(addr.lower().replace("0x", "").zfill(8))
    dn = _demangle_class(sym, sc)
    tds = vft_typedescs().get(addr.lower().replace("0x", "").zfill(8))
    mc = _VFT_MCLASS.match(sym)
    if tds and mc:   # (tools02d, K03-2) the full type descriptor at this address decides, template arguments included
        if _AN0.sub("?A0x", mc.group(1)) not in tds: return "rtti_other"
        rn = None   # proven by the descriptor; the argument-less rtti-vtables.tsv class is not compared again
    elif rn and dn is not None and "<" not in rn and dn.startswith(rn.replace(" ", "") + "<"):
        rn = None   # rtti-vtables.tsv spells a template class without its arguments: RTTI proves the template, not the instance
    if rn and dn is not None and rn.replace(" ", "") != _AN0.sub("?A0x", dn): return "rtti_other"
    if STANDIN.search(sym): return "standin"
    mb = _VFT_BASE.match(sym)
    if mb:   # a multiple-inheritance table `6B<base>@@@`: the class does not prove the base qualifier; the base must be a real class too
        names = [x for x in sc.split("@") if x]
        bparts = [names[int(x)] if x.isdigit() and int(x) < len(names) else x for x in mb.group(2).split("@") if x]
        bsc = "@".join(bparts); bdn = "::".join(reversed(bparts))
        if "_Retail" in bsc: return "standin"   # GOTCHAS 586: CComponentBase3_Retail and kin are stand-in classes
        if bsc not in scopes and bdn not in rclasses: return "unverified"
    if rn or (tds and mc): return "rtti"
    if sc in scopes: return "pdb_class"
    if sc in dsc: return "descriptive"
    return "unverified"


def vft_proven(sym, addr):
    return vft_basis(sym, addr) in ("rtti", "pdb_class")


def norm(sym):
    """one spelling per address for the compiler's deleting-dtor alias pair: the vector form ??_E is reported as ??_G."""
    return "??_G" + sym[4:] if sym.startswith("??_E") else sym


def complete(sym):
    if sym.startswith("?"): return "@@" in sym and not sym.endswith(("@", "?A0x"))
    return bool(sym)


def resolve_leaf(lf, sp):
    """(spelling, how): a `// Leaf:` line is a full mangled name, a prefix of one, or a plain / C name the grader matches.
    A prefix or plain leaf that matches a table spelling agrees with it; one that matches none leaves the self spelling unmeasured."""
    if not lf: return "", "none"
    lf = norm(lf)
    if lf in sp: return lf, "full"
    # a Leaf cut short inside the signature can still pass complete() (`...@@QAEXPAW4EWeaponClass@@IAB`): a `?` leaf that does not end in
    # `Z` and is a strict prefix of exactly one table spelling is that spelling's prefix (a complete data symbol is no other's prefix)
    if lf.startswith("?") and complete(lf) and not lf.endswith("Z"):
        m = [s for s in sp if s.startswith(lf) and s != lf]
        if len(m) == 1: return m[0], "prefix"
    if lf.startswith("?") and not complete(lf):
        m = [s for s in sp if s.startswith(lf)]
        return (m[0], "prefix") if len(m) == 1 else ("", "prefix_unmatched")
    if lf.startswith("?"): return lf, "full"
    pat = re.compile(r"^[?_@]*" + re.escape(lf.lstrip("_@")) + r"(@|$)")
    m = [s for s in sp if pat.match(s)]
    if len(m) == 1: return m[0], "plain"
    if not sp and re.match(r"^[_@]", lf): return lf, "full"      # a decorated C name with no callers
    return "", "plain_unmatched"


def git(*a):
    return subprocess.run(["git", "-C", ROOT] + list(a), capture_output=True, text=True, errors="replace").stdout


def history(out):
    rows = []
    days = git("log", "--format=%cs %H", "--", "rebuild/oracles/reloc_bindings.tsv").split("\n")
    first = {}
    for l in days:
        if not l.strip(): continue
        d, h = l.split()
        first[d] = h            # log is newest first: the last seen per day is that day's first commit
    pdb = pdb_names()
    for d in sorted(first)[-60:]:
        by = table_spellings(git("show", first[d] + ":rebuild/oracles/reloc_bindings.tsv"))
        multi = [t for t, s in by.items() if len(s) > 1]
        fix = sum(1 for t in multi if sum(1 for x in by[t] if x in pdb) == 1)
        rows.append((d, first[d][:10], len(by), len(multi), fix))
    by = table_spellings(open(P("rebuild", "oracles", "reloc_bindings.tsv"), encoding="utf-8", errors="replace").read())
    multi = [t for t, s in by.items() if len(s) > 1]
    rows.append(("now", git("rev-parse", "--short=10", "HEAD").strip(), len(by), len(multi),
                 sum(1 for t in multi if sum(1 for x in by[t] if x in pdb) == 1)))
    with open(os.path.join(out, "HISTORY.tsv"), "w") as o:
        o.write("date\tcommit\ttable_targets\ttable_split_targets\ttable_split_one_pdb\n")
        for r in rows: o.write("\t".join(map(str, r)) + "\n")
    return rows


AGREED = ("agree_pdb", "agree_std", "agree_descriptive", "agree_proc")
GEN_BASIS = "generated:link-only"   # owner 2026-12-21 (EXTRA_RULES "generated link-only stand-in names"): its own status, never agree_descriptive


def generated_ok(sym, addr):
    """a generated link-only name carries its own address as the `_<addr>` suffix of one identifier (the `<stem>_<addr>` form)"""
    a = addr.lower().replace("0x", "").zfill(8)
    return bool(re.search(r"_%s(?![0-9a-fA-F])" % a, sym, re.I))


def _basis_table(*parts):
    """address -> basis column of an `address symbol basis note` oracle table (descriptive_names / placement_guesses)."""
    out, p = {}, P(*parts)
    if os.path.exists(p):
        for l in open(p, encoding="utf-8").read().splitlines()[1:]:
            f = l.split("\t")
            if len(f) > 2 and f[0].strip(): out.setdefault(f[0].strip().lower().replace("0x", "").zfill(8), f[2].strip())
    return out


def write_names(out, rec, cat):
    """NAMES.tsv (PLAN5 section 5.1): the tracker's record dump in a stable form, one line per measured address sorted by address.
    `symbol` is the canonical spelling (the agreed one; on an open record the self Leaf or the only spelling, else empty), `name` its
    demangled qualified name, `basis` why it holds (pdb / std / proc / funclet, the descriptive or placement table's basis, or `open`),
    `catalog_standin` y where an agreed record's catalog name is still a stand-in (TRUTH X9: the catalog sync lists these)."""
    sys.path.insert(0, os.path.join(ROOT, "tools", "decomp_pipeline", "naming"))
    from msvc_demangle import demangle
    dsc = _basis_table("rebuild", "oracles", "descriptive_names.tsv")
    plc = _basis_table("rebuild", "oracles", "placement_guesses.tsv")
    with open(os.path.join(out, "NAMES.tsv"), "w", encoding="utf-8", newline="\n") as o:
        o.write("address\tsymbol\tname\tstatus\ttier\tpdb_sets\tbasis\tcatalog_standin\n")
        for t in sorted(rec):
            r = rec[t]; st = r["status"]; names = r.get("names") or []
            sym = r.get("pdb_spelling") or (names[0] if len(names) == 1 else "") or r.get("self_leaf") or ""
            if st == "agree_pdb": b = "pdb"
            elif st == "agree_std": b = "funclet" if r.get("kind") == "funclet" else "std"
            elif st == "agree_proc": b = "proc"
            elif st == "agree_descriptive": b = dsc.get(t) or ("placement:" + plc[t] if t in plc else "descriptive")
            elif st == "generated_linkonly": b = GEN_BASIS
            else: b = "open"
            nm = ""
            if sym:
                d = demangle(sym); nm = (d.get("qual") or "") if d.get("ok") else ""
            cs = "y" if st in AGREED and r.get("catalog") and CAT_STANDIN.search(r["catalog"]) else ""
            o.write("\t".join(x.replace("\t", " ") for x in (t, sym, nm, st, r.get("tier") or "", r.get("pdb_sets") or "", b, cs)) + "\n")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=P("rebuild", "candidates", "manual", "naming", "status"))
    ap.add_argument("--history", action="store_true")
    ap.add_argument("--dump-rec", default="", help="write every measured address record as JSON (for naming/order_match.py)")
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    pdb = pdb_names()
    descr = {}
    _dp = P("rebuild", "oracles", "descriptive_names.tsv")
    if os.path.exists(_dp):
        for _l in open(_dp, encoding="utf-8").read().splitlines()[1:]:
            _f = _l.split("\t")
            if len(_f) > 1 and _f[0].strip(): descr[_f[0].strip().lower().replace("0x", "").zfill(8)] = _f[1].strip()
    # owner 2026-11-25 + R-NF440-1: a PDB name placed on one of several byte-identical copies by a best guess (P4B_R13A: the T set is
    # proven by the PDB module, the per-copy order is not) counts as best-guess, not proven. rebuild/oracles/placement_guesses.tsv
    # (address symbol basis note) is read like descriptive_names.tsv.
    _pg = P("rebuild", "oracles", "placement_guesses.tsv")
    if os.path.exists(_pg):
        for _l in open(_pg, encoding="utf-8").read().splitlines()[1:]:
            _f = _l.split("\t")
            if len(_f) > 1 and _f[0].strip(): descr.setdefault(_f[0].strip().lower().replace("0x", "").zfill(8), _f[1].strip())
    genb = {k for k, v in _basis_table("rebuild", "oracles", "descriptive_names.tsv").items() if v.startswith(GEN_BASIS)}
    ent = landed_rows()
    cat = {r[0].lower(): r[1] for r in read_tsv(P("rebuild", "oracles", "auto-re-candidates.tsv"))[1:] if len(r) > 1}
    by = table_spellings(open(P("rebuild", "oracles", "reloc_bindings.tsv"), encoding="utf-8", errors="replace").read())
    global FOLDS
    FOLDS = collections.defaultdict(list)
    _fp = P("rebuild", "oracles", "fold_list.tsv")
    if os.path.exists(_fp):
        for _l in open(_fp, encoding="utf-8").read().splitlines()[1:]:
            _x = _l.split("\t")
            if len(_x) > 2 and _x[0].strip(): FOLDS[_x[0].strip().lower().replace("0x", "").zfill(8)].append((norm(_x[1].strip()), norm(_x[2].strip())))
    leaf = {ad: leaf_of(e["Source"]) for ad, e in ent.items()}
    # the measurement pass (lane_tools/self_symbols.py -> rebuild/oracles/self_symbols.tsv, ROADMAP NF302 Q3): the symbol each landed row's
    # own object defines, read from the grade's own comparison. Trusted only when the grade matched (a DIFFER row may have graded another
    # function); used when the row's Leaf line is not a usable full spelling. Last line per address wins.
    measured, libmeasured = {}, {}
    msp = P("rebuild", "oracles", "self_symbols.tsv")
    if os.path.exists(msp):
        for r in read_tsv(msp)[1:]:
            if len(r) > 2: measured[r[0].lower()] = r[1] if (r[1] and r[2] in ("MATCH", "RELOCATION_MATCH")) else ""
            # a toolchain_library row (lib_verify proved the bytes, no object of ours defines a symbol): the symbol is the one libsig proved
            # at that address, counted only when is_std accepts it (research A1, owner 2026-11-25)
            if len(r) > 2 and r[2] == "LIBRARY_MATCH" and not r[1]:
                ls = lib_symbol_at(r[0])
                if ls and is_std(ls): libmeasured[r[0].lower()] = ls

    _tc = {}
    def toolclaim(t):
        if t not in _tc: _tc[t] = toolchain_claim_symbol(ent[t]["Source"]) if t in ent else ""
        return _tc[t]
    status, rec = {}, {}
    unmeasured = collections.Counter()
    for t in sorted(set(by) | set(ent)):
        sp = {}
        for s, c in by.get(t, {}).items(): sp.setdefault(norm(s), set()).update(c)
        self_leaf, self_how = resolve_leaf(leaf.get(t, ""), sp)
        if t in ent and self_how != "full" and measured.get(t):
            self_leaf, self_how = norm(measured[t]), "full"     # what the object defines (measurement pass)
        elif t in ent and self_how != "full" and libmeasured.get(t):
            # the libsig symbol may be the undecorated export name (D3DX `D3DXFilterTexture` for `_D3DXFilterTexture@16`): read it
            # like a Leaf line so it agrees with the decorated caller spelling instead of splitting from it
            ls, how = resolve_leaf(libmeasured[t], sp)
            self_leaf, self_how = (norm(ls), "full") if ls else (libmeasured[t], "full")
        elif t in ent and self_how != "full" and "3" in R498 and toolclaim(t):
            # R498-3: a toolchain_library row's own claim-line symbol, read like a Leaf line (decorated / undecorated forms agree)
            ls, how = resolve_leaf(toolclaim(t), sp)
            self_leaf, self_how = (norm(ls), "full") if ls else (toolclaim(t), "full")
        if self_leaf in ("_$E1", "_$E2") and measured.get(t) == self_leaf:
            import compiler_locals as locals_
            record = locals_.declaration(ROOT, t, self_leaf)
            if record:
                self_leaf = locals_.pdb_name(record, self_leaf)
        if self_leaf: sp.setdefault(self_leaf, set()).add("self")
        # R498-5 fold list (NF501 pilot): rebuild/oracles/fold_list.tsv `address  kept  folded  evidence`, one line per pair whose two
        # PDB-named bodies were compiled and graded equal at that address (same bytes, same relocation symbols and retail targets): the
        # linker folded them, so the folded spelling counts as the kept one there (as ??_E counts as ??_G).
        for _k, _f in FOLDS.get(t, ()):
            if _f in sp: sp.setdefault(_k, set()).update(sp.pop(_f))
        # The anonymous-namespace tag ?A0x<8 hex>@ is a per-translation-unit hash (from the source path): two rows naming one
        # file-local global or function spell it with different hashes. Merge such spellings (prefer the PDB one, then the
        # registered best guess, then the self) so a hash difference alone is not counted as a split (Codex p29 landing).
        dsym = descr.get(t.lower().replace("0x", "").zfill(8), "")
        for variant, representative in anonymous_aliases(sp, pdb, dsym, self_leaf).items():
            sp.setdefault(representative, set()).update(sp.pop(variant))
        if t in ent and self_how != "full": unmeasured[self_how] += 1
        if not sp:
            status[t] = "unmeasured"
            rec[t] = dict(target=t, status="unmeasured", tier="", landed="y", catalog=cat.get(t, ""), self_leaf=leaf.get(t, ""),
                          pdb_spelling="", klass="", spellings="", n_spellings=0, source=ent.get(t, {}).get("Source", ""))
            continue
        names = sorted(sp)
        # owner 2026-12-15 (PLAN3 decision 4): a ??_7 name whose class RTTI or a PDB name set proves counts as proven, like a PDB name
        pd = [s for s in names if s in pdb] or [s for s in names if vft_proven(s, t)]   # an exact PDB symbol outranks a class-only proof
        vb = None
        if len(names) == 1:
            s = names[0]
            vb = vft_basis(s, t) if s not in pdb else None
            if t.lower().replace("0x", "").zfill(8) in genb and descr.get(t.lower().replace("0x", "").zfill(8)) == s and generated_ok(s, t) and s not in pdb:
                st = "generated_linkonly"  # owner 2026-12-21: before the stand-in test (the form ends in _<addr>), apart from agree_descriptive
            elif descr.get(t.lower().replace("0x", "").zfill(8)) == s and not STANDIN.search(s):
                st = "agree_descriptive"   # registry first: a guessed PDB name must not count as proven (R-NF440-1)
            elif vb == "rtti_other":
                st = "rtti_conflict"       # one vftable spelling, and retail RTTI at this address names another class
            elif vb in ("rtti", "pdb_class"):
                st = "agree_pdb"
            elif vb == "descriptive":
                st = "agree_descriptive"
            elif vb == "standin":
                st = "standin"             # a stand-in class, or a stand-in base in a multiple-inheritance table (GOTCHAS 586)
            else:
                st = "agree_pdb" if s in pdb else ("standin" if (STANDIN.search(s) or ("9" in R498 and address_standin(s, t))) else
                     ("agree_std" if (is_std(s) or (s.startswith("?") and s == lib_proven_at(t))) else "agree_unverified"))
        else:
            st = "split_fixable" if len(pd) == 1 else ("split_pdb_multi" if len(pd) > 1 else "split_unknown")
        cn = cat.get(t, "")
        tier = ""
        if st in ("standin", "split_fixable", "split_unknown"):
            good = pd[0] if len(pd) == 1 else ""
            if st == "split_fixable" and descr.get(t.lower().replace("0x", "").zfill(8)) == good:
                tier = "T3"   # the only PDB spelling is a registry guess: not a known target for caller respells
            elif st == "split_fixable" and (not self_leaf or self_leaf == good):
                tier = "T1"
            elif st == "split_fixable" and self_leaf and access_only(self_leaf, good):
                tier = "T2"
            else:
                tier = "T3"
        elif st == "rtti_conflict":
            tier = "T3"   # a ??_7 whose class retail RTTI contradicts (vft_basis rtti_other)
        elif st in ("agree_pdb",) and cn and CAT_STANDIN.search(cn):
            # T0 (catalog / file rename only) needs the row's own Leaf to confirm the PDB spelling; a row with no Leaf line may
            # still define its stand-in (0x0073D180 / 0x00863090, landing nf295: callers moved, the self row defines
            # CCountedPointer_0073cc90), and a plain / prefix Leaf can resolve onto the PDB spelling while the object defines a stand-in
            # (the AutoTinyVirtualObject DeleteData rows, NF284), so only a full mangled Leaf makes it T0; otherwise a T3 self port.
            st, tier = "catalog_standin", ("T0" if self_leaf and self_leaf in pdb and self_how == "full" else "T3")
        status[t] = st
        good = pd[0] if len(pd) == 1 else ""
        rec[t] = dict(target=t, status=st, tier=tier, landed="y" if t in ent else "n", catalog=cn, self_leaf=self_leaf,
                      pdb_spelling=good, klass=klass(good or self_leaf or (names[0] if names else "")),
                      spellings=" || ".join("%s (%s)" % (s[:160], ",".join(sorted(sp[s])[:6]) + (",..." if len(sp[s]) > 6 else "")) for s in names)[:700],
                      n_spellings=len(names), names=names, source=ent.get(t, {}).get("Source", ""),
                      vft_basis=(vb or "") if len(names) == 1 else ",".join(sorted({vft_basis(x, t) for x in names if vft_scope(x)})),
                      fix=("catalog" if tier == "T0" else "self" if st == "catalog_standin" else fix_kind(good, [x for x in names if x != good]) if good else
                           ("standin" if st == "standin" else "")))

    # Shared names (finish plan route 0, 2026-11-23): one non-PDB, non-std name that is the only spelling of several addresses is at most
    # right once (`AutoTinyCountedHandle::Reset` on 341 addresses, `CTCCarryable_OnKill` on 173), so those rows are stand-ins (T3 identity).
    # A PDB name on several addresses is listed for audit (SHARED_PDB.tsv) and keeps its status: overloads of one name across classes do
    # not share a full mangled name, so a shared full PDB symbol is an identity conflict or an ICF fold to check.
    # Not counted as a second address of a name (NF385 q1 / q6, 2026-11-24): an EH unwind funclet row (its Leaf is its parent
    # function's symbol, sliced at the funclet offset), and a data symbol (storage-class digit after the scope, e.g.
    # ?NullCoord@CScriptThing@@1VC3DVector@@A, whose +offset entries share the base symbol).
    def _not_a_second_address(t2, s2):
        src = ent.get(t2, {}).get("Source", "")
        return "Unwind" in os.path.basename(src) or bool(re.match(r"\?[^@]+@(?:[^@]+@)*@[0-4]", s2))
    single = collections.defaultdict(list)
    for t2, r2 in rec.items():
        if r2["status"] in ("agree_unverified", "agree_std", "agree_pdb") and r2["n_spellings"] == 1:
            s2 = r2["self_leaf"] or r2["pdb_spelling"] or r2["spellings"].split(" (")[0]
            if _not_a_second_address(t2, s2): continue
            single[s2].append(t2)
    # R498-2: a dynamic initializer / atexit thunk self `_$E<n>` (the compiler's TU-local symbol, correct at every address) is done when
    # every datum its row binds is agree_pdb at the datum's own address; a row with no bound datum, or a stand-in datum, stays open.
    e_done = set(); agree_proc = []
    if "2" in R498:
        datums = collections.defaultdict(set)
        for t2, sps in by.items():
            for s2, callers in sps.items():
                if _DATA_SYM.match(s2):
                    for c2 in callers: datums[c2].add(t2)
        # R501-1: the datum-witness sidecar (rebuild/oracles/datum_witnesses.tsv `row  datum_target  symbol  row_sha1`). The table keeps
        # one witness per (symbol, target), so a row whose datum pair is witnessed by another row shows no datum here. A sidecar line
        # lists one datum the row's compiled leaf binds, and every datum of a covered row is listed. A covered row closes only when every
        # listed datum is agree_pdb under that exact symbol. Lines whose hash no longer matches the row's text are ignored (the row changed).
        side = collections.defaultdict(list)
        _sp = P("rebuild", "oracles", "datum_witnesses.tsv")
        if os.path.exists(_sp):
            import hashlib
            _h = {}
            for _l in open(_sp, encoding="utf-8").read().splitlines()[1:]:
                _x = _l.split("\t")
                if len(_x) < 4 or not _x[0].strip(): continue
                _r = _x[0].strip().lower().replace("0x", "").zfill(8)
                if _r not in _h:
                    try:
                        _h[_r] = row_sha1(ent[_r]["Source"])
                    except KeyError:
                        _h[_r] = ""
                if _h[_r] and _h[_r] == _x[3].strip():
                    side[_r].append((_x[1].strip().lower().replace("0x", "").zfill(8), norm(_x[2].strip())))
        # NF502 (R498-2 / R501-4b): the initializer anchor (rebuild/oracles/einit_anchors.tsv `row  kind  egor_object  X  fablewin_object
        # datum_symbol  row_sha1  basis`). A row whose datums are all file-static (VC7.1 C-style `_X`, storage class 3 in its own object,
        # never in the PDB name sets) has no datum line here; it closes when its line's object order placed it on the PDB proc
        # `dynamic initializer for 'X'` (tools anchor502.py: object, size and order in Ego_r, and FableWin), the tracker finds that proc
        # in that object, and in no other object, in BOTH PDB object lists (one name, one place), the line's datum symbol is `_X`, and the row's text hash still matches.
        anch = {}
        anch_proc, proc_datum = {}, {}   # P lines: initializer row -> datum address, and back
        _ap = P("rebuild", "oracles", "einit_anchors.tsv")
        if os.path.exists(_ap):
            import hashlib
            _procs = {}
            for _k, _fn in (("egor", "egor_obj_functions.tsv"), ("fablewin", "fablewin_obj_functions.tsv")):
                _s = collections.defaultdict(set)
                for _l in open(P("ghidra_out", _fn), encoding="utf-8", errors="replace"):
                    _q = _l.rstrip("\n").split("\t")
                    if len(_q) > 5 and "dynamic initializer for '" in _q[5]: _s[_q[5].split("dynamic initializer for '", 1)[1][:-2]].add(_q[0])
                _procs[_k] = _s
            for _l in open(_ap, encoding="utf-8").read().splitlines()[1:]:
                _x = _l.split("\t")
                if len(_x) < 7 or _x[1].strip() != "I": continue
                _r = _x[0].strip().lower().replace("0x", "").zfill(8)
                _hh = row_sha1(ent[_r]["Source"]) if _r in ent else ""
                if not _hh: continue
                _o, _X, _fo, _ds = _x[2], _x[3], _x[4], _x[5].strip()
                if (_hh == _x[6].strip() and _ds == "_" + _X and _procs["egor"].get(_X) == {_o} and _procs["fablewin"].get(_X) == {_fo}
                        and _o.replace("\\", "/").split("/")[-1].lower() == _fo.replace("\\", "/").split("/")[-1].lower()):
                    anch[_r] = _X
            # P4B_TOOLS_PROC (R10): `P` lines, the anonymous-namespace statics; the datum takes agree_proc (proc_anchor_line /
            # proc_anchor_datum, shared with gate step 4p). Fail-closed: only from agree_unverified (a descriptive line keeps it open).
            for _l in open(_ap, encoding="utf-8").read().splitlines()[1:]:
                _x = _l.split("\t")
                if len(_x) < 7 or _x[1].strip() != "P": continue
                _r, _X, _ds, _why = proc_anchor_line(_x, ent)
                if _why: continue
                _d, _why = proc_anchor_datum(_r, _ds, by, datums.get(_r, set()))
                if _why or rec.get(_d, {}).get("status") != "agree_unverified": continue
                if _d in proc_datum: continue   # one anchor per datum
                rec[_d].update(status="agree_proc", tier="", fix=""); status[_d] = "agree_proc"
                proc_datum[_d] = _r; anch_proc[_r] = _d
                agree_proc.append((_d, _r, _X, _x[2].strip(), _x[4].strip(), _ds))
        # NF505 (R505-6, R504-7): the thunks of anchored file-static initializers. thunk -> owner, from einit_thunks.tsv lines whose owner is
        # anchored, whose hash matches the owner now, and whose thunk row is an Option S thin row of that owner (it #includes the owner's file).
        # The thunk address on each line comes from the owner's compiled `push offset _$E2` relocation (einitev505.py), never a body match.
        anch_th = {}
        _cp4 = P("rebuild", "oracles", "einit_thunks.tsv")
        if (anch or anch_proc) and os.path.exists(_cp4):
            for _l in open(_cp4, encoding="utf-8").read().splitlines()[1:]:
                _x = _l.split("\t")
                if len(_x) < 3: continue
                _r4 = _x[0].strip().lower().replace("0x", "").zfill(8); _t4 = _x[1].strip().lower().replace("0x", "").zfill(8)
                if (_r4 not in anch and _r4 not in anch_proc) or _r4 not in ent or _t4 not in ent: continue
                if row_sha1(ent[_r4]["Source"]) != _x[2].strip(): continue
                try:
                    _tt = open(P("rebuild", "src", "compiled", ent[_t4]["Source"]), encoding="utf-8", errors="replace").read()
                except OSError:
                    continue
                if ent[_r4]["Source"] in _COMPILED_INC.findall(re.sub(r"//[^\n]*", "", _tt)): anch_th[_t4] = _r4
        # the Option S thin `_$E2` thunk of a P-anchored initializer: its source is one `#include` of the initializer's file and nothing else
        proc_th = {}
        if anch_proc:
            _src_owner = {ent[_r5]["Source"]: _r5 for _r5 in anch_proc if _r5 in ent}
            _im = includers_map(ent)
            for _t5 in sorted({_y for _s5 in _src_owner for _y in _im.get(_s5, [])}):
                if _t5 in anch_proc: continue
                try:
                    _tt = open(P("rebuild", "src", "compiled", ent[_t5]["Source"]), encoding="utf-8", errors="replace").read()
                except OSError:
                    continue
                _code = [_y.strip() for _y in re.sub(r"//[^\n]*", "", _tt).splitlines() if _y.strip()]
                _inc = _COMPILED_INC.findall(re.sub(r"//[^\n]*", "", _tt))
                if len(_code) == 1 and len(_inc) == 1 and _inc[0] in _src_owner: proc_th[_t5] = _src_owner[_inc[0]]
        def _proc_ok(d, t2):
            # agree_proc counts as agree_pdb only for the datum's own anchored initializer and that initializer's thin thunk
            o = proc_datum.get(d)
            return o is not None and rec.get(d, {}).get("status") == "agree_proc" and o in (t2, proc_th.get(t2), anch_th.get(t2))
        def _agrees(d, s=None):
            r = rec.get(d, {})
            return r.get("status") == "agree_pdb" and (s is None or r.get("pdb_spelling") == s)
        for s2, ts in single.items():
            if not _E_THUNK.match(s2): continue
            for t2 in ts:
                if t2 in side:
                    if all(_agrees(d, s) for d, s in side[t2]):
                        e_done.add(t2); rec[t2].update(status="agree_std", tier="", fix=""); status[t2] = "agree_std"
                    continue
                ds = datums.get(t2, set())
                if not ds and t2 in anch:   # R502-4: the anchor list's admission check certified one file-static datum, X (anchor_witness.py)
                    e_done.add(t2); rec[t2].update(status="agree_std", tier="", fix=""); status[t2] = "agree_std"; continue
                if not ds and t2 in anch_th and anch_th[t2] in anch_proc:   # P4B_TOOLS_PROC: the owner's datum must be agree_proc
                    if _proc_ok(anch_proc[anch_th[t2]], t2):
                        e_done.add(t2); rec[t2].update(status="agree_std", tier="", fix=""); status[t2] = "agree_std"
                    continue
                if not ds and t2 in anch_th:   # R505-6: the thunk of an anchored file-static initializer (Option S thin row on its owner)
                    e_done.add(t2); rec[t2].update(status="agree_std", tier="", fix=""); status[t2] = "agree_std"; continue
                if ds and all(rec.get(d, {}).get("status") == "agree_pdb" or _proc_ok(d, t2) for d in ds):
                    e_done.add(t2); rec[t2].update(status="agree_std", tier="", fix=""); status[t2] = "agree_std"
    # NF502 (R501-2): the chain rule, initializer -> its atexit thunk -> the thunk's datum (rebuild/oracles/einit_thunks.tsv)
    _cp = P("rebuild", "oracles", "einit_thunks.tsv")
    if "2" in R498 and os.path.exists(_cp):
        import hashlib
        _e_selves = {t2 for s2, ts in single.items() if _E_THUNK.match(s2) for t2 in ts}
        for _l in open(_cp, encoding="utf-8").read().splitlines()[1:]:
            _x = _l.split("\t")
            if len(_x) < 3: continue
            _r = _x[0].strip().lower().replace("0x", "").zfill(8); _th = _x[1].strip().lower().replace("0x", "").zfill(8)
            if _r not in _e_selves or _r in e_done or datums.get(_r): continue
            _hh = row_sha1(ent[_r]["Source"]) if _r in ent else ""
            if not _hh: continue
            if _hh == _x[2].strip() and rec.get(_th, {}).get("status") in ("agree_std", "agree_pdb"):
                e_done.add(_r); rec[_r].update(status="agree_std", tier="", fix=""); status[_r] = "agree_std"
    # (PLAN5 P5C_RD_1) `__real@<hex>` is the compiler's COMDAT name of a float (8 hex) / double (16 hex) literal: the name is the value,
    # so it is proven when retail's bytes at the address are that value (FABLE_EXE; without the exe the record stays as it is)
    for t2, r2 in rec.items():
        if r2["status"] == "agree_unverified" and r2.get("n_spellings") == 1:
            m2 = _REAL.match(r2.get("self_leaf") or r2.get("pdb_spelling") or r2.get("spellings", "").split(" (")[0])
            if m2 and _retail_bytes(t2, len(m2.group(1)) // 2) == bytes.fromhex(m2.group(1))[::-1]:
                r2.update(status="agree_std", tier="", fix=""); status[t2] = "agree_std"
    shared_pdb = []
    for s2, ts in single.items():
        # (PLAN5 FILE_STATIC) a file-scope static (datum `_X`, function `?F@@Y..`) that Ego_r and FableWin both list as a module-scope S_LDATA32 / S_LPROC32
        # (rebuild/oracles/file_statics.tsv, plan5 P5C_TOOLS_FS) is a proven name, once per module that keeps it: at no more addresses
        # than either PDB has modules it is not a shared name. A datum spelt `?X@@3..` is an extern declaration, not the static: unproven.
        _fn = _fs_name(s2)
        if _fn in FILE_STATICS and len(ts) <= FILE_STATICS[_fn]:
            for t2 in ts:
                if rec[t2]["status"] in ("agree_unverified", "agree_descriptive", "standin"):
                    rec[t2].update(status="agree_pdb", tier="", fix="file static (%d PDB modules)" % FILE_STATICS[_fn]); status[t2] = "agree_pdb"
            continue
        # (PLAN5 P5C_EP_1) a compiler-numbered per-TU name (`_$E3`, `_$S2`) is numbered per translation unit, so it names
        # nothing by itself and two TUs repeat it legitimately: the record is open (standin) until its datum closes it (e_done ->
        # agree_std above), at one address or at several, and it is never a shared name
        if PER_TU_COMPILER.match(s2):
            for t2 in ts:
                if t2 in e_done or rec[t2]["status"] not in ("agree_unverified", "standin"): continue
                rec[t2].update(status="standin", tier="T3", fix="per-TU compiler name (closes with its datum)"); status[t2] = "standin"
            continue
        if len(ts) < 2: continue
        # R498-4: import thunks of one import through one IAT slot (two import-library objects) are one name at two addresses legitimately
        if "4" in R498 and len(set(import_slot_at(x) for x in ts)) == 1 and import_slot_at(ts[0]): continue
        for t2 in ts:
            if t2 in e_done: continue
            if rec[t2]["status"] == "agree_pdb": shared_pdb.append((s2, t2)); continue
            if rec[t2]["status"] == "agree_std" and s2.startswith("??_"): continue   # compiler-generated thunks fold legitimately
            rec[t2].update(status="standin", tier="T3", fix="shared name (%d addresses)" % len(ts)); status[t2] = "standin"
    with open(os.path.join(a.out, "SHARED_PDB.tsv"), "w") as o:
        o.write("symbol\ttarget\n" + "".join("%s\t%s\n" % x for x in sorted(shared_pdb)))

    # RTTI vftable placement (ghidra_out/labels_rtti_port.tsv, tools/rtti_port_all.py: own-class slots only, ICF-collided addresses dropped):
    # the retail second source for a virtual member's name (finish plan route 0).
    rtti = {}
    for fn in ("labels_rtti_port.tsv", "labels_rtti_port_dtors.tsv"):     # member slots; deleting destructors (tools/rtti_port_dtors.py)
        rp = P("ghidra_out", fn)
        if os.path.exists(rp):
            for r in read_tsv(rp):
                if len(r) > 1: rtti.setdefault(r[0].lower(), r[1])
    # RTTI against the spelling (advisor, 2026-11-23): the retail vftable placement is a retail second source, so a row whose only spelling
    # contradicts it is not done (rtti_conflict, T3 identity), and a row whose RTTI name is not what it spells yet is identified but not
    # emitted (rtti_identified: the name is known; the code still has to define it, e.g. the deleting destructors' ctor-TU ports).
    for t2, r2 in rec.items():
        r2["rtti"] = rn = rtti.get(t2, "")
        if not rn or rn in r2.get("names", ()): continue   # full spellings (the spellings column is truncated)
        # deleting destructors: the CLASS comes from the RTTI slot, the KIND (??_G scalar / ??_E vector) from the retail body, which the
        # grade enforces (owner question 2026-11-23, advisor ruling): ??_G and ??_E of the same class and tail agree here
        if rn[:4] in ("??_G", "??_E") and any(x[:4] in ("??_G", "??_E") and x[4:] == rn[4:] for x in r2.get("names", ())): continue
        if r2["status"] in ("agree_pdb", "agree_std"):
            r2.update(status="rtti_conflict", tier="T3", fix="RTTI names " + rn[:80]); status[t2] = "rtti_conflict"
        elif r2["status"] in ("agree_unverified", "agree_descriptive", "generated_linkonly", "standin", "split_unknown"):
            r2.update(status="rtti_identified", tier="T3", fix="emit " + rn[:80]); status[t2] = "rtti_identified"
    # RP-1 (PLAN2, coordinator via the advisor, 2026-11-30): an EH unwind funclet or __ehhandler thin row has no public symbol of its own
    # (0 `__ehhandler$` / `__unwindfunclet$` names in the three PDB sets); VC7.1 emits it in the parent's TU and the row only includes
    # the parent's source. Such a row is done (agree_std, kind funclet) when its parent is closed (agree_pdb / agree_std /
    # agree_descriptive); otherwise it stays open and closes with its parent. The parent comes from the row's header comment
    # `(parent @ 0x...)` and must be the row the include names. Counted on its own SUMMARY line.
    _fl_head = re.compile(r"^// EH (?:unwind )?funclet @ 0x[0-9A-Fa-f]+\b[^\n]*(?:\n//[^\n]*)*?\(parent @ 0x([0-9A-Fa-f]+)\)")
    funclet_done = []
    for t2, r2 in rec.items():
        e2 = ent.get(t2)
        if not e2 or r2["status"] in ("agree_pdb", "agree_std"): continue
        try:
            with open(P("rebuild", "src", "compiled", e2["Source"]), encoding="utf-8", errors="replace") as fh: txt = fh.read()
        except OSError:
            continue
        m = _fl_head.match(txt)
        if not m: continue
        code_lines = [x.strip() for x in re.sub(r"//[^\n]*", "", txt).splitlines() if x.strip()]
        incs = _COMPILED_INC.findall(re.sub(r"//[^\n]*", "", txt))
        if len(code_lines) != 1 or len(incs) != 1: continue      # thin: one #include of the parent, nothing else
        par = m.group(1).lower().zfill(8)
        if par not in ent or os.path.normpath(incs[0]) != os.path.normpath(ent[par]["Source"]): continue
        if rec.get(par, {}).get("status") in ("agree_pdb", "agree_std", "agree_descriptive"):
            r2.update(status="agree_std", tier="", fix="", kind="funclet"); status[t2] = "agree_std"; funclet_done.append((t2, par))
    with open(os.path.join(a.out, "FUNCLETS_DONE.tsv"), "w") as o:
        o.write("funclet\tparent\n" + "".join("%s\t%s\n" % x for x in sorted(funclet_done)))
    # One-PDB note (owner 2026-11-30): every agree_pdb record names the PDB sets that hold its spelling; one-set rows are listed in
    # ONE_PDB.tsv with whether a landed row other than the address itself witnesses a binding of that spelling (a retail call site).
    psets = pdb_sets(); one_pdb = []
    for t2, r2 in rec.items():
        if r2["status"] != "agree_pdb": continue
        s2 = r2.get("pdb_spelling") or (r2.get("names") or [""])[0]
        ss = psets.get(s2, frozenset()) or FILE_STATIC_SETS.get(_fs_name(s2) or "", frozenset()) \
             or LOCAL_STATICS.get(_ls_key(s2), frozenset())   # a file static's sets (FILE_STATIC), a local static's (LOCAL_STATIC)
        r2["pdb_sets"] = ",".join(sorted(ss))
        if len(ss) == 1:
            other = any(w != t2 for w in by.get(t2, {}).get(s2, ()))
            one_pdb.append((t2, next(iter(ss)), "y" if other else "n", s2))
    with open(os.path.join(a.out, "ONE_PDB.tsv"), "w") as o:
        o.write("address\tset\twitnessed_by_other_row\tsymbol\n")
        for x in sorted(one_pdb): o.write("\t".join(x) + "\n")
    # P4B_TOOLS_PROC (R10; coordinator 2026-12-16: done, counted apart): the agree_proc datums and the line that proves each
    with open(os.path.join(a.out, "AGREE_PROC.tsv"), "w") as o:
        o.write("address\tinitializer_row\tX\tegor_object\tfablewin_object\tsymbol_hash_stripped\n")
        for x in sorted(agree_proc): o.write("\t".join(x) + "\n")
    write_names(a.out, rec, cat)
    cols = ["target", "status", "tier", "fix", "klass", "n_spellings", "pdb_spelling", "self_leaf", "landed", "catalog", "source", "spellings", "rtti"]
    if a.dump_rec:
        import json as _json
        with open(a.dump_rec, "w") as _f: _json.dump(rec, _f)
    openst = ("standin", "split_fixable", "split_unknown", "split_pdb_multi", "catalog_standin", "rtti_conflict", "rtti_identified")
    with open(os.path.join(a.out, "OPEN.tsv"), "w") as o:
        o.write("\t".join(cols) + "\n")
        for t in sorted(rec, key=lambda t: (rec[t]["tier"] or "T9", rec[t]["status"], rec[t]["klass"], t)):
            if rec[t]["status"] in openst: o.write("\t".join(str(rec[t][c]) for c in cols) + "\n")

    # batches: tier x class, with the binder rows a T1 batch would touch
    bat = collections.defaultdict(list)
    for t, r in rec.items():
        if r["tier"]: bat[(r["tier"], r["fix"] or "-", r["klass"] or "(none)")].append(t)
    with open(os.path.join(a.out, "BATCHES.tsv"), "w") as o:
        o.write("tier\tfix\tklass\tn_targets\tn_rows_touched\theader\ttargets\n")
        for (tier, fx, k), ts in sorted(bat.items(), key=lambda kv: (kv[0][0], FIXORDER.get(kv[0][1], 9), -len(kv[1]), kv[0][2])):
            rows = set()
            for t in ts:
                for s, c in by.get(t, {}).items():
                    if s != rec[t]["pdb_spelling"]: rows |= c
                if tier != "T1" and t in ent: rows.add(t)
            hdr = "engine/%s.h" % k if k and os.path.exists(P("rebuild", "include", "engine", k + ".h")) else ""
            o.write("\t".join([tier, fx, k, str(len(ts)), str(len(rows)), hdr, " ".join(sorted(ts)[:200])]) + "\n")

    # queue lines in NAME_FIXES shape: <tag> <0xADDR...> <?mangled correct symbol> ...
    qs = collections.Counter()
    qpath = P("rebuild", "candidates", "manual", "naming", "NAME_FIXES_QUEUE.tsv")
    with open(os.path.join(a.out, "QUEUE_STATUS.tsv"), "w") as o:
        o.write("line\ttag\taddress\tcorrect_symbol\tstatus\tother_spellings\n")
        for i, f in enumerate(read_tsv(qpath), 1):
            if len(f) < 3: continue
            m = re.match(r"^\s*(?:0x)?([0-9A-Fa-f]{8})\b", f[1])
            sym = f[2].split()[0] if f[2].strip() else ""
            if not m or not sym.startswith("?"):
                qs["untracked"] += 1; continue
            t = m.group(1).lower()
            # the row's own name is the resolved self symbol, not the raw Leaf text (RN75-2); ??_E reads as ??_G as everywhere else here
            sp = {norm(x) for x in list(by.get(t, {})) + [leaf.get(t) and (rec.get(t, {}).get("self_leaf") or leaf[t])] if x}
            st = "closed" if sp == {norm(sym)} else ("partial" if norm(sym) in sp else ("open" if sp else "no_binding"))
            qs[st] += 1
            o.write("\t".join([str(i), f[0], t, sym, st, " || ".join(sorted(sp - {norm(sym)}))[:400]]) + "\n")

    c = collections.Counter(status.values())
    tiers = collections.Counter(r["tier"] for r in rec.values() if r["tier"])
    hist = history(a.out) if a.history else []
    total = len(rec)
    done = c["agree_pdb"] + c["agree_std"] + c["agree_proc"]
    with open(os.path.join(a.out, "SUMMARY.md"), "w") as o:
        o.write("# Naming status (generated by `tools/decomp_pipeline/naming_status.py`; do not edit)\n\n")
        o.write("Commit: `%s`. Every retail address the landed code names: the table's caller spellings plus each landed row's own "
                "`// Leaf:` (rows without a Leaf line contribute callers only). Name agreement and PDB membership are by name, "
                "not body; an agent's object-level census stays the proof.\n\n" % git("rev-parse", "--short=10", "HEAD").strip())
        o.write("| Status | Addresses | Share | Meaning |\n|---|---:|---:|---|\n")
        mean = dict(agree_pdb="one spelling, a PDB name: done", agree_std="one spelling, std / compiler / C name: done",
                    agree_unverified="one spelling, not a PDB name, no stand-in marker: check later",
                    agree_descriptive="one spelling, a best-guess name listed in descriptive_names.tsv (no second source exists; owner 2026-11-25)",
                    catalog_standin="callers agree on the PDB name, catalog / file name is a stand-in (T0 when the row's own Leaf confirms it, else T3 self)",
                    standin="one spelling with a stand-in marker: open", split_fixable="2+ spellings, one PDB name: open, target known",
                    split_pdb_multi="2+ PDB names at one address: ruling", split_unknown="2+ spellings, no PDB name: open, research")
        mean["agree_proc"] = ("one spelling, an anonymous-namespace static whose initializer both PDBs place by object and order (R10, "
                              "einit_anchors `P` line, `AGREE_PROC.tsv`): done, counted apart")
        mean["generated_linkonly"] = ("one spelling, a generated link-only stand-in `<stem>_<addr>` (descriptive_names.tsv basis `generated:link-only`, "
                                      "owner 2026-12-21): links, no name evidence; not named, not done, counted apart")
        mean["unmeasured"] = "landed row, no caller binding and no usable mangled Leaf line: not measured"
        mean["rtti_conflict"] = "one spelling, but the retail RTTI vftable placement names another symbol: open, identity"
        mean["rtti_identified"] = "the retail RTTI placement names it; the code does not define that name yet: identified, emission open"
        for k in ["agree_pdb", "agree_std", "agree_proc", "agree_descriptive", "generated_linkonly", "agree_unverified", "catalog_standin", "standin", "split_fixable", "split_pdb_multi", "split_unknown",
                  "rtti_conflict", "rtti_identified", "unmeasured"]:
            o.write("| %s | %d | %.2f%% | %s |\n" % (k, c[k], 100.0 * c[k] / max(total, 1), mean[k]))
        o.write("| **total** | **%d** | | done (agree_pdb + agree_std + agree_proc): **%d (%.2f%%)**; named incl. best-guess (+ agree_descriptive): **%d (%.2f%%)** |\n\n" % (total, done, 100.0 * done / max(total, 1), done + c["agree_descriptive"], 100.0 * (done + c["agree_descriptive"]) / max(total, 1)))
        o.write("agree_std includes %d EH funclet thin rows closed with their parent (RP-1, `FUNCLETS_DONE.tsv`); a funclet whose parent is "
                "open stays open.\n\n" % len(funclet_done))
        nset = collections.Counter(len(r["pdb_sets"].split(",")) if r.get("pdb_sets") else 0 for r in rec.values() if r["status"] == "agree_pdb")
        oneby = collections.Counter(x[1] for x in one_pdb); onew = sum(1 for x in one_pdb if x[2] == "n")
        o.write("agree_pdb by the number of PDB sets holding the spelling (owner 2026-11-30: a one-PDB name is used and noted, "
                "`ONE_PDB.tsv`): 3 sets %d, 2 sets %d, 1 set %d (%s), 0 sets %d; one-set without a binding witnessed by another row: %d.\n\n" %
                (nset[3], nset[2], nset[1], ", ".join("%s %d" % kv for kv in sorted(oneby.items())), nset[0], onew))
        o.write("| Tier | Open addresses | Batches (by class) | What the fix touches |\n|---|---:|---:|---|\n")
        tm = dict(T0="catalog / file rename only, no compile", T1="callers' spellings only (the row already defines the PDB name, or there is no landed row)",
                  T2="the row's own leaf, access / virtual / const letters only (zero line delta)",
                  T3="a unit: self rename, port, vtable, fold, data target, research")
        for k in ["T0", "T1", "T2", "T3"]:
            o.write("| %s | %d | %d | %s |\n" % (k, tiers[k], sum(1 for (tt, _f, _k) in bat if tt == k), tm[k]))
        fx = collections.Counter((r["tier"], r["fix"]) for r in rec.values() if r["tier"] in ("T1", "T2"))
        o.write("\nT1 / T2 by fix kind (`access` = access / virtual / const letters only; `standin_alias` = a stand-in name; "
                "`signature` = same name and scope, other types; `other`): " +
                ", ".join("%s %s %d" % (a_, b_, n) for (a_, b_), n in sorted(fx.items())) + ".\n")
        o.write("\nLanded rows whose own Leaf could not be read as a full spelling: " + ", ".join("%s %d" % kv for kv in sorted(unmeasured.items())) +
                " (`none` = no Leaf line; `prefix` / `plain` matched one caller spelling and count as agreeing; `*_unmatched` = self spelling unknown).\n")
        o.write("\nQueue lines in NAME_FIXES shape (`QUEUE_STATUS.tsv`): " + ", ".join("%s %d" % kv for kv in sorted(qs.items())) +
                ". Free-text lines are `untracked`; new coordinator lines go one address per line in that shape.\n")
        if hist:
            o.write("\nTrend (`HISTORY.tsv`, table-only split targets at each day's first commit; comparable over time, lower than "
                    "the split counts above because self leaves are not included):\n\n| Date | Split targets | One PDB name |\n|---|---:|---:|\n")
            for r in hist[-14:]: o.write("| %s | %d | %d |\n" % (r[0], r[3], r[4]))
        o.write("\nFiles: `OPEN.tsv` (every open address, sorted by tier, status, class), `BATCHES.tsv` (tier x class, rows touched, "
                "shared header if any), `QUEUE_STATUS.tsv`, `HISTORY.tsv`.\n")
    print("total", total, dict(c), "tiers", dict(tiers), "queue", dict(qs))


if __name__ == "__main__":
    main()
