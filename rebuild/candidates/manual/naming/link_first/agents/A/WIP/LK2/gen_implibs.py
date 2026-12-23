#!/usr/bin/env python3
"""gen_implibs.py --exe Fable.exe --root <source root> --uses uses.tsv --out <dir> --libdir <dir> [--libdir ...]
                  [--ordinals <dll> ...]
Build-only: the import libraries the link needs, for every DLL in retail's import table.

A DLL whose import library of the time is on disk (an archive in a --libdir whose records name that DLL and cover every entry
retail imports from it) keeps that library. For the others a library is written from retail's own import table: DLL name, export
name or ordinal and hint come from the exe. The table does not hold the C name (`_bind@12`), so that comes from
  1. the landed thunk stub: the row at the `jmp [slot]` carries `// Toolchain-library: <lib>(<dll>) <symbol>`   (required)
  2. the objects: every use of `__imp_<symbol>` holds the slot, every use of `<symbol>` the thunk (uses.tsv)    (must agree)
  3. an import by name: the C name without its decoration must be the export name (implib.name_type refuses otherwise)
  4. an import by ordinal: the DLL given with --ordinals must export the name under that ordinal                (must agree)
An entry without a proven C name is not written; it goes to implibs.tsv with the reason. Writes <out>/<dll>.lib, <out>/implibs.tsv
(one line per retail import) and <out>/imports.rsp (the libraries in order, for the linker's command line)."""
import argparse
import collections
import os
import re
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L
import implib

CLAIM = re.compile(r"^// Toolchain-library: \S+?\((.+?)\) (\S+) -- 6 bytes verified against Fable\.exe 0x([0-9A-Fa-f]{8})", re.M)


def thunk_claims(root):
    """{thunk address: (dll, C symbol)} from the landed library stubs."""
    ps = open(f"{root}/rebuild/build_candidates.ps1", encoding="utf-8-sig").read()
    out = {}
    for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", m.group(1)))
        if kv.get("Grade") != "toolchain_library":
            continue
        c = CLAIM.search(open(f"{root}/rebuild/src/compiled/{kv['Source']}", encoding="utf-8", errors="replace").read())
        if c and int(c.group(3), 16) == int(kv["Address"], 16):
            out[int(kv["Address"], 16)] = (c.group(1), c.group(2))
    return out


def exports(path):
    """{ordinal: name} of a DLL's export table."""
    pe = L.PE.__new__(L.PE)
    b = pe.b = open(path, "rb").read()
    h = struct.unpack_from("<I", b, 0x3C)[0]
    n, opt = struct.unpack_from("<H", b, h + 6)[0], struct.unpack_from("<H", b, h + 20)[0]
    pe.base = 0
    pe.secs = [(x[0], x[2], x[1], x[3], x[4]) for x in (struct.unpack_from("<8sIIII", b, h + 24 + opt + 40 * i) for i in range(n))]
    e = struct.unpack_from("<I", b, h + 24 + 96)[0]
    base, _, nn, _, names, ords = struct.unpack("<IIIIII", pe.read(e + 16, 24))
    return {base + struct.unpack("<H", pe.read(ords + 2 * i, 2))[0]: pe.cstr(pe.u32(names + 4 * i)) for i in range(nn)}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--exe", required=True)
    ap.add_argument("--root", required=True)
    ap.add_argument("--uses", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--libdir", action="append", default=[])
    ap.add_argument("--ordinals", action="append", default=[])
    a = ap.parse_args()
    sys.path.insert(0, f"{a.root}/tools/decomp_pipeline/libsig")
    import coff_lib as C
    pe = L.PE(a.exe)
    os.makedirs(a.out, exist_ok=True)
    disk = collections.defaultdict(list)       # dll -> [(path, {export: symbol})]
    for d in a.libdir:
        for f in sorted(os.listdir(d)):
            if not f.lower().endswith(".lib"):
                continue
            by = collections.defaultdict(dict)
            for _, i in C.Archive(f"{d}/{f}").imports():
                by[i.dll.lower()].setdefault(i.export_name, (i.symbol, i.type_name))
            for dll, ex in by.items():
                disk[dll].append((f"{d}/{f}", ex))
    ords = {os.path.basename(p).lower(): exports(p) for p in a.ordinals}
    claims = thunk_claims(a.root)
    by_slot = collections.defaultdict(dict)    # slot -> {C symbol: thunk address}
    for t, (dll, sym) in claims.items():
        s = pe.thunk(t)
        if s and pe.iat[s][0].lower() == dll.lower():
            by_slot[s][sym] = t
    used = collections.defaultdict(collections.Counter)   # slot -> {C symbol: uses in the objects}
    for l in open(a.uses, encoding="utf-8").read().splitlines()[1:]:
        q = l.split("\t")
        if q[3] == "none" or q[6].startswith("?"):
            continue
        t = int(q[6], 16)
        if t in pe.iat and q[0].startswith("__imp_"):
            used[t][q[0][6:]] += 1
        elif pe.thunk(t):
            used[pe.thunk(t)][q[0]] += 1
    rsp, tsv, note = [], [], collections.Counter()
    for dll, ents in pe.imports:
        want = {n or "#%d" % h for _, n, h in ents}
        have = [(p, ex) for p, ex in disk.get(dll.lower(), []) if want <= set(ex)]
        if have:
            p, ex = have[0]
            rsp.append(p)
            for s, n, h in ents:
                sym = ex[n or "#%d" % h][0]
                tsv.append((dll, n or "#%d" % h, "%08x" % s, sym, "on disk", p, str(used[s].get(sym, 0)), ""))
            note[f"{dll}: on disk, {os.path.basename(p)}, {len(ents)} entries"] += 1
            continue
        out = []
        for s, n, h in ents:
            exp, why = n or "#%d" % h, ""
            c = sorted(by_slot.get(s, {}))
            if len(c) != 1:
                why = "no landed thunk names it" if not c else "thunks give several names: " + " ".join(c)
            else:
                others = [x for x in used[s] if x != c[0]]
                if n is None:
                    e = ords.get(dll.lower(), {}).get(h)
                    leaf = re.sub(r"@\d+$", "", c[0])[1:]
                    if e != leaf:
                        why = f"ordinal {h}: thunk says {c[0]}, the DLL's export table says {e}"
                else:
                    try:
                        implib.name_type(c[0], n)
                    except ValueError as x:
                        why = str(x)
            if why:
                tsv.append((dll, exp, "%08x" % s, " ".join(c), "REFUSED", "", "", why))
                continue
            out.append((c[0], n, h, "CODE"))
            tsv.append((dll, exp, "%08x" % s, c[0], "made", dll.rsplit(".", 1)[0].lower() + ".lib", str(used[s].get(c[0], 0)),
                        "objects also use this slot as: " + " ".join(sorted(others)) if others else ""))
        p = f"{a.out}/{dll.rsplit('.', 1)[0].lower()}.lib"
        open(p, "wb").write(implib.build(dll, out))
        rsp.append(p)
        note[f"{dll}: made, {len(out)} of {len(ents)} entries"] += 1
    with open(f"{a.out}/implibs.tsv", "w", encoding="utf-8") as f:
        f.write("dll\texport\tslot\tsymbol\tsource\tlibrary\tuses_that_agree\tnote\n")
        f.writelines("\t".join(x) + "\n" for x in tsv)
    open(f"{a.out}/imports.rsp", "w").write("".join(p + "\n" for p in rsp))
    print("\n".join(note))
    c = collections.Counter(x[4] for x in tsv)
    print(f"retail imports {len(tsv)}: " + ", ".join(f"{k} {v}" for k, v in c.items()))
    print("made entries that no object uses under the same name:",
          sum(1 for x in tsv if x[4] == "made" and x[6] == "0"))
    return 1 if c["REFUSED"] else 0


if __name__ == "__main__":
    sys.exit(main())
