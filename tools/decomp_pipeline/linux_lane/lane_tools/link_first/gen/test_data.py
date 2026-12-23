#!/usr/bin/env python3
"""test_data.py --link link.exe --work <folder> <the arguments of check_data.py> [-- <the arguments of gen_data.py without --exe and --out>]
Tests of gen_data.py and check_data.py. First the real linker on the data object, one row that uses each alias, the objects that define
the variables behind the aliases, and rows that use the other names: in the linked image every use in these rows must hold
the address of the definition check_data.py expects, and any two names of one section must be as far apart as in retail; the same run with
one name moved must fail. Then check_data.py on altered copies: every deliberate mistake must be reported under its own heading. Last gen_data.py
itself on a copy of the exe with a broken end marker, a pixel that is no pixel and another constant: these names must stay open."""
import collections
import os
import re
import shutil
import struct
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_data as K
import check_link as C
import coffedit
import lkcommon as L
import uses as U

G = U.G


def load(p):
    """data.obj as the arguments of coffedit.image(), to alter it and write it again"""
    ob = L.Obj(open(p, "rb").read())
    parts = []
    for k, s in enumerate(ob.secs, 1):
        d = ob.data(k) if s[9] & 0x40 else s[3]
        rel = [(ra, ob.syms[si][1] - 1 if ob.syms[si][1] > 0 and ob.syms[si][3] == 3 else ob.syms[si][0], struct.unpack_from("<I", d, ra)[0]) for ra, si, _ in ob.relocs(k)]
        parts.append([s[0].rstrip(b"\0").decode(), s[9] & 0x00FFFFFF | s[9] & 0xFF000000 & ~0x01000000, d, rel])
    return parts, sorted(((s[0], s[1] - 1, s[2]) for s in ob.syms.values() if s[1] > 0 and s[3] == 2), key=lambda x: (x[1], x[2], x[0]))


def linked(a, state, data, tag):
    """[what is wrong] after the real linker"""
    defs, inner, R, facts = state
    given = dict(l.strip()[15:].split("=", 1) for l in open(a.alias, encoding="utf-8") if l.startswith("/ALTERNATENAME:"))
    ob = L.Obj(open(data, "rb").read())
    mine = {s[0]: s[1] for s in ob.syms.values() if s[1] > 0 and s[3] == 2}
    path = {os.path.basename(p)[:-4]: p for p in open(a.objs).read().split()}
    by = collections.defaultdict(set)
    for x, w, add, t, u, o, _ in R:
        by[x].add(o)
    pick, aliases = set(), {x: y for x, y in given.items() if x in by and x not in defs and y in defs and not y.startswith("??_7")}
    for x, y in aliases.items():
        pick |= {min(by[x]), defs[y][0]}
    for x in list(mine)[::3]:
        if by[x]:                                        # a name without a readable use picks no object
            pick.add(min(by[x]))
    for k in range(1, len(ob.secs) + 1):
        pick |= {defs[ob.syms[si][0]][0] for _, si, _ in ob.relocs(k) if ob.syms[si][0] in defs}
    pick -= {"vft", "data"}
    wine = [os.environ.get("FABLE_WINE", "wine")] if os.name != "nt" else []
    win = lambda p: "Z:" + os.path.abspath(p).replace("/", "\\") if wine else os.path.abspath(p)
    f = f"{a.work}/{tag}"
    open(f + ".rsp", "w").write("".join(f'"{win(path[o])}"\n' for o in sorted(pick)) + f'"{win(data)}"\n')
    r = subprocess.run(wine + [a.link, "/nologo", "/DLL", "/NOENTRY", "/NODEFAULTLIB", "/FORCE", "/OPT:NOREF", "/OPT:NOICF", "/SAFESEH:NO", "/MAP:" + win(f + ".map"), "/out:" + win(f + ".dll"),
                               "@" + win(f + ".rsp"), "@" + win(a.alias)], capture_output=True, text=True, errors="replace", env={k: v for k, v in os.environ.items() if k != "LINK"})
    if not os.path.exists(f + ".dll"):
        return ["no image: " + r.stdout[-300:]]
    twice = {m.group(1) or m.group(2) for l in r.stdout.splitlines() for m in [re.search(r'LNK(?:2005|4006): (?:"[^"]*" \((\S+)\)|(\S+)) already', l)] if m}
    bad = [f"defined twice: {x}" for x in sorted(twice & set(mine))]
    at = {}
    for l in open(f + ".map", encoding="latin-1"):
        m = re.match(r"^ [0-9a-f]{4}:[0-9a-f]{8} +(\S+) +([0-9a-f]{8}) (?:f| ) (?:i| ) (\S+)$", l.rstrip())
        if m:
            at.setdefault(m.group(1), (int(m.group(2), 16), m.group(3)[:-4].lower()))
    im, n, far = L.PE(f + ".dll"), collections.Counter(), collections.defaultdict(collections.Counter)
    for x in mine:
        n["names in the map"] += x in at
    home = {r: o for o, rs in G["covers"].items() for r in rs}
    starts = sorted((int(r, 16), r) for o in pick for r in G["covers"].get(o, ()) if r in G["self"])
    import bisect
    names = {}
    for x, v in at.items():
        names.setdefault((v[1], L.blank(x)), v[0])
    for x, w, add, t, u, o, start in R:
        i = bisect.bisect_right(starts, (u, "~")) - 1
        if o not in pick or i < 0 or home[starts[i][1]] != o or start != starts[i][0]:          # a copy of another function in the object: its place in the image is not the row's
            continue
        r = names.get((o, L.blank(G["self"][starts[i][1]])))
        y = x if x in mine or x in defs else given.get(x)
        if r is None or y not in at or y.startswith("??_") or not (x in mine or x in aliases):
            continue
        v = im.u32(r + u - starts[i][0])
        n["uses of data.obj" if x in mine else "uses of aliases"] += 1
        if v is None or (v - add) & 0xFFFFFFFF != at[y][0]:
            bad.append(f"{x[:60]} in {o}: does not hold the address of {y[:60]}")
        if y in mine:
            far[mine[y]][at[y][0] - t] += 1
    for k, c in far.items():
        if len(c) > 1:
            bad.append(f"section {k}: {sum(c.values()) - max(c.values())} uses at another distance than in retail")
    print(f"  {tag}: {len(pick)} objects and the data object; names of data.obj {len(mine)}, " + ", ".join(f"{k} {v}" for k, v in n.items()) + f"; aliases covered {len(aliases)}")
    for x in (".dll", ".lib", ".exp", ".map", ".rsp"):
        if os.path.exists(f + x):
            os.remove(f + x)
    return bad


def main():
    argv, own, gen = sys.argv[1:], {}, []
    if "--" in argv:
        gen = argv[argv.index("--") + 1:]
        argv = argv[:argv.index("--")]
    for x in ("--link", "--work"):
        i = argv.index(x)
        own[x[2:]] = argv[i + 1]
        del argv[i:i + 2]
    a = K.arguments(argv)
    a.link, a.work = own["link"], own["work"]
    os.makedirs(a.work, exist_ok=True)
    state, fails = K.collect(a), 0
    pe, facts, defs = G["pe"], state[3], state[0]

    def say(ok, what, why=""):
        nonlocal fails
        fails += not ok
        print(("pass  " if ok else "FAIL  ") + what + (f": {why}" if why else ""))
    errs, _ = K.judge(state, a.data, a.alias)
    say(not errs, "the data object as generated", " ".join(errs[0]) if errs else "")
    parts, names = load(a.data)
    place = {n: (k, v) for n, k, v in names}
    used = collections.defaultdict(list)
    for x, w, add, t, u, o, _ in state[2]:
        used[x].append(t)
    base = {place[x][0]: t[0] - place[x][1] for x, t in used.items() if x in place}
    f = a.work + "/data.obj"

    def write(p, n):
        open(f, "wb").write(coffedit.image([tuple(x) for x in p], n))
        return f
    write(parts, names)
    say(not K.judge(state, f, a.alias)[0], "the same object read and written again")
    p = linked(a, state, a.data, "linked")
    say(not p, "the real linker", "; ".join(p[:3]))
    x = next(n for n in names if len(used[n[0]]) > 3 and n[1] == 1)
    moved = [(n, k, v + 4 if n == x[0] else v) for n, k, v in names]
    p = linked(a, state, write(parts, moved), "moved")
    say(bool(p), f"the real linker, {x[0][:40]} moved by 4", p[0] if p else "")

    def wrong(what, kind, p=parts, n=names, alias=a.alias):
        e = K.judge(state, write(p, n), alias)[0]
        hit = [y for y in e if y[0] == kind]
        say(bool(hit), what, (" ".join(hit[0]) + f" ({len(e)} errors)")[:170] if hit else f"not noticed under `{kind}` ({len(e)} errors)")

    def patch(k, off, value=None, rel=None):
        """the parts with one word changed and its relocation replaced (rel) or removed"""
        q = [list(x) for x in parts]
        d = bytearray(q[k][2])
        if value is not None:
            struct.pack_into("<I", d, off, value)
        q[k][2], q[k][3] = bytes(d), [r for r in q[k][3] if r[0] != off] + ([(off,) + rel] if rel else [])
        return q
    wrong("a name at a wrong address", "address", n=moved)
    for k, x in enumerate(parts):
        # an address that a name holds (not a string's neighbour): written as retail's plain value, and set to zero
        r = next((r for r in x[3] if any(kk == k and v == r[0] for _, kk, v in names)), None) if not isinstance(x[2], int) else None
        if r:
            wrong("an address written as a number", "words", patch(k, r[0], pe.u32(base[k] + r[0])))
            wrong("a pointer that ends somewhere else", "bytes", patch(k, r[0], rel=(r[1], r[2] + 4)))
            break
    END = max(s[1] + max(s[2], s[3]) for s in pe.secs)
    rel = {(k, r[0]) for k, x in enumerate(parts) if not isinstance(x[2], int) for r in x[3]}
    numbers = [(k, w, n) for n, k, v in names if not isinstance(parts[k][2], int) and facts.size(n) and facts.size(n) >= 4 and not v & 3
               for w in range(v, v + facts.size(n) - 3, 4) if (k, w) not in rel and pe.base <= struct.unpack_from("<I", parts[k][2], w)[0] < END]
    k, w, n = numbers[0]
    v = struct.unpack_from("<I", parts[k][2], w)[0]
    wrong(f"a number written as an address ({n[:40]})", "words", patch(k, w, rel=(0, v - base[0])))
    # the size of an array cut short: the words behind the cut are treated like a gap
    k, w, n = next(x for x in numbers if x[1] > place[x[2]][1])
    wrong(f"a size cut short ({n[:40]})", "words", patch(k, w, 0))
    k = max(range(len(parts)), key=lambda k: isinstance(parts[k][2], int))
    q = [list(x) for x in parts]
    q[k][2] -= 4096
    wrong("the last 4 KB of .bss missing", "address", q)
    al = dict(l.strip()[15:].split("=", 1) for l in open(a.alias, encoding="utf-8") if l.startswith("/ALTERNATENAME:"))
    x, y = next((x, y) for x, y in al.items() if y in defs and x in used and x not in defs and pe.region(used[x][0]) == ".data" and not y.startswith("??_"))
    t = used[x][0]
    k = next(k for k in base if base[k] <= t < base[k] + (parts[k][2] if isinstance(parts[k][2], int) else len(parts[k][2])) and pe.region(base[k]) == pe.region(t))
    wrong(f"a second variable where an object has one ({x[:40]})", "double", n=names + [(x, k, t - base[k])])
    wrong(f"a second definition of {y[:40]}", "double", n=names + [(y, k, t - base[k])])
    gap = next((k, w) for k, d in enumerate(parts) if not isinstance(d[2], int) for w in range(0, len(d[2]), 4)
               if d[2][w:w + 4] == b"\0\0\0\0" and (k, w) not in rel and pe.base <= pe.u32(base[k] + w) < END)
    wrong("a gap word that keeps a value inside the image", "gaps", patch(*gap, pe.u32(base[gap[0]] + gap[1])))
    # the same with the right relocation: a string's address
    k, w = next((k, w) for k, d in enumerate(parts) if not isinstance(d[2], int) for w in range(0, len(d[2]), 4) if (k, w) not in rel and d[2][w:w + 4] == b"\0\0\0\0" and
                base[0] <= pe.u32(base[k] + w) < base[0] + len(parts[0][2]) and pe.read(pe.u32(base[k] + w) - 1, 1) == b"\0")
    wrong("a gap word written as an address", "words", patch(k, w, rel=(0, pe.u32(base[k] + w) - base[0])))
    k, w = next((k, w) for k, d in enumerate(parts) if not isinstance(d[2], int) for w in range(0, len(d[2]), 4) if (k, w) not in rel and 0 < struct.unpack_from("<I", d[2], w)[0] < pe.base)
    wrong("another first value", "bytes", patch(k, w, struct.unpack_from("<I", parts[k][2], w)[0] ^ 1))
    g = a.work + "/alias.rsp"
    z = next(y2 for x2, y2 in al.items() if y2 in defs and x2 in used and x2 not in defs and y2 != y and not y2.startswith("??_") and used[x2][0] != t)
    open(g, "w", encoding="utf-8").write("".join(f"/ALTERNATENAME:{m}={z if m == x else v}\n" for m, v in al.items()))
    wrong(f"an alias to a variable at another address ({x[:40]})", "object", alias=g)
    x, y = next((x, y) for x, y in al.items() if y.startswith("??_7") and x in used and x not in defs and "@@3" in x)
    z = next(y2 for x2, y2 in al.items() if y2.startswith("??_7") and x2 in used and x2 not in defs and "@@3" in x2 and used[x2][0] != used[x][0])
    open(g, "w", encoding="utf-8").write("".join(f"/ALTERNATENAME:{m}={z if m == x else v}\n" for m, v in al.items()))
    wrong(f"an alias to another virtual table ({x[:40]})", "tables", alias=g)
    # an alias to an import, or, when the rows name every import as the libraries do, one of a variable that is sent to an import
    x, y = next(((x, y) for x, y in al.items() if y.startswith("__imp_") and x in used), None) or next((x, y) for x, y in al.items() if x in used and x not in defs)
    z = next(n for n in sorted(G["slots"]) if n.startswith("__imp_") and G["slots"][n] not in (G["slots"].get(y), used[x][0]))
    open(g, "w", encoding="utf-8").write("".join(f"/ALTERNATENAME:{m}={z if m == x else v}\n" for m, v in al.items()))
    wrong(f"an alias to another import ({x[:40]})", "imports", alias=g)
    # an address behind the end of a variable: fine in a comparison, not in a use that could read it
    ends = [(x, add, u, start) for x, w, add, t, u, o, start in state[2] if x in place and facts.size(x) and add >= facts.size(x)]
    x, add, u, start = next(e for e in ends if K.D.compares(pe, e[3], e[2]))
    y = next((v[4], v[6]) for v in state[2] if v[0] in place and v[2] == 0 and not K.D.compares(pe, v[6], v[4]))
    say(all(K.D.compares(pe, e[3], e[2]) or pe.region(used[e[0]][0]) != ".rdata" for e in ends) and not K.D.compares(pe, y[1], y[0]), f"an address that is only compared with ({x[:40]}+{add:x} at {u:08x}), and one that is used ({y[0]:08x})")
    for y in (f, g):
        os.remove(y)
    # vertex tables, classes of plain bytes, constants named after their value
    D, good = K.D, pe.b
    vt = next(n for n in place if n.endswith("@@3QBU_D3DVERTEXELEMENT9@@B") and D.vertex_table(pe, n, used[n][0], used[n][0] + 0x400))
    px = next(n for n in place if facts.bytes_class(n, {o for x, w, add, t, u, o, _ in state[2] if x == n}) and set(pe.read(used[n][0], 36)) == {0, 1})
    who = {o for x, w, add, t, u, o, _ in state[2] if x == px}
    size = facts.bytes_class(px, who)
    co = next(x for x, y in al.items() if D.CONSTANT.match(y) and x in used and x not in defs and len({t for z in used if z == y for t in used[z]}) > 1)
    vend, at = D.vertex_table(pe, vt, used[vt][0], used[vt][0] + 0x400), used[px][0]

    def other(*changes):
        """the exe with bytes changed: (address, new byte)"""
        b = bytearray(good)
        for va, v in changes:
            b[pe.off(va)] = v
        return bytes(b)
    marker, pixel, value = (used[vt][0] + vend - 4, 16), (at + 5, 2), (used[co][0] + 2, good[pe.off(used[co][0] + 2)] ^ 0x40)
    say(D.plain_bytes(pe, size, at, size + 4) == size, f"plain bytes with another distance, all 0 or 1 ({px[:40]})")
    pe.b = other(marker, pixel)
    say(D.vertex_table(pe, vt, used[vt][0], used[vt][0] + vend) is None, f"a vertex table without its end marker ({vt[:40]})")
    say(D.plain_bytes(pe, size, at, size) == size and not D.plain_bytes(pe, size, at, size + 4), "plain bytes with a byte that is 2: only the distance counts")
    pe.b = other(value)
    e = [y for y in K.judge(state, a.data, a.alias)[0] if y[0] == "object"]
    say(bool(e), f"another value where a constant is used ({co[:40]})", " ".join(e[0])[:120] if e else "")
    pe.b = good
    source = facts.base
    facts.base = a.work + "/src/"
    for o in who & set(facts.src):
        os.makedirs(os.path.dirname(facts.base + facts.src[o]), exist_ok=True)
        text = open(source + facts.src[o], encoding="utf-8", errors="replace").read()
        open(facts.base + facts.src[o], "w", encoding="utf-8").write(re.sub(r"unsigned char Bits\[\d+\];", "unsigned char* Next; unsigned char Bits[32];", text))
    say(facts.bytes_class(px, who) is None, "a class that is not only bytes")
    facts.base = source
    shutil.rmtree(a.work + "/src")
    if gen:
        open(a.work + "/other.exe", "wb").write(other(marker, value))
        subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), "gen_data.py"), *gen, "--exe", a.work + "/other.exe", "--out", a.work + "/gen"], capture_output=True)
        res = {q[0]: q for q in (l.rstrip("\n").split("\t") for l in open(a.work + "/gen/names.tsv", encoding="utf-8"))}
        say(res[vt][5] != "end marker" and res[co][1] == "open", "gen_data.py on an exe with a broken marker and another constant", f"{res[vt][1]} {res[vt][8] or res[vt][5]}; {res[co][8]}")
        shutil.rmtree(a.work + "/gen")
        os.remove(a.work + "/other.exe")
    print("TEST " + ("FAILED" if fails else "OK"))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
