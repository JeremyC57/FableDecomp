#!/usr/bin/env python3
"""s_unit_check.py [repo_root] [--objdir DIR] [--quiet]: check every option S unit in the catalog (post-landing baseline).

Option S (owner ruling, advisor decision 2026-11-24; pilot NF376, tool NF379): one retail translation unit serves several catalog addresses.
The OWNER row's Source holds every body; each other member is a THIN row whose Source is only comments, its own `// Leaf: <full symbol>`
and `#include "../src/compiled/<owner Source>"` (the EH-funclet / 0x00B2AB10 shape), with its own catalog entry, TestSource and oracle.
A thin row is an S member when its text says `Option S`. Per unit (owner + members) one line:
  OK    every check passed;
  FAIL  with the reasons:
    - the include target is missing, is not the Source of a catalog row, or is itself thin (one level only);
    - CompilerFlags / Compiler differ from the owner's (one object, one flag set);
    - a member's or the owner's `// Leaf:` is missing or not a full mangled symbol (`?...`);
    - an EXPLICIT member (its function is written in the owner, `Scope::Name(` / `Name(`) is not in retail address order in the owner text;
    - with --objdir: a member's Leaf is not a defined (DEF) symbol of the unit object (DIR/<addr>.obj, or DIR/<a:2>/<a2:4>/<a>/<a>.obj as
      land_scripted / vland leave them; any member's object will do, they are the same TU). A unit with no object there is reported
      `DEF not checked`, not failed.
  Members the owner text does not spell (compiler-emitted: ??_G / ??_E, an implicit or inline-from-header ??0 / ??1 / ??4, template
  instances) are listed as `implicit` on the line. They have no text position, so the order check skips them, and without --objdir they
  are NOT verified (the summary counts them); with --objdir they must be DEF symbols of the unit object.
A member the owner defines inline / FABLE_FORCEINLINE (R506-1) is implicit too; without --objdir its unit prints UNCHK, never OK.
Exit status 1 when any unit FAILs (a gate), else 0. The summary line: `s units: N checked, M failed, U unchecked, I implicit members (V verified)`."""
import os, re, sys, subprocess
ANON_HASH = re.compile(r"\?A0x[0-9a-f]{8}")   # anonymous-namespace hash (verify_and_land.ANON_HASH)
args = [a for a in sys.argv[1:] if not a.startswith("--")]
root = args[0] if args else "."
objdir = sys.argv[sys.argv.index("--objdir") + 1] if "--objdir" in sys.argv else None
if objdir and objdir in args: args.remove(objdir); root = args[0] if args else "."
quiet = "--quiet" in sys.argv
comp = os.path.join(root, "rebuild", "src", "compiled")
ps = open(os.path.join(root, "rebuild", "build_candidates.ps1"), encoding="utf-8-sig", errors="replace").read()
ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if kv.get("Address") and kv.get("Source"): ent[kv["Address"].lower().replace("0x", "")] = kv
by_src = {}
for a, kv in ent.items(): by_src.setdefault(kv["Source"], []).append(a)
INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"\.\./src/compiled/([^"]+)"', re.M)
def text(src):
    try: return open(os.path.join(comp, src), encoding="utf-8", errors="replace").read()
    except OSError: return None
def code_of(t): return re.sub(r"//[^\n]*", "", t or "")
def thin(t):
    c = code_of(t); m = INC.findall(c)
    return m[0] if len(m) == 1 and not re.sub(r'#[ \t]*include[ \t]+"[^"]+"', "", c).strip() else None
def _code(t):
    """comment-stripped text (`//` and `/* */`), string literals kept: the extern "C" read only looks at code."""
    return re.sub(r"/\*.*?\*/", " ", re.sub(r"//[^\n]*", "", t or ""), flags=re.S)
_NOT_TYPE = {"return", "else", "case", "do", "goto", "throw", "new", "delete", "sizeof"}
def externc(name, t):
    """NF510 (F509-1): `name` has C linkage in owner text t when, in its code (comments stripped), it is declared or defined after
    `extern "C"` in one declaration (`extern "C" T __stdcall name(`), or declared / defined inside an `extern "C" { ... }` block (braces
    matched; a declarator `T name(` / `__stdcall name(`, so a call such as `x = name(...)` or `return name(...)` does not count)."""
    c = _code(t); nm = r"\b" + re.escape(name) + r"\s*\("
    if re.search(r'extern\s+"C"[^;{}]*' + nm, c): return True
    for m in re.finditer(r'extern\s+"C"\s*\{', c):
        d, i = 1, m.end()
        while i < len(c) and d:
            d += {"{": 1, "}": -1}.get(c[i], 0); i += 1
        for d2 in re.finditer(r"\b(\w+)\s*\**\s*" + nm, c[m.end():i]):   # a declarator (`T __stdcall name(`), not a call
            if d2.group(1) not in _NOT_TYPE: return True
    return False
def leaf(t):
    m = re.search(r"^//\s*Leaf:\s*(\S+)", t or "", re.M); return m.group(1) if m else ""
OPS = {"4": "operator=", "8": "operator==", "9": "operator!=", "A": "operator[]", "R": "operator()", "M": "operator<", "H": "operator+",
       "G": "operator-", "D": "operator*", "K": "operator/", "Y": "operator+=", "Z": "operator-=", "C": "operator->", "2": "operator new",
       "3": "operator delete"}
def spelled(sym):
    """(regex of the definition in source, label) for a mangled symbol the owner can spell, else None (compiler-emitted / template).
    A spelling after `.` or `->` is a call (`this->X::~X()`), not a definition (NF470 r470b, 2026-11-26)."""
    if sym.startswith("??_") or "?$" in sym: return None                     # ??_G / ??_E / ??_7 ..., template instances
    m = re.match(r"\?\?([0-9A-Z])([A-Za-z_]\w*)@((?:[A-Za-z_]\w*@)*)@", sym)
    if m:                                                                     # ??0 / ??1 / operators: innermost scope is the class
        code, first, rest = m.groups()
        if code in "01":
            cls = first; nm = ("~" if code == "1" else "") + cls
        elif code in OPS:
            scopes = [first] + [s for s in rest.split("@") if s]
            cls = scopes[0]; nm = OPS[code]
        else: return None
        return r"(?<![\w:~.>])" + re.escape(cls) + r"\s*::\s*" + re.escape(nm) + r"\s*\(", f"{cls}::{nm}"
    m = re.match(r"\?([A-Za-z_]\w*)@((?:[A-Za-z_]\w*@)*)@", sym)
    if not m: return None
    name, scopes = m.group(1), [s for s in m.group(2).split("@") if s]
    if scopes:                                                                # member or namespace function: Class::Name(
        return r"(?<![\w:.>])" + re.escape(scopes[0]) + r"\s*::\s*" + re.escape(name) + r"\s*\(", f"{scopes[0]}::{name}"
    return r"(?<![\w:.>])" + re.escape(name) + r"\s*\(", name                  # free function: its first spelling
def defs(obj):
    try: out = subprocess.run([os.environ.get("FABLE_OBJDUMP", "objdump"), "-t", obj], capture_output=True, text=True).stdout
    except OSError: return None
    s = set()
    for l in out.splitlines():
        m = re.search(r"\(sec\s+(-?\d+)\).*\(scl\s+(\d+)\)\s+\(nx\s+\d+\)\s+0x[0-9a-f]+\s+(\S+)$", l)
        if m and int(m.group(1)) > 0 and m.group(2) in ("2", "3"): s.add(m.group(3))
    return s
def is_def(lf, ds):
    """lf is a DEF symbol of the object: exactly; or with the anonymous-namespace `?A0x<8 hex>` hash wildcarded (it depends on the build
    path; verify_and_land.anon_norm, EXTRA_RULES l.451, RN67-5); or, for a Leaf in the prefix form `...@?A0x` (GOTCHAS beh40), a DEF cut
    at its first hash, as land_scripted's landing check."""
    if lf in ds: return True
    if ANON_HASH.sub("?A0x", lf) in {ANON_HASH.sub("?A0x", d) for d in ds}: return True
    return lf.endswith("?A0x") and any(re.sub(r"(\?A0x)[0-9a-f]{8}.*", r"\1", d) == lf for d in ds)
def unit_obj(rows):
    if not objdir: return None
    for a in rows:
        for p in (os.path.join(objdir, a + ".obj"), os.path.join(objdir, a[:2], a[2:4], a, a + ".obj")):
            if os.path.exists(p): return p
    return None
units = {}
for a, kv in sorted(ent.items()):
    t = text(kv["Source"])
    if not t or "Option S" not in t: continue
    own = thin(t)
    if own: units.setdefault(own, []).append(a)
n = bad = n_impl = n_ver = n_unchk = 0
for own, mem in sorted(units.items()):
    n += 1; why = []; impl = []; inl = []
    owners = by_src.get(own, []); ot = text(own)
    if ot is None: why.append("owner file missing")
    elif not owners: why.append("owner is not a catalog Source")
    elif thin(ot): why.append("owner is itself thin")
    o = owners[0] if owners else None
    rows = ([o] if o else []) + mem
    for a in mem:
        for k in ("CompilerFlags", "Compiler"):
            if o and ent[a].get(k, "") != ent[o].get(k, ""): why.append(f"{a} {k} {ent[a].get(k, '')!r} != owner {ent[o].get(k, '')!r}")
    oc = code_of(ot); pos = []
    obj = unit_obj(rows); ds = defs(obj) if obj else None
    defnote = "" if not objdir else (" (objects: DEF checked)" if ds is not None else " (no object under --objdir: DEF not checked)")
    for a in rows:
        lf = leaf(text(ent[a]["Source"]))
        # `_$E<n>`: the compiler's dynamic-initializer symbol is complete (one per object). An extern "C" function's decorated
        # name is complete too when the owner declares it extern "C" (`_name` __cdecl, `_name@N` __stdcall, `@name@N` __fastcall;
        # 0x00C6B260 _salFrameFloatToInt, 2026-11-29).
        cname = re.fullmatch(r"[_@]([A-Za-z_][A-Za-z0-9_]*)(@\d+)?", lf)
        cdecl = bool(cname) and externc(cname.group(1), ot)
        if not (lf.startswith("?") or re.fullmatch(r"_\$E\d+", lf) or cdecl):
            why.append(f"{a} leaf {lf!r} is not a full symbol"); continue
        # An anonymous namespace's `?A0x<8 hex>` hash depends on the build path: is_def wildcards it, or takes the `?A0x` prefix Leaf
        # (RN67-5, 2026-12-08). Any other difference still fails.
        if ds is not None and not is_def(lf, ds):
            why.append(f"{a} leaf not defined in the unit object")
        sp = spelled(lf)
        m = re.search(sp[0], oc) if sp else None
        # R506-1 (NF506, 2026-11-29): a member the owner defines as an inline / FABLE_FORCEINLINE out-of-line copy is a pick-any COMDAT
        # the compiler places, not a text-order body: it is implicit, and it is verified only by its DEF in the unit object (--objdir).
        if m and a != o:
            _ls = oc.rfind("\n", 0, m.start()) + 1
            if re.search(r"\b(?:FABLE_FORCEINLINE|__forceinline|inline|__inline)\b", oc[_ls:m.start()]): m = None; inl.append(a)
        if not m:
            impl.append(a); n_impl += 1; n_ver += ds is not None and is_def(lf, ds)
            continue
        pos.append((int(a, 16), m.start(), a))
    if [p[2] for p in sorted(pos)] != [p[2] for p in sorted(pos, key=lambda p: p[1])]:
        why.append("owner text order " + " ".join(p[2] for p in sorted(pos, key=lambda p: p[1])) + " is not retail address order")
    unchk = bool(inl) and ds is None and not why   # an inline member with no object to check it in is never an OK
    bad += bool(why); n_unchk += unchk
    if not quiet or why or unchk:
        print(("FAIL " if why else "UNCHK " if unchk else "OK   ") + f"owner {o} {own} members {' '.join(mem)}"
              + (f" implicit {' '.join(impl)}{' (DEF ok)' if ds is not None else ' (not verified)'}" if impl else "") + defnote
              + ("" if not why else " :: " + "; ".join(why)))
print(f"s units: {n} checked, {bad} failed, {n_unchk} unchecked (inline members, no --objdir), {n_impl} implicit members ({n_ver} verified)")
sys.exit(1 if bad else 0)
