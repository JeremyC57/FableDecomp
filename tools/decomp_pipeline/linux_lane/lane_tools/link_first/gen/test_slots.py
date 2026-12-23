#!/usr/bin/env python3
"""test_slots.py <LP folder> <OUT folder> <source root> <census cache> <work folder>
Deliberate mistakes for gen_dropped.py, gen_alias.py, check_alias.py and vft_census.py; each must be noticed. Uses the outputs of a
finished run (README.md; unres_names.txt = the names given to uses.py) and FABLE_EXE. The altered copy of the exe stays in <work folder> and is removed at the end."""
import os
import re
import struct
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L

HERE = os.path.dirname(os.path.abspath(__file__))
LP, OUT, ROOT, CACHE, W = sys.argv[1:6]
EXE, fails = os.environ["FABLE_EXE"], []


def run(tool, *a):
    return subprocess.run([sys.executable, f"{HERE}/{tool}", *a], capture_output=True, text=True)


def tsv(p):
    return [l.split("\t") for l in open(p, encoding="utf-8").read().splitlines()]


def say(ok, what):
    print("pass " if ok else "FAIL ", what)
    if not ok:
        fails.append(what)


def altered(changes):
    """changes: [(va, function old dword -> new dword)]"""
    b = bytearray(open(EXE, "rb").read())
    h = struct.unpack_from("<I", b, 0x3c)[0]
    base, first = struct.unpack_from("<I", b, h + 52)[0], h + 24 + struct.unpack_from("<H", b, h + 20)[0]
    for va, fn in changes:
        for i in range(struct.unpack_from("<H", b, h + 6)[0]):
            _, v, rs, r = struct.unpack_from("<IIII", b, first + 40 * i + 8)
            if v <= va - base < v + rs:
                o = va - base - v + r
                struct.pack_into("<I", b, o, fn(struct.unpack_from("<I", b, o)[0]) & 0xffffffff)
    open(f"{W}/bad.exe", "wb").write(b)


def shorten(b, table, slot, pad):
    """object bytes with one slot of a table taken out; pad: the last slot is repeated, so that the length stays"""
    b, ob = bytearray(b), L.Obj(b)
    sec = next(s[1] for s in ob.syms.values() if s[0] == table and s[1] > 0)
    h, s = 20 + 40 * (sec - 1), ob.secs[sec - 1]
    rel = sorted(ob.relocs(sec))
    keep = [r for r in rel if r[0] != 4 * slot]
    new = [(ra - 4 * (ra > 4 * slot), i, ty) for ra, i, ty in keep]
    if pad:
        new.append((new[-1][0] + 4,) + new[-1][1:])
    else:
        struct.pack_into("<I", b, h + 16, s[3] - 4)
        struct.pack_into("<H", b, h + 32, len(new))
    for k, x in enumerate(new):
        struct.pack_into("<IIH", b, s[5] + 10 * k, *x)
    return bytes(b)


def main():
    os.makedirs(W, exist_ok=True)
    common = ["--root", ROOT, "--rows", f"{LP}/rows.tsv", "--self", f"{LP}/self.tsv", "--objdir", f"{LP}/obj", "--coff", f"{LP}/coff.tsv"]
    drop = tsv(f"{OUT}/dropped/dropped.tsv")[1:]
    d = next(q for q in drop if q[4] == "left out" and q[1].startswith("loose("))
    names, copies = tsv(f"{OUT}/vft/vft_names.tsv")[1:], tsv(f"{OUT}/vft/vft_copies.tsv")[1:]
    ncop = {}
    for q in copies:
        ncop.setdefault(q[0], []).append(q)
    t = next(q for q in names if q[7] == "all right" and int(ncop[q[0]][0][4]) >= 4)
    altered([(int(d[2].split()[0], 16), lambda x: x ^ 1), (int(t[1], 16) + 4, lambda x: x + 0x10)])
    loose = [x for m in ("vendor/lzo1x_f1", "vendor/inflate", "strmbase/renbase", "strmbase/amfilter", "strmbase/ctlutil") for x in ("--loose", f"{OUT}/{m}.obj")
             if os.path.exists(f"{OUT}/{m}.obj")]
    whole = [x for m in ("lzo1x_f1", "inflate") for x in ("--loose", f"{OUT}/vendor/{m}.obj")]      # gen_dropped.py takes whole vendor members only
    run("gen_dropped.py", "--exe", f"{W}/bad.exe", *common, "--members", f"{OUT}/check/members.tsv", *whole, "--out", f"{W}/dropped")
    now = {q[0]: q[4] for q in tsv(f"{W}/dropped/dropped.tsv")[1:]}
    say(all(now[q[0]] == "kept" for q in drop if q[1] == d[1]), f"one changed byte in a function of {d[1]}: none of its objects is left out")
    kept = next((q for q in drop if q[3] and "=" not in q[3] and q[4] == "left out" and not any(x in q[3] for x in ("_z_inflate ", "__RTC"))
                 and q[1] == d[1] and "caller" in q[3]), None)
    if kept:                                             # the extra helper name of a left-out object, used by an object that stays
        with open(f"{W}/coff.tsv", "w", encoding="latin-1") as f:
            f.write(open(f"{LP}/coff.tsv", encoding="latin-1").read() + f"00401067\tU\t{kept[3].split()[0]}\t\t\t\t\t1\n")
        run("gen_dropped.py", "--exe", EXE, *[f"{W}/coff.tsv" if x == f"{LP}/coff.tsv" else x for x in common], "--members", f"{OUT}/check/members.tsv", *whole,
            "--out", f"{W}/dropped")
        os.remove(f"{W}/coff.tsv")
        say({q[0]: q[4] for q in tsv(f"{W}/dropped/dropped.tsv")[1:]}[kept[0]] == "kept", f"another object uses {kept[3]}: {kept[0]} is not left out")
    run("vft_census.py", f"{LP}/obj", f"{LP}/rows.tsv", f"{LP}/self.tsv", f"{W}/bad.exe", f"{OUT}/alias/names_alias.tsv",
        f"{OUT}/check/names.tsv", ROOT, f"{W}/vft", "--dropped", f"{OUT}/dropped/dropped.txt")
    say({q[0]: q[7] for q in tsv(f"{W}/vft/vft_names.tsv")[1:]}[t[0]] == "none right", "one changed slot in retail: the table is no longer right")
    al = {q[0]: q[3] for q in tsv(f"{OUT}/alias/names_alias.tsv")[1:] if q[2] == "alias"}
    uses, n, two = tsv(f"{OUT}/uses.tsv"), {}, None
    for q in uses[1:]:
        if q[0] in al and re.fullmatch("[0-9a-f]{8}", q[6]):
            n[q[0]] = n.get(q[0], 0) + 1
            if n[q[0]] == 2:
                q[6], two = "%08x" % (int(q[6], 16) + 0x10), q[0]
                break
    open(f"{W}/uses.tsv", "w", encoding="utf-8").write("\n".join("\t".join(q) for q in uses) + "\n")
    run("gen_alias.py", "--exe", EXE, *common, "--uses", f"{W}/uses.tsv", "--unresolved", UNRES, "--libnames", f"{OUT}/check/names.tsv",
        "--dropped", f"{OUT}/dropped/dropped.txt", "--out", f"{W}/alias")
    say({q[0]: q[2] for q in tsv(f"{W}/alias/names_alias.tsv")[1:]}[two] == "contradiction", "a second address in one use: no alias")
    # a name with a body of its own and only one fact: one more use that cannot be read must cost it the alias
    q = next(q for q in tsv(f"{OUT}/alias/defined.tsv")[1:] if q[3] == "yes" and q[5] == "1" and q[7] == "0" and not q[8])
    for n, want in ((0, "alias"), (1, "one_fact")):
        open(f"{W}/uses.tsv", "w", encoding="utf-8").write(open(f"{OUT}/uses_all.tsv", encoding="utf-8").read() + f"{q[0]}\t00401067\t\tnone\t\t\t\t1\t\n" * n)
        run("gen_alias.py", "--exe", EXE, *common, "--uses", f"{W}/uses.tsv", "--defined", "--unresolved", UNRES, "--libnames", f"{OUT}/check/names.tsv",
            "--dropped", f"{OUT}/dropped/dropped.txt", "--out", f"{W}/alias")
        got = {x[0]: x[2] for x in tsv(f"{W}/alias/names_alias.tsv")[1:]}[q[0]]
        say(got == want, f"{q[0][:70]} with {n} unreadable use(s) that stay: {got}")
    # a table with a middle slot taken out: a name behind it reads the wrong word of retail and must get no alias
    uses = tsv(f"{OUT}/uses.tsv")
    good = {q[0] for q in tsv(f"{OUT}/alias/slots.tsv")[1:] if q[3] == "good"}
    lines = {}
    for q in uses[1:]:
        if q[0] in good:
            lines.setdefault(q[0], []).append(q)
    slots = {(q[0], q[1]): int(q[3]) for q in copies}
    pe = L.PE(EXE)
    s, q = next((s, v[0]) for s, v in sorted(lines.items()) if len(v) == 1 and pe.u32(int(v[0][4], 16) - 4) != int(v[0][6], 16) and
                3 <= (int(v[0][4], 16) - int(v[0][2], 16)) // 4 < slots[(v[0][7], v[0][1])] - 3)
    k, o = (int(q[4], 16) - int(q[2], 16)) // 4, q[1]
    subprocess.run(["rm", "-rf", f"{W}/obj", f"{W}/one"])
    subprocess.run(["cp", "-rs", os.path.abspath(f"{LP}/obj"), f"{W}/obj"], check=True)
    os.makedirs(f"{W}/one")
    src = open(f"{LP}/obj/{o}.obj", "rb").read()
    for pad in (False, True):
        for d in ("obj", "one"):
            if os.path.lexists(f"{W}/{d}/{o}.obj"):
                os.remove(f"{W}/{d}/{o}.obj")
            open(f"{W}/{d}/{o}.obj", "wb").write(shorten(src, q[7], k - 1, pad))
        run("uses.py", f"{W}/one", f"{LP}/rows.tsv", f"{LP}/self.tsv", EXE, f"{OUT}/unres_names.txt", f"{W}/one.tsv")
        new = tsv(f"{W}/one.tsv")[1:]
        open(f"{W}/uses.tsv", "w", encoding="utf-8").write("\n".join("\t".join(x) for x in [u for u in uses if u[1] != o] + new) + "\n")
        run("gen_alias.py", "--exe", EXE, "--root", ROOT, "--rows", f"{LP}/rows.tsv", "--self", f"{LP}/self.tsv", "--objdir", f"{W}/obj", "--coff", f"{LP}/coff.tsv",
            "--uses", f"{W}/uses.tsv", "--unresolved", UNRES, "--libnames", f"{OUT}/check/names.tsv", "--dropped", f"{OUT}/dropped/dropped.txt", "--out", f"{W}/alias")
        got = {x[0]: x for x in tsv(f"{W}/alias/names_alias.tsv")[1:]}[s]
        moved = any(x[0] == s and x[6] != q[6] for x in new)
        say(moved and got[2] != "alias", f"slot {k - 1} taken out of {q[7]} in {o}{', length kept' if pad else ''}: {s} gets no alias ({got[2]}: {got[8]})")
    subprocess.run(["rm", "-rf", f"{W}/obj", f"{W}/one"])
    # vft.obj with two slots of one table exchanged: check_link.py must see both
    if os.path.exists(f"{OUT}/cut/vft.obj"):
        os.makedirs(f"{W}/cut", exist_ok=True)
        b = bytearray(open(f"{OUT}/cut/vft.obj", "rb").read())
        rel = struct.unpack_from("<I", b, 20 + 24)[0] + 10 * (struct.unpack_from("<I", b, 20 + 36)[0] >> 24 & 1)
        k = next(k for k in range(50) if b[rel + 10 * k + 4:rel + 10 * k + 8] != b[rel + 10 * k + 14:rel + 10 * k + 18])
        x, y = rel + 10 * k + 4, rel + 10 * k + 14
        b[x:x + 4], b[y:y + 4] = b[y:y + 4], b[x:x + 4]
        open(f"{W}/cut/vft.obj", "wb").write(b)
        open(f"{W}/cut/tables_written.tsv", "w").write(open(f"{OUT}/cut/tables_written.tsv").read())
        open(f"{W}/cut/objs.txt", "w").write(open(f"{OUT}/cut/objs.txt").read().replace(f"{OUT}/cut/vft.obj", f"{W}/cut/vft.obj"))
        r = run("check_link.py", "--exe", EXE, "--root", ROOT, "--rows", f"{LP}/rows.tsv", "--self", f"{LP}/self.tsv", "--objdir", f"{LP}/obj", "--objs", f"{W}/cut/objs.txt",
                "--alias", f"{OUT}/cut/alias.rsp", "--libnames", f"{OUT}/check/names.tsv", "--libs", f"{OUT}/libs/imports.rsp", "--dropped", f"{OUT}/dropped/dropped.tsv", *loose, "--out", f"{W}/link")
        n = re.search(r"tables written: right (\d+), same 0, other (\d+), no_row 0, open 0", r.stdout)
        say(bool(n) and n.group(2) == "2", "two slots exchanged in vft.obj: check_link.py finds 2 wrong slots")
    args = [ROOT, f"{LP}/rows.tsv", CACHE, f"{OUT}/alias/names_alias.tsv"]
    say(run("check_alias.py", *args).returncode == 0, "the true aliases pass the census check")
    say(run("check_alias.py", *args, "--break", "1").returncode == 1, "one alias at the next row's address fails it")
    print("TEST " + ("FAILED" if fails else "OK"))
    return 1 if fails else 0


UNRES = next(p for p in (f"{LP}/coffanon/unresolved.tsv", f"{LP}/unresolved.tsv") if os.path.exists(p))
if __name__ == "__main__":
    try:
        sys.exit(main())
    finally:
        if os.path.exists(f"{W}/bad.exe"):
            os.remove(f"{W}/bad.exe")
