#!/usr/bin/env python3
"""find_addresses.py --exe Fable.exe --root <source root> --rows rows.tsv --self self.tsv --objdir <original objects> --objs <objs.txt of gen_reach.py> --alias <alias.rsp of
                     gen_data.py> --libnames names.tsv [--loose <vendor .obj> ...] --dropped dropped.tsv --out <file> [--all] [--jobs N]
Addresses that a row writes as a number. Such a word has no relocation, so the linker does not see it: in our exe it points at whatever stands there then.
Read are the immediate and displacement operands of four bytes in code (decoded with capstone, one function after the other, from its start) and the words of
initialised data. Listed is each one without a relocation whose value is a function's start or an address that some relocation of the link has in retail:
  row, function, address_written_as_a_number, stands_there_in_retail (function / class table / variable / constant), names_there,
  reachable_from_the_entry_point (reach.py), instruction (or `data`), place (object:section:offset)
The two objects written by the tools (data.obj, vft.obj) are left out: check_data.py and check_link.py prove for each of their words whether it is an address.
Not covered: addresses that code computes, words of data at odd places, the inside of functions and variables. --all lists the other values inside the image too, as `unknown`:
most are plain numbers (round numbers, colours, flags). A round number (last 16 bits zero) counts as unknown even if something starts there.
Names, addresses and instructions of our own rows only: the file can be committed."""
import argparse
import collections
import multiprocessing as mp
import os
import struct
import sys
import capstone
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_reach
import lkcommon as L
import uses as U

G = U.G


def targets(p):
    """[(retail address, name)] of every relocation in proven places of an object"""
    o = os.path.basename(p)[:-4]
    ob = L.Obj(open(p, "rb").read())
    out = set()
    got, rel = U.places(o, ob)
    for (sec, off), ps in got.items():
        d = ob.data(sec)
        for end, va, _, _, bad in ps:
            for ra, si, rt in rel[sec] if bad is None else ():
                if off <= ra < end and rt in (6, 0x14):
                    t = U.target(G["pe"], d, ra, rt, va + ra - off)
                    if t is not None:
                        out.add((t, ob.weak.get(si, ob.syms[si][0])))
    return out


def words(b):
    """[(object, section, offset, value, function, text)] of the words of one object that have no relocation and lie inside the image"""
    o, b = b
    ob = L.Obj(b)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    lead, out = collections.defaultdict(list), []
    for s in ob.syms.values():
        if s[1] > 0 and s[4] and s[3] in (2, 3):
            lead[s[1]].append((s[2], s[0]))
    for k, s in enumerate(ob.secs, 1):
        name = s[0].rstrip(b"\0")
        if name.startswith((b".debug", b".drectve")) or s[9] & 0x800 or not s[9] & 0x60 or not ob.data(k):
            continue
        d, rel = ob.data(k), {ra + n for ra, _, rt in ob.relocs(k) for n in range(L.REL_SIZE.get(rt, 4))}
        if not s[9] & 0x20:
            for x in range(0, len(d) - 3, 4):
                v = struct.unpack_from("<I", d, x)[0]
                if G["lo"] <= v < G["hi"] and not rel & {x, x + 1, x + 2, x + 3}:
                    out.append((o, k, x, v, next((n for a, n in sorted(lead[k], reverse=True) if a <= x), ""), "data"))
            continue
        starts = sorted(set(a for a, _ in lead[k]) | {0})
        for i, a in enumerate(starts):
            end, at = starts[i + 1] if i + 1 < len(starts) else len(d), a
            while at < end:
                ins = next(md.disasm(d[at:end], at, 1), None)
                if ins is None:                          # a jump table or its index bytes behind the code: go on at the next address word's end
                    at += 1
                    continue
                for where, size in ((ins.imm_offset, ins.imm_size), (ins.disp_offset, ins.disp_size)):
                    if where and size == 4 and not rel & set(range(at + where, at + where + 4)) and ins.id not in REL_JUMP:
                        v = struct.unpack_from("<I", d, at + where)[0]
                        if G["lo"] <= v < G["hi"]:
                            out.append((o, k, at + where, v, next((n for x, n in sorted(lead[k], reverse=True) if x <= at), ""), f"{ins.mnemonic} {ins.op_str}"))
                at += ins.size
    return out


REL_JUMP = {capstone.x86.X86_INS_CALL, capstone.x86.X86_INS_JMP} | {getattr(capstone.x86, "X86_INS_" + x) for x in
           "JA JAE JB JBE JE JNE JG JGE JL JLE JS JNS JP JNP JO JNO".split()}


def search(blobs, known, ctx, jobs):
    """[(place, value, function, instruction, kind)] over [(object, bytes)]; known {address: (kind, names)}"""
    out = []
    with ctx.Pool(jobs) as p:
        for r in p.imap(words, blobs, chunksize=100):
            for o, k, x, v, fn, text in r:
                kind = known[v][0] if v in known and v & 0xFFFF else "unknown"
                out.append(((o, k, x), v, fn, text, kind))
    return out


def prepare(a):
    """(objects, known addresses, reached sections)"""
    U.setup(a.objdir, a.rows, a.self, a.exe, None)
    pe, ctx = G["pe"], mp.get_context("fork")
    G["lo"], G["hi"] = pe.base + 0x1000, max(lo + vs for _, lo, vs, _, _ in pe.secs)
    paths = open(a.objs).read().split()
    seen = set(gen_reach.graph(a, paths).walk())
    own = [p for p in paths if os.path.basename(p) not in ("vft.obj", "data.obj")]
    names = collections.defaultdict(set)
    with ctx.Pool(a.jobs) as p:
        for r in p.imap(targets, own, chunksize=200):
            for t, n in r:
                names[t].add(n)
    for r, n in G["self"].items():
        names[int(r, 16)].add(n)
    known = {}
    for t, ns in names.items():
        sec = pe.region(t)
        if sec == ".text" and "%08x" % t not in G["self"]:
            kind = "constant" if any(n.startswith(("__real@", "??_C@", "?")) and "@3" in n for n in ns) else "function"
        else:
            kind = "function" if sec == ".text" else "class table" if any(n.startswith("??_7") for n in ns) else "constant" if sec == ".rdata" else "variable"
        known[t] = kind, sorted(n for n in ns if not n.startswith("$"))
    return own, known, seen, ctx


def arguments(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("exe", "root", "rows", "self", "objdir", "objs", "alias", "libnames", "dropped", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--loose", action="append", default=[])
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--jobs", type=int, default=2)
    return ap.parse_args(argv)


def main():
    a = arguments()
    paths, known, seen, ctx = prepare(a)
    found = search([(os.path.basename(p)[:-4], open(p, "rb").read()) for p in paths], known, ctx, a.jobs)
    n, rows = collections.Counter(), []
    for (o, k, x), v, fn, text, kind in sorted(found):
        live = "yes" if (o, k) in seen else "no"
        n[(kind, live)] += 1
        if kind != "unknown" or a.all:
            rows.append((o, fn, "%08x" % v, kind, " ".join(known[v][1][:4]) if v in known else "-", live, text, f"{o}:{k}:{x:x}"))
    with open(a.out, "w", encoding="utf-8") as f:
        f.write("row\tfunction\taddress_written_as_a_number\tstands_there_in_retail\tnames_there\treachable_from_the_entry_point\tinstruction\tplace\n")
        f.writelines("\t".join(q) + "\n" for q in rows)
    print(f"objects {len(paths)}, known addresses {len(known)}; numbers inside the image without a relocation {len(found)}: " +
          (", ".join(f"{k} ({'reached' if r == 'yes' else 'not reached'}) {c}" for (k, r), c in sorted(n.items())) or "none"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
