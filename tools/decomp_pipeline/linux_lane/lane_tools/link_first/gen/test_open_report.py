#!/usr/bin/env python3
"""test_open_report.py
The columns `kit` and `claimed_by` of open_report.py on a made-up tree: a kit counts only if it takes the name out of a row or holds another text than the
tree, a claim only while it is open, an announcement only inside its addresses. A name counts as respelled only if
no object defines or uses it."""
import os
import sys
import tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import open_report as R

fails = 0


def say(good, what):
    global fails
    fails += not good
    print(("pass  " if good else "FAIL  ") + what)


def put(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, "w", encoding="utf-8").write(t)


with tempfile.TemporaryDirectory() as d:
    src = "rebuild/src/compiled/00/40/"
    put(f"{d}/tree/{src}A_00401000.cpp", "int a;\n")
    put(f"{d}/tree/{src}B_00402000.cpp", "int b;\n")
    put(f"{d}/kits/K_1/RENAME.tsv", "old\tnew\taddress\tnote\n?x@@3HA\t?y@@3HA\t00403000\tn\n?same@@3HA\t?same@@3HA\t00403000\tn\n?z@@3HA\t?w@@3HA\tall\tn\n")
    put(f"{d}/kits/K_1/stage/{src}A_00401000.cpp", "int a[2];\n")
    put(f"{d}/kits/K_1/stage/{src}B_00402000.cpp", "int b;\n")
    put(f"{d}/kits/K_2/stage/{src}C_00404000.cpp", "int c;\n")
    names, rows = R.pending([d + "/kits"], d + "/tree")
    say({n: {k: v for k, v in x.items()} for n, x in names.items()} == {"?x@@3HA": {"K_1": {"00403000"}}}, "RENAME.tsv: only a real change of a row counts")
    say(dict(rows) == {"00401000": {"K_1"}, "00404000": {"K_2"}}, "staged text: another text or a new file counts, the tree's own text does not")
    put(d + "/GEN9.txt", "00401000\n00402000 B B_KIT 2026-12-23\n")
    put(d + "/NOW.tsv", "address\tagent\n00403000\tNE9\n")
    put(d + "/claims.tsv", "date\taccount\titem\tkind\tstatus\tnote\n"
        "d\tB\t00404000,00405000\tnaming\tclaimed\tB_ONE: text\nd\tB\t00404000\tnaming\treleased\tB_ONE: text\nd\tB\t00406000\tnaming\tclaimed\treleased by A on d\n")
    who = {k: sorted(v) for k, v in R.lanes([d + "/GEN9.txt", d + "/NOW.tsv"], d + "/claims.tsv").items()}
    say(who == {"00401000": ["GEN9"], "00402000": ["GEN9"], "00403000": ["NE9"], "00405000": ["account B: B_ONE"], "00406000": ["account B: released by A on d"]},
        "claims: the last status counts; `released by A` in the note of a claimed row means that A gave it to B")
    put(d + "/known.tsv", "0143bb58-0143bbff\tspan\n?n@@3HA\tname\n")
    f = R.announced(d + "/known.tsv")
    say([f("?a@@3HA", t) for t in ("0143bb57", "0143bb58", "0143bbff", "0143bc00", "")] + [f("?n@@3HA", "")] == [None, "span", "span", None, None, "name"], "announcements: first and last address")
    say(R.announced(None)("?a@@3HA", "0143bb58") is None, "no announcements")
    put(d + "/coff.tsv", "00401000\tD\t?def@@3HA\t.data\t2\n00402000\tU\t?use@@3HA\n00403000\tR\t?def@@3HA\t.text\t?f@@YAXXZ\n")
    n = {"?def@@3HA", "?use@@3HA", "?old@@3HA"}
    say(R.respelled(d + "/coff.tsv", n) == {"?old@@3HA"} and not R.respelled(None, n), "only a name in no object is respelled; without coff.tsv nothing is")
print("TEST " + ("FAILED" if fails else "OK"))
sys.exit(bool(fails))
