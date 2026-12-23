#!/usr/bin/env python3
"""check_exe.py --built build.exe --map build.map --exe Fable.exe --root <source root> --rows rows.tsv --self self.tsv --objdir <original objects> --objs <objs_sorted.txt of
             gen_exe.py> --out <folder> [--partial] [--jobs N]
The linked exe against retail, read from the two files. Nothing of the link's play (check_link.py) is used, only the linker's map and the retail address of each proven place:
  header      machine, base, alignments, versions, subsystem, stack, heap, no relocations; the entry point is the row at retail's entry
  resources   type, name, language and bytes of each
  imports     nothing that retail does not import (an error); what retail imports and the build does not (listed)
  start-up    the table holds retail's functions in retail's order: exactly one pointer each, no other
  rows        every landed row with an object stands in the exe, with retail's bytes outside its relocations
  uses        each relocation of every proven place, where it leads in the exe and in retail: a function must be the row at retail's address, or a copy that is proven to be that function (bytes here, its uses in this list); any other address of retail must
              always be the same address of the build (texts and constants of the compiler may be several times there, with the same content)
  values      the word at each data address that code uses: equal to retail's, or an address in both, or zero in both
Lists in --out: rows.tsv, uses.tsv, values.tsv (names and addresses only). --partial: an exe of some objects, for tests: missing rows, imports and pointers are counted, no error.
Exit 1 on an error."""
import argparse
import collections
import multiprocessing as mp
import os
import re
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_exe as X
import gen_vars as V
import lkcommon as L
import uses as U

G = U.G


def read_map(path):
    """({(name, object): address or None if it stands there twice}, the entry point)"""
    at, entry, base = {}, None, {}
    for l in open(path, encoding="latin-1"):
        q = l.split()
        if len(q) >= 4 and re.fullmatch(r"[0-9a-f]{4}:[0-9a-f]{8}", q[0]) and re.fullmatch(r"[0-9a-f]{8}", q[2]):
            k, v = (q[1], re.sub(r"\.obj$", "", q[-1].split(":")[-1].lower())), int(q[2], 16)
            at[k] = v if at.get(k, v) == v else None
            base[q[0][:4]] = v - int(q[0][5:], 16)
        elif l.startswith(" entry point at"):
            entry = q[-1]
    return at, base[entry[:4]] + int(entry[5:], 16) if entry and entry[:4] in base else None


def raw(pe, va, rt):
    """the address a relocated field of an image leads to"""
    w = pe.u32(va)
    return None if w is None else (va + 4 + w) & 0xFFFFFFFF if rt == 0x14 else w


def literal(n):
    """0, or for a constant that the compiler makes its length in bytes; -1 for a text, which ends with a zero"""
    m = re.match(r"__(?:real|xmm|mask)@@?([0-9a-f]+)$", n)
    return len(m.group(1)) // 2 if m else -1 if n.startswith("??_C@") else 0


def width(pe, t, us):
    """how many bytes the uses of an address prove to belong together: at most a word for a variable"""
    k = {u[3] for u in us}
    if k == {-1}:
        text, step = pe.read(t, 4096), 2 if "@_1" in us[0][4] else 1
        return next((i + step for i in range(0, len(text) - step + 1, step) if not any(text[i:i + step])), step)
    return max(k) if min(k) > 0 else 1 if t & 1 else 2 if t & 2 else 4


def follow(p):
    """(object, [(row, address in the build, bytes equal)], [(retail address, build address, retail's place, function there, length of a compiler's literal, name)],
    {(retail address, build address)} of all code with retail's bytes)"""
    o = os.path.basename(p)[:-4]
    ob, new, old = L.Obj(open(p, "rb").read()), G["new"], G["pe"]
    base = {}
    for s in ob.syms.values():                           # where its sections stand in the build
        if s[1] > 0 and s[3] in (2, 3) and G["at"].get((s[0], o.lower())) is not None:
            base.setdefault(s[1], G["at"][(s[0], o.lower())] - s[2])
    got, rel = U.places(o, ob)
    rows, uses, done, code = {}, [], set(), set()
    for (sec, off), ps in got.items():
        if sec not in base:
            continue
        for end, va, kind, nm, bad in ps:
            if bad is not None:
                continue
            here, busy = base[sec] + off, set()
            for ra, si, rt in rel[sec]:
                if off <= ra < end and rt in (6, 0x14):
                    busy |= set(range(ra - off, ra - off + 4))
                    if (sec, ra, va) not in done:
                        done.add((sec, ra, va))
                        n = ob.weak.get(si, ob.syms[si][0])
                        uses.append((raw(old, va + ra - off, rt), raw(new, here + ra - off, rt), va + ra - off, nm, literal(n), n))
            a, b = new.read(here, end - off), old.read(va, end - off)
            r = "%08x" % va
            if ob.secs[sec - 1][9] & 0x20 and len(a) == len(b) and all(x == y or i in busy for i, (x, y) in enumerate(zip(a, b))):
                code.add((va, here))
            if r in G["covers"].get(o, ()):
                while a and len(a) > 1 and a[-1] in (0xCC, 0x90) and a[-1] != b[-1]:           # padding behind the function
                    a, b = a[:-1], b[:-1]
                ok = len(a) == len(b) and all(x == y or i in busy for i, (x, y) in enumerate(zip(a, b)))
                rows[r] = here, ok and rows.get(r, (0, True))[1]
    return o, [(r, *x) for r, x in rows.items()], uses, code


def word(pe, va):
    """the word at an address: what the file has, zero behind it"""
    b = pe.read(va, 4)
    return struct.unpack("<I", b + b"\0" * (4 - len(b)))[0]


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("built", "map", "exe", "root", "rows", "self", "objdir", "objs", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--partial", action="store_true")
    ap.add_argument("--jobs", type=int, default=2)
    a = ap.parse_args(argv)
    os.makedirs(a.out, exist_ok=True)
    U.setup(a.objdir, a.rows, a.self, a.exe, None)
    old, new, errors = G["pe"], L.PE(a.built), []
    G["new"] = new
    G["at"], entry = read_map(a.map)
    name = collections.defaultdict(set)
    for k, v in G["at"].items():
        if v is not None:
            name[v].add(k)
    paths = [p for p in open(a.objs).read().split()]
    # header
    h, k = X.header(a.exe), X.header(a.built)
    errors += [f"header: {f} is {k[f]}, retail has {h[f]}" for f in h if f != "entry" and h[f] != k[f]]
    # rows and uses
    place, uses, bad, proven = {}, [], set(), set()
    with mp.get_context("fork").Pool(a.jobs) as p:
        for o, rs, us, code in p.imap(follow, [p for p in paths if os.path.basename(p) not in ("vft.obj", "data.obj")], chunksize=100):
            for r, va, ok in rs:
                place[int(r, 16)] = va
                if not ok:
                    bad.add(r)
                    errors.append(f"row {r} in {o}: other bytes than retail")
            uses += [(o,) + u for u in us]
            proven |= code
    want = {int(r, 16) for rs in G["covers"].values() for r in rs}
    lost = sorted(want - set(place))
    if lost and not a.partial:
        errors += [f"row {t:08x} is not in the exe, or not found" for t in lost]
    with open(f"{a.out}/rows.tsv", "w", encoding="utf-8") as f:
        f.write("row\tbuild_address\tresult\n")
        f.writelines(f"{t:08x}\t{place.get(t, 0):08x}\t{'missing' if t not in place else 'other bytes' if '%08x' % t in bad else 'equal'}\n" for t in sorted(want))
    e, start = old.base + h["entry"], new.base + k["entry"]
    if entry != start:
        errors.append(f"entry point {start:08x}: the linker's map says {entry or 0:08x}")
    if place.get(e) != start:
        errors.append(f"entry point {start:08x}: not the row {e:08x}")
    print(f"header {len(h) - 1} fields, different {sum(h[f] != k[f] for f in h if f != 'entry')}; the entry point is row {e:08x}: {'yes' if place.get(e) == start else 'no'}")
    # resources, imports
    r, s = X.resources(old), X.resources(new)
    if r != s:
        errors.insert(0, f"resources: {len(set(r) - set(s))} of retail missing or changed, {len(set(s) - set(r))} others")
    slots = lambda pe: {(d.lower(), n) for d, n in pe.iat.values()}
    more, less = slots(new) - slots(old), slots(old) - slots(new)
    errors += [f"import that retail does not have: {d} {n}" for d, n in sorted(more, key=str)]
    print(f"resources {len(s)} of {len(r)}; imports {len(slots(new))} from {len(new.imports)} DLLs, retail {len(slots(old))} from {len(old.imports)}; not in retail {len(more)}, not in the build {len(less)}")
    # start-up
    table, back = V.startup(old), {v: t for t, v in place.items()}
    mine = V.startup(new)
    cookie = {v for v, ks in name.items() if any("security_init_cookie" in n for n, _ in ks)}
    said = [back.get(v, table[0] if v in cookie else None) for v in mine]
    errors += [f"start-up pointer to {v:08x} ({' '.join(sorted(n + ' in ' + o for n, o in name[v]))[:80]}): none of retail's" for v, t in zip(mine, said) if t not in set(table)]
    seq = [table.index(t) for t in said if t in set(table)]
    x = next((x for x in zip(seq, seq[1:]) if x[1] <= x[0]), None)
    if x:
        errors.append(f"start-up order: {table[x[1]]:08x} comes after {table[x[0]]:08x}")
    if len(set(seq)) < len(table) and not a.partial:
        errors.append(f"start-up functions missing: {len(table) - len(set(seq))}, first {next(t for i, t in enumerate(table) if i not in set(seq)):08x}")
    print(f"start-up pointers {len(mine)}, retail {len(table)}; in retail's order: {'no' if x else 'yes'}")
    # uses
    n, to, lines = collections.Counter(), collections.defaultdict(dict), []
    hole = {new.base, 0}                                 # what /FORCE leaves of a name that nobody defines
    for o, t, x, use, fn, lit, nm in uses:
        if t is None or old.region(t) is None:
            n["not an address in retail"] += 1
        elif x in hole or new.region(x) is None:
            n["open"] += 1
        elif t in want:
            good = place.get(t) == x
            copy = not good and (t, x) in proven          # e.g. a destructor that the compiler writes beside a constructor; its own uses are followed, too
            good |= copy
            n["row, a copy with retail's bytes" if copy else "row, right" if good else "row, wrong"] += 1
            if not good:
                lines.append((o, fn, use, "row", t, x))
        else:
            to[t].setdefault(x, []).append((o, fn, use, lit, nm))
    if n["open"] and not a.partial:
        errors.append(f"uses of names that nobody defines: {n['open']}")
    for t, xs in to.items():
        if len(xs) == 1:
            n["other address, always the same"] += sum(map(len, xs.values()))
            continue
        for x, us in xs.items():
            size = width(old, t, us)
            same = all(u[3] for u in us) and new.read(x, size) == old.read(t, size)
            n["literal, same content" if same else "other address, differs"] += len(us)
            if not same:
                lines += [(o, fn, use, "several addresses", t, x) for o, fn, use, _, _ in us]
    say = lambda x: " ".join(sorted(m for m, _ in name[x]))[:100]
    errors += [f"{o} {fn[:60]} at {use:08x}: retail leads to {t:08x}, the build to {x:08x} {say(x)}" for o, fn, use, _, t, x in lines]
    with open(f"{a.out}/uses.tsv", "w", encoding="utf-8") as f:
        f.write("object\tfunction\tuse\tkind\tretail_address\tbuild_address\tbuild_names\n")
        f.writelines(f"{o}\t{fn}\t{use:08x}\t{kind}\t{t:08x}\t{x:08x}\t{say(x)}\n" for o, fn, use, kind, t, x in sorted(lines))
    print(f"uses {sum(n.values())}: " + ", ".join(f"{k} {v}" for k, v in n.most_common()))
    # values
    c, lines = collections.Counter(), []
    for t, xs in sorted(to.items()):
        for x in xs:
            if old.region(t) == ".text" or new.region(x) == ".text":
                c["code"] += 1
                continue
            w = width(old, t, xs[x])                     # not the neighbour's bytes
            p, q = (word(old, t), word(new, x)) if w == 4 else ((old.read(t, w) + bytes(w))[:w], (new.read(x, w) + bytes(w))[:w])
            r = "import" if t in old.iat else "equal" if p == q else "differs" if w != 4 else "open slot" if old.region(p) and q in hole else "address in both" if old.region(p) and new.region(q) else "differs"
            if r == "import" and old.iat[t] != new.iat.get(x):
                r = "differs"
            c[r] += 1
            if r == "differs":
                lines.append((t, x, say(x)))
    if c["open slot"] and not a.partial:
        errors.append(f"words that hold the address of a name that nobody defines: {c['open slot']}")
    errors += [f"value at {t:08x} (build {x:08x} {m}): another word than retail" for t, x, m in lines]
    with open(f"{a.out}/values.tsv", "w", encoding="utf-8") as f:
        f.write("retail_address\tbuild_address\tbuild_names\n")
        f.writelines(f"{t:08x}\t{x:08x}\t{m}\n" for t, x, m in lines)
    print(f"rows {len(place)} of {len(want)} in the exe, other bytes {len(bad)}; words at data addresses: " + ", ".join(f"{k} {v}" for k, v in c.most_common()))
    for e in errors[:15]:
        print("  error:", e)
    print(f"EXE {'FAILED: ' + str(len(errors)) + ' errors' if errors else 'OK'}")
    return bool(errors)


if __name__ == "__main__":
    sys.exit(main())
