#!/usr/bin/env python3
"""test_slots.py <LP folder> <OUT folder> <source root> <census cache> <work folder>
Deliberate mistakes for gen_dropped.py, gen_alias.py, check_alias.py and vft_census.py; each must be noticed. Uses the outputs of a
finished run (README.md) and FABLE_EXE. The altered copy of the exe stays in <work folder> and is removed at the end."""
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
    loose = [x for m in ("lzo1x_f1", "inflate") for x in ("--loose", f"{OUT}/vendor/{m}.obj")]
    run("gen_dropped.py", "--exe", f"{W}/bad.exe", *common, "--members", f"{OUT}/check/members.tsv", *loose, "--out", f"{W}/dropped")
    now = {q[0]: q[4] for q in tsv(f"{W}/dropped/dropped.tsv")[1:]}
    say(all(now[q[0]] == "kept" for q in drop if q[1] == d[1]), f"one changed byte in a function of {d[1]}: none of its objects is left out")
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
