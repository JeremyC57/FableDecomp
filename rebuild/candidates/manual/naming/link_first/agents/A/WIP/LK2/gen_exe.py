#!/usr/bin/env python3
"""gen_exe.py --exe Fable.exe --root <source root> --rows rows.tsv --self self.tsv --objdir <original objects> --objs <objs.txt of gen_reach.py> --alias <alias.rsp of
           gen_data.py> --libs <imports.rsp of gen_implibs.py> [--lib <.lib> ...] [--loose <vendor .obj> ...] --out <folder outside every git tree> [--jobs N]
What the link of the exe needs beside the objects. Writes to --out only, and refuses a folder inside a git tree, because retail.res comes from the exe:
  objs_sorted.txt  the objects of --objs, those with a start-up pointer in the order of retail's table (.CRT$XCU: the linker keeps the order of the objects). Only
                   the objects with a pointer change places among themselves, so every other first definition stays; check_link.py must run on this list again
  order.tsv        place in retail's table, function, object, moved or not; pointers of retail that no object has
  retail.res       every resource of the exe (type, name, language, bytes), as a resource compiler writes it
  settings.rsp     the linker settings, read from the exe's header: base, alignments, subsystem and version, stack, heap, no relocations, entry point. /OPT:NOREF as in retail (a debug directory and functions that nothing calls): every landed row is in the exe
  exe.rsp          the whole command line for link.exe: settings, objects, vendor objects, aliases, libraries, resources, map and output
Exit 1 if a start-up pointer is twice or not retail's, an object has two, or one orders an export and retail has none."""
import argparse
import multiprocessing as mp
import os
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coffedit
import gen_vars as V
import lkcommon as L
import uses as U

G = U.G
SUBSYSTEM = {2: "WINDOWS", 3: "CONSOLE"}


def header(path):
    """the fields of a PE header that the linker settings decide"""
    b = open(path, "rb").read(0x1000)
    pe = struct.unpack_from("<I", b, 0x3C)[0]
    o = pe + 24
    char = struct.unpack_from("<H", b, pe + 22)[0]
    f = dict(machine=struct.unpack_from("<H", b, pe + 4)[0], relocations_stripped=char & 1, dll=char >> 13 & 1, large_address=char >> 5 & 1, linker="%d.%d" % (b[o + 2], b[o + 3]))
    f["entry"] = struct.unpack_from("<I", b, o + 16)[0]
    f["base"], f["section_alignment"], f["file_alignment"] = struct.unpack_from("<3I", b, o + 28)
    f["os_version"], f["subsystem_version"] = ("%d.%d" % struct.unpack_from("<2H", b, o + x) for x in (40, 48))
    f["subsystem"], f["dll_characteristics"] = struct.unpack_from("<2H", b, o + 68)
    f["stack_reserve"], f["stack_commit"], f["heap_reserve"], f["heap_commit"] = struct.unpack_from("<4I", b, o + 72)
    return f


def settings(h, entry):
    v = ["/NOLOGO", "/INCREMENTAL:NO", "/NODEFAULTLIB", "/OPT:NOREF", "/OPT:NOICF", "/SAFESEH:NO", "/BASE:0x%x" % h["base"], "/ALIGN:0x%x" % h["section_alignment"], "/FILEALIGN:0x%x" % h["file_alignment"],
         "/SUBSYSTEM:%s,%s" % (SUBSYSTEM[h["subsystem"]], h["subsystem_version"]), "/STACK:0x%x,0x%x" % (h["stack_reserve"], h["stack_commit"]),
         "/HEAP:0x%x,0x%x" % (h["heap_reserve"], h["heap_commit"]), "/ENTRY:" + entry]
    return v + ["/FIXED"] * h["relocations_stripped"]


def resources(pe):
    """[(type, name, language, code page, bytes)], type and name are numbers or texts"""
    base, out = pe.dirs[2][0] + pe.base, []

    def walk(o, path):
        n = sum(struct.unpack("<HH", pe.read(base + o + 12, 4)))
        for k in range(n):
            a, b = struct.unpack("<II", pe.read(base + o + 16 + 8 * k, 8))
            if a >> 31:
                q = base + (a & 0x7FFFFFFF)
                a = pe.read(q + 2, 2 * struct.unpack("<H", pe.read(q, 2))[0]).decode("utf-16le")
            if b >> 31:
                walk(b & 0x7FFFFFFF, path + (a,))
            else:
                rva, size, page, _ = struct.unpack("<IIII", pe.read(base + b, 16))
                d = pe.read(rva + pe.base, size)
                if len(d) != size:
                    raise SystemExit("a resource reaches past the file")
                out.append(path + (a, page, d))
    if pe.dirs[2][0]:
        walk(0, ())
    return out


def res_file(items):
    """the resources as a .res file of a 32-bit resource compiler"""
    def ident(x):
        return struct.pack("<HH", 0xFFFF, x) if isinstance(x, int) else x.encode("utf-16le") + b"\0\0"
    pad = lambda b: b + bytes(-len(b) % 4)
    out = struct.pack("<II", 0, 32) + ident(0) + ident(0) + bytes(16)
    for ty, name, lang, _, d in items:
        ids = pad(ident(ty) + ident(name))
        out += struct.pack("<II", len(d), 24 + len(ids)) + ids + struct.pack("<IHHII", 0, 0x1030, lang, 0, 0) + pad(d)
    return out


def scan(p):
    o = os.path.basename(p)[:-4]
    ob = L.Obj(open(p, "rb").read())
    if not G["exports"] and coffedit.exports(ob.b):
        return o, [], [x[2] for x in coffedit.exports(ob.b)]
    if not any(V.secname(ob, k).startswith(".CRT$XC") for k in range(1, len(ob.secs) + 1)):
        return o, [], []
    old = f'{G["objdir"]}/{o}.obj'                       # the row's place is known from the object as it was compiled
    return o, [(f, t) for _, _, f, t in V.pointers(o, ob, U.places(o, ob)[0])] if os.path.exists(old) else [], []


def order(paths, table, jobs):
    """(sorted paths, lines for order.tsv, errors)"""
    at, lines, errors = {t: i for i, t in enumerate(table)}, [], []
    with mp.get_context("fork").Pool(jobs) as p:
        found = p.map(scan, paths, chunksize=200)
    have = {o: ps for o, ps, _ in found if ps}
    errors += [f"{o} orders an export, retail has none: {x}" for o, _, xs in found for x in xs]
    seen = {}
    for o, ps in have.items():
        if len(ps) > 1:
            errors.append(f"{o} has {len(ps)} start-up pointers")
        for f, t in ps:
            if t not in at:
                errors.append(f"{o}: {f} is not in retail's table")
            elif t in seen:
                errors.append(f"{t:08x} is started twice: {seen[t]} and {o}")
            seen[t] = o
    places = [i for i, p in enumerate(paths) if os.path.basename(p)[:-4] in have]
    first = lambda p: min((at.get(t, 1 << 30) for _, t in have[os.path.basename(p)[:-4]]), default=0)
    moved = sorted((paths[i] for i in places), key=first)
    out = list(paths)
    for i, p in zip(places, moved):
        out[i] = p
    changed = {os.path.basename(p) for i, p in enumerate(out) if p != paths[i]}
    for i, t in enumerate(table):
        o = seen.get(t, "")
        lines.append((str(i), "%08x" % t, G["self"].get("%08x" % t, ""), o or "no object has it", "moved" if o + ".obj" in changed else ""))
    return out, lines, errors


def outside_git(d):
    d = os.path.realpath(d)
    while True:
        if os.path.exists(d + "/.git"):
            return False
        if os.path.dirname(d) == d:
            return True
        d = os.path.dirname(d)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("exe", "root", "rows", "self", "objdir", "objs", "alias", "libs", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--lib", action="append", default=[])
    ap.add_argument("--loose", action="append", default=[])
    ap.add_argument("--jobs", type=int, default=2)
    a = ap.parse_args()
    if not outside_git(a.out):
        sys.exit("refused: --out lies in a git tree, and retail.res comes from the exe")
    os.makedirs(a.out, exist_ok=True)
    U.setup(a.objdir, a.rows, a.self, a.exe, None)
    pe, h = G["pe"], header(a.exe)
    G["exports"] = pe.dirs[0][1]
    paths, lines, errors = order(open(a.objs).read().split(), V.startup(pe), a.jobs)
    open(f"{a.out}/objs_sorted.txt", "w").write("".join(p + "\n" for p in paths))
    with open(f"{a.out}/order.tsv", "w", encoding="utf-8") as f:
        f.write("place\tfunction\tname\tobject\tmoved\n" + "".join("\t".join(x) + "\n" for x in lines))
    items = resources(pe)
    open(f"{a.out}/retail.res", "wb").write(res_file(items))
    entry = G["self"].get("%08x" % (h["base"] + h["entry"]), "")
    if not entry.startswith("_"):
        sys.exit(f"the entry point {h['base'] + h['entry']:08x} has no C name: {entry}")
    st = settings(h, entry[1:])
    open(f"{a.out}/settings.rsp", "w").write("".join(x + "\n" for x in st))
    win = lambda p: "Z:" + os.path.abspath(p).replace("/", "\\") if os.name != "nt" else os.path.abspath(p)
    q = lambda p: f'"{win(p)}"\n'
    with open(f"{a.out}/exe.rsp", "w") as f:
        f.write("".join(x + "\n" for x in st) + '/MAP:' + q(f"{a.out}/build.map") + "/OUT:" + q(f"{a.out}/build.exe"))
        f.write("".join(map(q, paths + a.loose)) + open(a.alias).read() + "".join(map(q, open(a.libs).read().split("\n")[:-1] + a.lib)) + q(f"{a.out}/retail.res"))
    print(f"start-up table {len(lines)}: with an object {sum(x[3] != 'no object has it' for x in lines)}, objects that changed places {sum(bool(x[4]) for x in lines)}, errors {len(errors)}")
    print(f"resources {len(items)}: " + ", ".join(f"{x[0]}/{x[1]} {len(x[4])}" for x in items))
    print("settings: " + " ".join(st))
    for e in errors[:10]:
        print("  error:", e)
    return bool(errors)


if __name__ == "__main__":
    sys.exit(main())
