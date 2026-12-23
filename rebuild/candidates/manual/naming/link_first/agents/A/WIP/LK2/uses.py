#!/usr/bin/env python3
"""uses.py <objdir> <rows.tsv> <self.tsv> <Fable.exe> <names.txt> <out.tsv> [--jobs N]
Every use of the given names (one symbol per line; '-' = every undefined symbol; '+<file>' = the names of the file and every external
function that an object defines although it is not the self name of a landed row: inline copies and stand-ins) at a place whose retail address is known, with
the retail address that use holds.

Known places, per object:
  row    a landed row's self symbol in its own object: the row's address
  copy   a copy of some landed row's self symbol (one address in self.tsv) in another object
  rtti   a vftable whose class and base retail's type information names, with one table there (rtti.py)
  via    a symbol of the same object that a known place points at: retail's field at that spot gives its address (exception
         handlers, funclets, vftables, switch and unwind tables, inline copies). Followed until nothing new is found.
The bytes of a place outside its relocation fields must equal retail at that address. If they do not, nothing is taken from it:
its uses are written with target `?differs+<offset>` (they prove nothing). A table of addresses only has no such bytes: a vftable
rests on the code that points at it or on the type information, and is read once per address if they name several.
The retail target = retail's field minus the object's addend (REL32: plus the end of the field).
Columns: symbol, object, row (address the place starts at), kind, use (va of the field), reloc type, target, place (symbol).
Uses at places without a known address are counted, one line per symbol, object and function around them, kind `none`, the count in the
column `place`. The column `inside` names the external function or table whose section (or whose exception funclets and tables) the use
sits in. Names the objects define are listed with `none` only if some use can be read."""
import collections
import multiprocessing as mp
import os
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L
import rtti

G = {"defined": False}
RANK = {"row": 0, "copy": 1, "rtti": 2, "via": 3}


def places(o, ob):
    """The known places of one object: {(section, offset): [(end, va, kind, name, first differing offset or None)]}. One entry per
    place, several only for a vftable that the code or the type information puts at several addresses."""
    pe = G["pe"]
    mine = {L.blank(G["self"][a]): a for a in G["covers"].get(o, ()) if a in G["self"]}
    cut, seed = collections.defaultdict(set), []
    for nm, sec, val, scl, isf in ob.syms.values():
        if sec <= 0 or scl not in (2, 3) or nm == ob.secs[sec - 1][0].rstrip(b"\0").decode("latin-1"):
            continue
        b = L.blank(nm)
        code = ob.secs[sec - 1][9] & 0x20
        if L.own_row(nm) in G["covers"].get(o, ()):      # a build copy (gen_cut.py): the row's name belongs to several rows
            cut[sec].add(val)
            seed.append((0, sec, val, int(L.own_row(nm), 16), "row", nm))
            continue
        if not code or isf or b in mine:
            cut[sec].add(val)
        if b in mine:
            seed.append((0, sec, val, int(mine[b], 16), "row", nm))
        elif nm.startswith("??_7") and rtti.expand(nm) in G["rtti"]:
            seed.append((2, sec, val, G["rtti"][rtti.expand(nm)], "rtti", nm))
        elif scl == 2 and len(G["addrs"].get(b, ())) == 1:
            seed.append((1, sec, val, int(next(iter(G["addrs"][b])), 16), "copy", nm))
    rel, got = {}, {}
    work = collections.deque(sorted(seed))
    while work:
        _, sec, off, va, kind, nm = work.popleft()
        old, tab = got.get((sec, off), []), nm.startswith("??_7")
        if old and (any(x[1] == va for x in old) if tab else (old[0][4] is None or RANK[old[0][2]] <= RANK[kind])):
            continue
        if sec not in rel:
            rel[sec] = ob.relocs(sec)
        data = ob.data(sec)
        end = min((x for x in cut[sec] if x > off), default=len(data))
        mask, mine_rel = set(), [r for r in rel[sec] if off <= r[0] < end]
        for ra, _, rt in mine_rel:
            mask.update(range(ra - off, ra - off + L.REL_SIZE.get(rt, 4)))
        e = end - off
        code = ob.secs[sec - 1][9] & 0x20
        while e and (e - 1) not in mask and (data[off + e - 1] in (0xCC, 0x90) if code else data[off + e - 1] == 0):
            e -= 1
        ret = pe.read(va, e)
        bad = next((i for i in range(e) if (i >= len(ret)) or (i not in mask and data[off + i] != ret[i])), None)
        if tab:
            # an object's table can be longer than retail's: it ends at the first slot where retail holds no code address (the
            # locator pointer of the next table, a string). Slots after that have no known address
            for ra, _, rt in sorted(mine_rel):
                t = target(pe, data, ra, rt, va + ra - off) if rt == 6 else None
                if t is None or pe.region(t) != ".text":
                    end = ra
                    break
            mine_rel = [r for r in mine_rel if r[0] < end]
        got[(sec, off)] = (old if tab else []) + [(end, va, kind, nm, bad)]
        if bad is not None:
            continue
        for ra, si, rt in mine_rel:
            s = ob.syms.get(si)
            if not s or s[1] <= 0 or rt not in (6, 0x14):
                continue
            t = target(pe, data, ra, rt, va + ra - off)
            if t is None or pe.region(t) is None:
                continue
            if s[3] == 3 and s[2] == 0 and s[0] == ob.secs[s[1] - 1][0].rstrip(b"\0").decode("latin-1"):
                # a section symbol plus an addend: the place is section + addend
                add = struct.unpack_from("<i", data, ra)[0]
                if add == 0 or add in cut[s[1]]:
                    work.append((3, s[1], add, (t + add) & 0xFFFFFFFF, "via", "%s+%x" % (s[0], add)))
            elif s[2] in cut[s[1]] or s[2] == 0:
                work.append((3, s[1], s[2], t, "via", s[0]))
    return got, rel


def target(pe, data, ra, rt, use):
    v = pe.u32(use)
    if v is None:
        return None
    return (v - struct.unpack_from("<i", data, ra)[0] + (use + 4 if rt == 0x14 else 0)) & 0xFFFFFFFF


def one(o):
    pe, names = G["pe"], G["names"]
    ob = L.Obj(open(f'{G["objdir"]}/{o}.obj', "rb").read())
    more = G["defined"]
    want = {i for i, s in ob.syms.items() if s[1] == 0 and s[3] == 2 and s[2] == 0 and
            (names is None or s[0] in names or more and s[4] and L.blank(s[0]) not in G["addrs"])}
    if more:
        want |= {i for i, s in ob.syms.items() if s[1] > 0 and s[3] in (2, 105) and ob.secs[s[1] - 1][9] & 0x20 and L.blank(s[0]) not in G["addrs"]}
    if not want:
        return []
    got, rel = places(o, ob)
    bysec = collections.defaultdict(list)
    for (sec, off), v in got.items():
        bysec[sec] += [(off,) + x for x in v]
    out, none = [], collections.Counter()
    lead = {s[1]: s[0] for s in ob.syms.values() if s[1] > 0 and s[3] == 2 and s[2] == 0}
    for s in ob.syms.values():                           # else its private function
        if s[1] > 0 and s[3] == 3 and s[2] == 0 and s[4]:
            lead.setdefault(s[1], s[0])
    sp = struct.unpack_from("<I", ob.b, 8)[0]
    assoc = {}                                           # a section that goes with another one (selection 5) -> that section
    for i, s in ob.syms.items():
        if s[1] > 0 and s[3] == 3 and s[2] == 0 and s[0] == ob.secs[s[1] - 1][0].rstrip(b"\0").decode("latin-1") and ob.b[sp + 18 * i + 17]:
            num, sel = struct.unpack_from("<HB", ob.b, sp + 18 * (i + 1) + 12)
            if sel == 5:
                assoc[s[1]] = num

    def inside(k):
        while k not in lead and k in assoc:
            k = assoc[k]
        return lead.get(k, "")
    for k in range(1, len(ob.secs) + 1):
        if ob.secs[k - 1][0].startswith(b".debug"):
            continue
        data = None
        for ra, si, rt in rel[k] if k in rel else ob.relocs(k):
            if si not in want:
                continue
            nm = ob.syms[si][0]
            f = [x for x in bysec.get(k, ()) if x[0] <= ra < x[1]]
            if not f:
                none[(nm, inside(k))] += 1
                continue
            b = min(f, key=lambda x: (x[5] is not None, RANK[x[3]]))
            for off, end, va, kind, n, bad in [x for x in f if x[0] == b[0] and x[4] == b[4]]:
                use = va + ra - off
                if bad is not None:
                    t = "?differs+%x" % bad
                elif rt not in (6, 0x14):
                    t = "?type"
                else:
                    data = data or ob.data(k)
                    v = target(pe, data, ra, rt, use)
                    t = "?outside" if v is None else "%08x" % v
                out.append((nm, o, "%08x" % va, kind, "%08x" % use, "%02x" % rt, t, n, inside(k)))
    out += [(nm, o, "", "none", "", "", "", str(c), f) for (nm, f), c in none.items()]
    return out


def setup(objdir, rowsp, selfp, exe, names):
    rows = L.read_rows(rowsp)
    slf = L.read_self(selfp)
    objs, covers = L.link_set(rows, objdir, slf)
    addrs = collections.defaultdict(set)
    for a, s in slf.items():
        addrs[L.blank(s)].add(a)
    pe = L.PE(exe)
    G.update(pe=pe, rtti=rtti.tables(pe)[0], objdir=objdir, covers=covers, self=slf, addrs=addrs, names=names)
    return objs


def main(argv):
    jobs = 2
    if "--jobs" in argv:
        i = argv.index("--jobs")
        jobs = int(argv[i + 1])
        del argv[i:i + 2]
    if len(argv) != 6:
        sys.exit(__doc__)
    G["defined"] = argv[4].startswith("+")
    names = None if argv[4] == "-" else {x.split("\t")[0] for x in open(argv[4].lstrip("+"), encoding="utf-8").read().splitlines() if x}
    objs = setup(*argv[:4], names)
    st = collections.Counter()
    with mp.get_context("fork").Pool(jobs) as pool, open(argv[5], "w", encoding="utf-8") as f:
        f.write("symbol\tobject\trow\tkind\tuse\treloc\ttarget\tplace\tinside\n")
        read, late = set(), []
        for r in pool.imap(one, objs, chunksize=200):
            for x in r:
                if x[3] != "none" and not x[6].startswith("?"):
                    read.add(x[0])
                elif x[3] == "none" and names is not None and x[0] not in names:
                    late.append(x)
                    continue
                st[x[3] + (" (bytes differ or not readable)" if x[6].startswith("?") else "")] += 1
                f.write("\t".join(x) + "\n")
        for x in late:
            if x[0] in read:
                st["none"] += 1
                f.write("\t".join(x) + "\n")
    print(f"{len(objs)} objects, uses: " + ", ".join(f"{k} {v}" for k, v in sorted(st.items())))


if __name__ == "__main__":
    main(sys.argv[1:])
