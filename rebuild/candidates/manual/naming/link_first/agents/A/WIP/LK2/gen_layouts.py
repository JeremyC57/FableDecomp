#!/usr/bin/env python3
"""gen_layouts.py --exe Fable.exe --root <source root> --alias <alias folder> --open <open.tsv of check_link.py> --out <layouts.tsv>
                  [--lib <vendor .lib> ...] [--source <tag of vendor_libs.tsv> ...] [--vendor <folder of gen_vendor_objs.py> ...]
Data that a vendor's own object defines: where it lies in retail, how far it goes and which of its words are addresses. gen_data.py copies such a
block from the exe; without it the size of a table and the meaning of its words would be a guess.

Objects     the members of --lib, and the sources of a --source tag compiled with its recorded flags (vendor_lib.py). A source of the tag's `not_built`
            list is compiled without /Gr if it fails with it: that changes names and calls of functions, not the data. Only data is taken from any object.
Start       an open name with an address (names_alias.tsv, result `data`) whose plain name a vendor object uses for a piece of data, and an open name
            that a vendor object of --vendor uses itself: retail holds its address in that proven function (vendor.tsv, result MATCH).
Proof       at that address retail has every byte of the vendor's data outside its address words; each address word leads to the retail place of
            what the vendor's names there: other data is compared in the same way, a function must be the start of a landed row.
            One wrong byte anywhere below refuses the name, and it stays open.

Writes layouts.tsv: address, size, offsets of the address words, name, kind (`guid`: only a vendor object uses it, else `vendor`), from (library or tag, member);
and <out>.refused: name, address, reason. Names, addresses and sizes only, no values."""
import argparse
import collections
import os
import re
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L

SKIP = re.compile(r"\$|\.|\?\?_|__real@|__xmm@|@comp")


class Data:
    """one piece of data of a vendor object: bytes, address words {offset: (symbol index, addend)}"""
    __slots__ = ("name", "ob", "size", "body", "rel", "src")

    def __init__(self, name, ob, size, body, rel, src):
        self.name, self.ob, self.size, self.body, self.rel, self.src = name, ob, size, body, rel, src


def pieces(b, src):
    """{symbol index: Data} of one object: every named variable with first values, up to the next name of its section"""
    ob, out = L.Obj(b), {}
    for i, s in ob.syms.items():
        if s[1] <= 0 or s[3] not in (2, 3) or s[4] or SKIP.match(s[0]) or not ob.secs[s[1] - 1][9] & 0x60 or not ob.secs[s[1] - 1][4]:
            continue                                     # DirectInput's tables lie in a section of code, so only functions are left out
        end = min([x[2] for x in ob.syms.values() if x[1] == s[1] and x[2] > s[2] and x[3] in (2, 3)] + [ob.secs[s[1] - 1][3]])
        d = ob.data(s[1])[s[2]:end]
        rel = {ra - s[2]: (si, struct.unpack_from("<I", d, ra - s[2])[0], rt) for ra, si, rt in ob.relocs(s[1]) if s[2] <= ra < end}
        if d:
            out[i] = Data(s[0], ob, len(d), d, rel, src)
    return out


def plain(n):
    """a C or C++ variable name without decoration, for a global one"""
    m = re.fullmatch(r"\?([^@?]+)@(?:\?A0x[0-9a-f]+@)?@3.*", n)
    return m.group(1) if m else n[1:] if n.startswith("_") else n


def objects(a):
    """[(bytes, library or tag, member)]; prints what cannot be compiled"""
    import coff_lib as C
    import vendor_lib as VL
    out, cfg = [], VL.load_config()
    for p in a.lib:
        out += [(m.data, os.path.basename(p), m.name) for m in C.Archive(p).members if m.kind == "coff"]
    for tag in a.source:
        for m in cfg[tag]["sources_list"] + cfg[tag]["not_built_list"]:
            o, why = VL.build_tu(cfg, tag, m)
            if not o and m in cfg[tag]["not_built_list"]:
                other = {**cfg, tag: {**cfg[tag], "flags": cfg[tag]["flags"].replace(" /Gr", ""), "flags_list": [f for f in cfg[tag]["flags_list"] if f != "/Gr"]}}
                o, why = VL.build_tu(other, tag, m)
            if o:
                out.append((open(o, "rb").read(), tag, m))
            else:
                print(f"  not compiled: {tag} {m}: {why[-200:]}")
    return out


class Prove:
    def __init__(self, pe, rows, known):
        self.pe, self.rows, self.known, self.done = pe, rows, known, {}
        self.byname = collections.defaultdict(list)      # external name -> its data in all objects
        for d in known:
            for i, x in d.items():
                if x.ob.syms[i][3] == 2:
                    self.byname[x.name].append(x)
        self.of = {(id(x.ob), i): x for d in known for i, x in d.items()}

    def at(self, x, va, seen=None):
        """'' if the data x and all it leads to stands at va in retail, else the reason; found collects {address: Data}"""
        seen = {} if seen is None else seen
        if va in seen:
            return "" if seen[va].name == x.name and seen[va].size == x.size else f"{x.name} and {seen[va].name} at one address"
        seen[va] = x
        r = self.pe.read(va, x.size)
        if len(r) != x.size:
            return f"{x.name}: retail has no {x.size} bytes at {va:08x}"
        words = {k + i for k in x.rel for i in range(4)}
        for k in range(x.size):
            if k not in words and r[k] != x.body[k]:
                return f"{x.name}: another byte than retail at {va + k:08x}"
        for k, (si, add, rt) in sorted(x.rel.items()):
            s, t = x.ob.syms[si], (struct.unpack_from("<I", r, k)[0] - add) & 0xFFFFFFFF
            if rt != 6:
                return f"{x.name}: a relocation of type {rt}"
            to = [self.of[(id(x.ob), si)]] if (id(x.ob), si) in self.of else self.byname.get(s[0], []) if s[1] == 0 else []
            if not to:
                if s[4] or s[1] == 0 and "%08x" % t in self.rows:
                    if "%08x" % t not in self.rows:
                        return f"{x.name}: {va + k:08x} leads to {t:08x}, no landed row starts there ({s[0]})"
                    continue
                return f"{x.name}: nothing here defines {s[0]}, to which {va + k:08x} leads"
            why = []
            for y in to:
                trial = dict(seen)
                why.append(self.at(y, t, trial))
                if not why[-1]:
                    seen.update(trial)
                    break
            if all(why):
                return why[0]
        return ""


def vendor_uses(folder, pe, want):
    """{open name: {retail address}} for data that a proven vendor object uses and does not define"""
    out = collections.defaultdict(set)
    rows = collections.defaultdict(dict)
    for q in (l.split("\t") for l in open(f"{folder}/vendor.tsv", encoding="utf-8").read().splitlines()[1:]):
        if q[3] == "MATCH":
            rows[q[0]][q[2]] = int(q[1], 16)
    for f, at in rows.items():
        ob = L.Obj(open(f"{folder}/{f}", "rb").read())
        for s in ob.syms.values():
            if s[0] in at and s[1] > 0 and s[4]:
                end = min([x[2] for x in ob.syms.values() if x[1] == s[1] and x[2] > s[2] and x[4]] + [ob.secs[s[1] - 1][3]])
                d = ob.data(s[1])
                for ra, si, rt in ob.relocs(s[1]):
                    t = ob.syms[si]
                    if s[2] <= ra < end and rt == 6 and t[1] == 0 and t[0] in want:
                        v = pe.u32(at[s[0]] + ra - s[2])
                        out[t[0]].add((v - struct.unpack_from("<I", d, ra)[0]) & 0xFFFFFFFF)
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("exe", "root", "alias", "open", "out"):
        ap.add_argument("--" + x, required=True)
    for x in ("lib", "source", "vendor"):
        ap.add_argument("--" + x, action="append", default=[])
    a = ap.parse_args(argv)
    sys.path.insert(0, f"{a.root}/tools/decomp_pipeline/libsig")
    tsv = lambda p: [l.split("\t") for l in open(p, encoding="utf-8").read().splitlines()[1:]]
    pe, opn = L.PE(a.exe), {q[0] for q in tsv(a.open)}
    ps = open(f"{a.root}/rebuild/build_candidates.ps1", encoding="utf-8-sig").read()
    rows = {x.lower() for x in re.findall(r"\bAddress = '([0-9a-fA-F]{8})'", ps)}
    start = {q[0]: ({int(q[3], 16)}, "vendor") for q in tsv(f"{a.alias}/names_alias.tsv") if q[2] == "data" and q[0] in opn}
    for f in a.vendor:
        for n, ts in vendor_uses(f, pe, opn - set(start)).items():
            start[n] = ts | start.get(n, (set(), ""))[0], "guid"
    known = [pieces(b, (lib, m)) for b, lib, m in objects(a)]
    P, name = Prove(pe, rows, known), collections.defaultdict(list)
    for d in known:
        for x in d.values():
            name[plain(x.name)].append(x)
    blocks, refused, closed = {}, [], []
    for n, (ts, kind) in sorted(start.items()):
        cand = name.get(plain(n), [])
        if kind == "guid":
            cand = [x for x in cand if x.name == n]
            if not cand:
                refused.append((n, " ".join("%08x" % t for t in sorted(ts)), "no library here defines it"))
        if not cand:
            continue
        if len(ts) != 1:
            refused.append((n, " ".join("%08x" % t for t in sorted(ts)), "several addresses in retail"))
            continue
        va, why = next(iter(ts)), []
        for x in cand:
            got = {}
            why.append(P.at(x, va, got))
            if not why[-1]:
                for t, y in got.items():
                    old = blocks.get(t)
                    if old and old[0].size != y.size:
                        sys.exit(f"{y.name} and {old[0].name} at {t:08x} with different sizes")
                    if not old or t == va and kind == "guid":
                        blocks[t] = y, kind if t == va else "vendor"
                closed.append(n)
                break
        else:
            refused.append((n, "%08x" % va, why[0]))
    last = 0
    for t in sorted(blocks):
        if t < last:
            sys.exit(f"{blocks[t][0].name} at {t:08x} lies on the block before it")
        last = t + blocks[t][0].size
    with open(a.out, "w", encoding="utf-8") as f:
        f.write("address\tsize\taddress_words\tname\tkind\tfrom\n")
        for t, (x, kind) in sorted(blocks.items()):
            f.write("%08x\t%d\t%s\t%s\t%s\t%s\n" % (t, x.size, ",".join("%x" % k for k in sorted(x.rel)), x.name, kind, " ".join(x.src)))
    with open(a.out + ".refused", "w", encoding="utf-8") as f:
        f.write("name\taddress\treason\n")
        f.writelines("\t".join(x) + "\n" for x in refused)
    print(f"open names {len(opn)}: {len(closed)} are data of a vendor object that is in retail byte for byte, {len(refused)} refused; "
          f"blocks {len(blocks)} with {sum(len(x.rel) for x, _ in blocks.values())} address words, from " +
          ", ".join(f"{k} {v}" for k, v in collections.Counter(" ".join(x.src) for x, _ in blocks.values()).most_common()))
    for x in refused:
        print("  refused:", *x)
    return 0


if __name__ == "__main__":
    sys.exit(main())
