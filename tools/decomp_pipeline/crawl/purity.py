#!/usr/bin/env python3
"""Single source of truth for "is this landed source a genuine reconstruction?".

The policy this grader implements is docs/pipeline/ASM_RULES.md (owner-confirmed 2026-11-05). The in-row `__asm`
allowance described below is being retired by that rule: new rows reach asm only through a shared helper header.

A source is NOT genuine if it is hand-written machine code in any form:
  * `__declspec(naked)` + `_emit <byte>` byte bakes, and
  * `__declspec(naked)` / `__asm` blocks written with real mnemonics.

The second form was invisible to the original `_emit`-only check, which under-counted
the remaining work by ~585 functions. Both are byte-exact oracles at best, not faithful
compiler-emitted reconstructions -- see the byte-purity policy.

A bare `__asm` inside otherwise-real C++ (e.g. a single `__asm int 3`) still counts as
non-genuine here: any hand-written instruction stream is a purity debt.

Retired for row sources (owner, 2026-11-05, docs/pipeline/ASM_RULES.md): `classify` grades every row that spells `__asm` /
`naked` as `naked_asm`; the evidence rule below now applies to the shared helper headers only (`_helper_header`), which a
row reaches through its #includes (`_helper_grade`, below). The 2026-10-24 text, kept for the header rule:
One exception (owner, 2026-10-24; evidence rule 2026-10-27): where retail itself ran inline assembly --
an instruction or shape VC7.1 cannot emit from C or C++ (`rdtsc`, a bare `fistp dword`, an
`fnstcw`/`fldcw` rounding switch, `cpuid`, a hand SIMD kernel, a published `_X86_` asm block) -- the
original source had an `__asm` statement too, and reproducing it is reconstruction, not a bake. Such a
source is `retail_asm` when:
  * it carries a `// Retail-asm: <evidence>` line that cites at least one retail address (0x00......)
    and names at least one instruction that its `__asm` code contains (the evidence ties the block to
    retail bytes, and the grader's byte match proves the block reproduces them);
  * it has no `naked` and no `_emit` (the function's prologue and epilogue stay compiler-emitted) -- except a shared
    helper header with a `// Retail-asm-function:` line (ASM_RULES "Whole-function asm helpers", 2026-11-18);
  * no `__asm` statement returns (`ret`/`retn`/`iret`): the function exits through C++.
There is no instruction-count cap and branches inside the block are allowed (owner, 2026-10-27: a fixed
cap is arbitrary when retail is proven to run a longer block). The old 8-instruction / no-branch rule
excluded proven original code such as the 10-instruction fnstcw/fldcw ceil/floor block and the
published DirectShow wxutil.h EnlargedUnsignedDivide.

Second exception (owner, 2026-10-30): bytes the linker copied from a prebuilt toolchain library (a VC7.1 CRT
object such as msvcrt.lib's sehprolg.obj, or the `jmp [__imp_X]` thunk it synthesises for an import-library
member) are not Fable source at all; the project links the same library instead of reconstructing them. Such
a landed file is `toolchain_library` when:
  * it carries `// Toolchain-library: <lib>(<member>) <symbol> -- <n> bytes verified against Fable.exe 0x<ADDR>`
    (reproduced by tools/decomp_pipeline/libsig/lib_verify.py; docs/pipeline/LIBRARY_SIGNATURES.md);
  * it has no function body (no `{` outside comments and string literals: declarations only) and no
    `__asm`, `naked` or `_emit` anywhere.
It counts with the genuine rows (the bytes are the toolchain's, the build links them), and is checked before
the asm rules so the two never overlap.
The same grade covers third-party vendor code retail compiled from unmodified source (owner direction 2026-11-08: zlib
1.2.1, LZO 1.08, libogg 1.1.1, libvorbis 1.0.1): the stub carries
  `// Vendor-library: <tag>(<file.c>) <symbol> -- <n> bytes verified against Fable.exe 0x<ADDR>`
instead, <tag> a row of tools/decomp_pipeline/libsig/vendor_libs.tsv (version, fetch URL + sha256, flags), and
lib_verify.py rebuilds the TU from that source with those flags. tools/landed_metrics.py reports these rows apart
(`vendor_library`). A hand-written row that the vendor build also proves keeps its body and grade (`genuine`) and
carries the same claim as `// Vendor-proof:` (provenance only; `vendor_source` in the metrics).

Shared helper headers (owner, 2026-11-03: "clean C++ for a port; identical logic; asm only where retail itself ran it"):
a retail inline-asm helper lives in one header (rebuild/include/engine/GFFloatToLongNear.h, ...) with the byte-matching
`__forceinline` asm body and a FABLE_PORTABLE C++ twin, and the rows call it with no `__asm` of their own. Such a row
still runs retail asm, so it must not read as `genuine`. A helper header declares itself with
`// Retail-asm-helper: <Name>[, <Name>...]` next to its `// Retail-asm:` evidence. `classify(text)` follows the row's
quoted / angle `#include`s (recursively, through FABLE_HDR_OVERLAY then rebuild/include) and, when the row's code calls
a declared helper (the name as an identifier: a call, or `&Name` to emit the out-of-line copy), grades it:
  * `retail_asm` when the helper header itself passes the evidence rule above (address + one of its instructions, no
    naked/_emit/ret) AND the row keeps its own `// Retail-asm:` line citing a retail address (where retail runs the
    block in this function) and naming one instruction of the called helpers' asm;
  * `naked_asm` otherwise (an undocumented asm caller is a purity debt like an undocumented asm block).
A row that includes a helper header but never calls a helper stays `genuine`. An Option S thin row (2026-11-29) spells no call
itself: when it keeps its own `// Retail-asm:` line, the helper calls of the owner TU it includes (`../src/compiled/...`) count
for it; without that line it stays `genuine` (the owner TU may hold asm-free functions). Limitation: a helper reached only through
an inline function of another header (the row never spells the helper's name) is not seen.
"""
import os
import re
from pathlib import Path

MARKERS = ("_emit", "__declspec(naked)", "declspec(naked)", "__asm")
# `_emit` as a token, not inside an identifier (row 0x007C4430's local `ptc_emitter` is plain C++).
_EMIT = re.compile(r"(?<![A-Za-z0-9_])_emit(?![A-Za-z0-9_])")
RETAIL_ASM_TAG = "// Retail-asm:"
RETAIL_ASM_MAX = None   # no cap (owner, 2026-10-27); kept for callers that import the name
_EXIT = re.compile(r"^\s*(ret|retn|retf|iret|iretd)\b", re.I)
_VA = re.compile(r"\b0x0*[4-9a-fA-F][0-9a-fA-F]{5}\b")


def _asm_instructions(text):
    """The instructions inside every `__asm` statement or block (comments stripped)."""
    code = re.sub(r"//[^\n]*", "", text)
    out = []
    for m in re.finditer(r"__asm\s*\{(.*?)\}", code, re.S):
        out += [l.strip() for l in re.split(r"[\n;]", m.group(1)) if l.strip()]
    for m in re.finditer(r"__asm\s+(?!\{)([^\n{}]+)", code):
        out += [p.strip() for p in m.group(1).split("__asm") if p.strip()]
    return out


def _evidence(text):
    return " ".join(l.split(RETAIL_ASM_TAG, 1)[1] for l in text.splitlines() if RETAIL_ASM_TAG in l)


RETAIL_ASM_FUNCTION_TAG = "// Retail-asm-function:"


def _whole_function(text):
    """A helper header whose routine the original wrote entirely in assembler (no compiler prologue / epilogue): it may define
    the function `__declspec(naked)` with its own `ret`, when a `// Retail-asm-function:` line cites a retail address and the
    proof (e.g. 0x009D8650 MicroThreadSleep: VC7.1 never saves ebp around inline asm, retail pushes it second; Ego_d.pdb's /Od
    length equals retail's). ASM_RULES "Whole-function asm helpers" (2026-11-18): helper headers only -- `classify` still grades any row text that
    spells `naked` / `__asm` as `naked_asm`."""
    return any(RETAIL_ASM_FUNCTION_TAG in l and _VA.search(l.split(RETAIL_ASM_FUNCTION_TAG, 1)[1]) for l in text.splitlines())


def _retail_asm(text, helper_header=False):
    whole = helper_header and _whole_function(text)
    if RETAIL_ASM_TAG not in text or _EMIT.search(text) or ("naked" in text and not whole):
        return False
    ins = _asm_instructions(text)
    if not ins or (not whole and any(_EXIT.match(i) for i in ins)):
        return False
    ev = _evidence(text)
    if not _VA.search(ev):
        return False
    mnems = {re.split(r"[\s,]+", i.strip(), 1)[0].lower() for i in ins if i.strip() and not i.strip().endswith(":")}
    mnems = {m for m in mnems if re.fullmatch(r"[a-z][a-z0-9]*", m)}
    return any(re.search(r"(?<![A-Za-z0-9_])" + re.escape(m) + r"(?![A-Za-z0-9_])", ev, re.I) for m in mnems)


TOOLCHAIN_LIBRARY_TAG = "// Toolchain-library:"
VENDOR_LIBRARY_TAG = "// Vendor-library:"
_TOOLCHAIN_CLAIM = re.compile(r"^//\s*(?:Toolchain|Vendor)-library:\s*\S+?\(.+\)\s+\S+\s+--\s+\d+\s+bytes verified "
                              r"against Fable\.exe\s+0x[0-9A-Fa-f]{8}\s*$", re.M)


def _toolchain_library(text):
    """A documentation stub for library bytes: the proof line, declarations only, no machine code."""
    if not _TOOLCHAIN_CLAIM.search(text):
        return False
    if _EMIT.search(text) or any(m in text for m in ("naked", "__asm")):
        return False
    code = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    code = re.sub(r"//[^\n]*", "", code)
    code = re.sub(r'"(?:\\.|[^"\\\n])*"', '""', code)
    code = re.sub(r"'(?:\\.|[^'\\\n])*'", "''", code)
    return "{" not in code and "}" not in code


# Baked string addresses (owner decision 2026-11-25: a separate coverage grade until fixed). A row that casts a retail
# address to a string pointer -- `(const char*)0x0129E564`, `reinterpret_cast<const wchar_t*>(0x...)`, `(LPCSTR)0x...` --
# instead of spelling the literal grades MATCH by construction: the address is a plain immediate with no relocation, so
# neither the relocation-identity check nor the literal check can see it, the text is not reconstructed, and the code
# only works linked against retail's exact data layout. Such rows stay `genuine` for every asm-related purpose
# (`classify` is unchanged), but tools/landed_metrics.py counts them as grade `baked_string`, apart from the genuine
# figures, until the literal is spelled. Detection reads code only: comments and string literals are stripped first.
# Audit and fix queue: rebuild/candidates/manual/audits/2026-11-25_baked_string_addresses/.
_BAKED_COMMENT = re.compile(r"//[^\n]*|/\*.*?\*/", re.S)
_BAKED_LITERAL = re.compile(r'"(?:\\.|[^"\\])*"')
_BAKED_CAST = re.compile(
    r"(?:\(\s*(?:const\s+)?(?:char|wchar_t|unsigned\s+short|WCHAR|TCHAR|CHAR|signed\s+char|unsigned\s+char|BYTE)\s*"
    r"(?:const\s*)?\*\s*(?:const\s*)?\)"
    r"|\b(?:LPCSTR|LPSTR|LPCWSTR|LPWSTR|LPCTSTR|PCSTR|PCWSTR)\s*\)"
    r"|reinterpret_cast\s*<\s*(?:const\s+)?(?:char|wchar_t|unsigned\s+short)\s*(?:const\s*)?\*\s*>)"
    r"\s*\(?\s*(0x[0-9A-Fa-f]{6,8})")
BAKED_STRING_RANGE = (0x00400000, 0x02000000)   # retail image (ImageBase 0x400000)


# Second pass (NF415, 2026-11-25): any hex token in the code -- a cast through void* or a typedef, a bare integer argument, a
# return value, a macro body -- whose value is a retail string VA in rebuild/oracles/string_vas.tsv (every string VA a landed row
# spells, verified narrow/wide + NUL-terminated + start of string; NF415 STRING_VAS.tsv). Keyed on known strings, so a flag
# constant that only lies in the image range is not reported. FABLE_STRING_VAS overrides the path (tests, agent lanes).
_BAKED_HEX = re.compile(r"\b0[xX]([0-9A-Fa-f]{6,8})(?:[uUlL]{0,3})\b")
_STRING_VAS = None


def string_vas():
    """The committed set of retail string VAs (rebuild/oracles/string_vas.tsv, column `va`); raises when the file is absent."""
    global _STRING_VAS
    if _STRING_VAS is None:
        p = Path(os.environ.get("FABLE_STRING_VAS") or (_ROOT / "rebuild" / "oracles" / "string_vas.tsv"))
        if not p.is_file():
            # Fail loudly: a missing list would silently switch the second pass off.
            raise FileNotFoundError("purity.string_vas: %s is missing" % p)
        vas = set()
        for line in p.read_text(encoding="utf-8").splitlines()[1:]:
            f = line.split("\t")
            if f and f[0].strip():
                vas.add(int(f[0], 16))
        _STRING_VAS = vas
    return _STRING_VAS


def baked_string_addresses(text):
    """Retail string addresses a row bakes into its code (comments and literals ignored); [] when none.
    Pass 1: a cast of a retail-image address to a string pointer. Pass 2: any hex token whose value is a known retail string
    VA (string_vas()), whatever the spelling around it."""
    code = _BAKED_LITERAL.sub('""', _BAKED_COMMENT.sub("", text))
    out = []
    for m in _BAKED_CAST.finditer(code):
        va = int(m.group(1), 16)
        if BAKED_STRING_RANGE[0] <= va < BAKED_STRING_RANGE[1]:
            out.append(va)
    known = string_vas()
    if known:
        seen = set(out)
        for m in _BAKED_HEX.finditer(code):
            va = int(m.group(1), 16)
            if va in known and va not in seen:
                out.append(va)
                seen.add(va)
    return out


# Grade `baked_address` (advisor decision, owner delegated, 2026-11-25; NF415 RULINGS_NEEDED q1): a hex token in the code
# whose value is a retail vftable, .data/.bss global, non-string .rdata object or IAT slot -- `self->vtbl = (void*)0x01230BA0;`
# instead of the class whose inlined ctor/dtor stores ??_7, or a typed-in global instead of its symbol. Like baked_string, the
# address is a plain immediate (no relocation), so the byte gates cannot see it. Keyed on rebuild/oracles/data_vas.tsv, the
# committed verified VA list (crawl/build_data_vas.py: RTTI vftables, IAT slots, table bindings whose witness function's retail
# bytes hold the VA, NF415 manual holds); a flag constant that only lies in the image range (0x01400000) is not listed.
# FABLE_DATA_VAS overrides the path. String VAs stay in baked_string.
_DATA_VAS = None


def data_vas():
    """{va: kind} from rebuild/oracles/data_vas.tsv; raises when the file is absent."""
    global _DATA_VAS
    if _DATA_VAS is None:
        p = Path(os.environ.get("FABLE_DATA_VAS") or (_ROOT / "rebuild" / "oracles" / "data_vas.tsv"))
        if not p.is_file():
            raise FileNotFoundError("purity.data_vas: %s is missing" % p)
        vas = {}
        for line in p.read_text(encoding="utf-8").splitlines()[1:]:
            f = line.split("\t")
            if len(f) > 2 and f[0].strip():
                vas[int(f[0], 16)] = f[2]
        _DATA_VAS = vas
    return _DATA_VAS


def baked_data_addresses(text):
    """Retail vftable / data / IAT addresses a row types into its code (comments and literals ignored); [] when none."""
    code = _BAKED_LITERAL.sub('""', _BAKED_COMMENT.sub("", text))
    known = data_vas()
    out = []
    for m in _BAKED_HEX.finditer(code):
        va = int(m.group(1), 16)
        if va in known and va not in out:
            out.append(va)
    return out


def is_genuine_kind(kind):
    return kind in ("genuine", "retail_asm", "toolchain_library")


def is_genuine(text):
    return is_genuine_kind(classify(text))


RETAIL_ASM_HELPER_TAG = "// Retail-asm-helper:"
_ROOT = Path(__file__).resolve().parents[3]
_INCLUDE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)
_header_cache = {}


def _include_dirs():
    ov = [Path(x) for x in os.environ.get("FABLE_HDR_OVERLAY", "").split(os.pathsep) if x]
    return ov + [_ROOT / "rebuild" / "include"]


_resolve_cache = {}
_includes_cache = {}


def _resolve(name, here, dirs):
    # memoized: one landed_metrics run resolves the same (name, directory) pairs millions of times (2026-12-18 profile)
    key = (name, str(here) if here else None, tuple(str(d) for d in dirs))
    if key not in _resolve_cache:
        r = None
        for d in ([here] if here else []) + list(dirs):
            p = Path(d) / name
            if p.is_file():
                r = p.resolve()
                break
        _resolve_cache[key] = r
    return _resolve_cache[key]


def _include_names(cur, key=None):
    """The #include names of one text with comments stripped; memoized per header path (key), not for the row text."""
    if key is not None and key in _includes_cache:
        return _includes_cache[key]
    code = re.sub(r"/\*.*?\*/", "", cur, flags=re.S)
    code = re.sub(r"//[^\n]*", "", code)
    names = _INCLUDE.findall(code)
    if key is not None:
        _includes_cache[key] = names
    return names


def _helper_header(path):
    """(helper names, asm mnemonics, header passes the evidence rule) for one header file, cached."""
    key = str(path)
    if key not in _header_cache:
        text = path.read_text(encoding="utf-8", errors="ignore")
        names = []
        for line in text.splitlines():
            if RETAIL_ASM_HELPER_TAG in line:
                names += [n for n in re.split(r"[\s,]+", line.split(RETAIL_ASM_HELPER_TAG, 1)[1]) if n]
        mnems = {re.split(r"[\s,]+", i.strip(), 1)[0].lower() for i in _asm_instructions(text)
                 if i.strip() and not i.strip().endswith(":")}
        mnems = {m for m in mnems if re.fullmatch(r"[a-z][a-z0-9]*", m)}
        _header_cache[key] = (names, mnems, bool(names) and _retail_asm(text, helper_header=True), text)
    return _header_cache[key]


def included_asm_helpers(text, dirs=None, here=None):
    """Every Retail-asm-helper header reachable through the row's #includes: [(path, names, mnemonics, ok)]."""
    dirs = _include_dirs() if dirs is None else dirs
    seen, out, todo = set(), [], [(here, text, None)]
    while todo:
        cur_dir, cur, ckey = todo.pop()
        for name in _include_names(cur, ckey):
            p = _resolve(name, cur_dir, dirs)
            if p is None or str(p) in seen:
                continue
            seen.add(str(p))
            names, mnems, ok, htext = _helper_header(p)
            if names:
                out.append((p, names, mnems, ok))
            todo.append((p.parent, htext, str(p)))
    return out


def code_with_includes(text):
    """The row text with comments stripped (its #include lines kept)."""
    code = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    return re.sub(r"//[^\n]*", "", code)


def _helper_grade(text, dirs=None):
    """None when the row calls no shared retail-asm helper, else 'retail_asm' / 'naked_asm' (see the module doc)."""
    if "#include" not in text:
        return None
    helpers = included_asm_helpers(text, dirs)
    if not helpers:
        return None
    code = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    code = re.sub(r"//[^\n]*", "", code)
    code = re.sub(r"^\s*#[^\n]*", "", code, flags=re.M)     # the #include line spells the header, not a use
    def _calls(src):
        return [(p, ok, mnems) for p, names, mnems, ok in helpers
                if any(re.search(r"(?<![A-Za-z0-9_])" + re.escape(n) + r"(?![A-Za-z0-9_])", src) for n in names)]
    called = _calls(code)
    if not called and RETAIL_ASM_TAG in text:
        # Option S thin row (2026-11-29, 0x00C6B260): the row spells only a Leaf line and `#include "../src/compiled/<owner>"`, so
        # the helper call sits in the owner TU's text. The owner TU may hold asm-free functions too (0x00C6CF40 RebuildGain calls
        # its owner's asm function), so the row reaches the helper grade only by keeping its own `// Retail-asm:` line (the
        # function itself runs the block); a thin row without one stays genuine.
        owner_code = []
        for name in _INCLUDE.findall(code_with_includes(text)):
            if "src/compiled/" in name.replace("\\", "/"):
                p = _resolve(name, None, dirs if dirs is not None else _include_dirs())
                if p is not None:
                    ot = p.read_text(encoding="utf-8", errors="ignore")
                    ot = re.sub(r"/\*.*?\*/", "", ot, flags=re.S)
                    ot = re.sub(r"//[^\n]*", "", ot)
                    owner_code.append(re.sub(r"^\s*#[^\n]*", "", ot, flags=re.M))
        called = _calls("\n".join(owner_code))
    if not called:
        return None
    if not all(ok for _, ok, _ in called):
        return "naked_asm"
    ev = _evidence(text)
    if not _VA.search(ev):
        return "naked_asm"
    mnems = set().union(*[m for _, _, m in called])
    if not any(re.search(r"(?<![A-Za-z0-9_])" + re.escape(m) + r"(?![A-Za-z0-9_])", ev, re.I) for m in mnems):
        return "naked_asm"
    return "retail_asm"


def classify(text, include_dirs=None):
    if (TOOLCHAIN_LIBRARY_TAG in text or VENDOR_LIBRARY_TAG in text) and _toolchain_library(text):
        return "toolchain_library"
    if _EMIT.search(text):
        return "emit_bake"
    if "naked" in text or "__asm" in text:
        # 2026-11-05 (docs/pipeline/ASM_RULES.md rule 5): no `__asm` in a row source; a row reaches retail asm only by calling a
        # shared helper header (`_helper_grade`), so an in-row block is never `retail_asm` again, whatever its evidence line.
        return "naked_asm"
    return _helper_grade(text, include_dirs) or "genuine"
