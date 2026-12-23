#!/usr/bin/env python3
"""test_small.py [--pdb <x.pdb> --pdb-exe <its exe>] ...
Tests of the readers that need no snapshot.
  names     gen_vars.py leaves the compiler's exception data alone and takes variables whose names only begin like it
  declared  what gen_data.py reads out of the rows' declarations (sizes, numbers, classes of pointers), on made-up rows; what it does not understand must give 0
  words     Pdb.words() of pdbdata.py (which words of a class are addresses) against the relocation table of the PDB's exe, over all variables of class
            type and arrays of them. check_data.py uses the same words() as gen_data.py, so only this test can see a mistake in it. WRONG lists the variables
            of FableWin.pdb whose type record is of something else (read one by one: Lua's string tables are recorded as Windows structures, an enum
            as a class). Any other contradiction fails, and so does a line of WRONG without one.
            Then three deliberate mistakes in the reader, each of which must be seen."""
import collections
import os
import struct
import sys
import tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_data as D
import gen_vars as V
import pdbdata

fails = 0


def say(good, what):
    global fails
    fails += not good
    print(("pass  " if good else "FAIL  ") + what)


WRONG = {"catnames", "iolibtag", "errornames", "base_funcs", "token2string", "Image::QuantMethod", "aHotKeys"}


def judge(p, e, words):
    """(counts, {names of variables with a word that contradicts the relocation table})"""
    n, bad, names = collections.Counter(), set(), collections.defaultdict(set)
    for nm, d in p.vars.items():
        for at in d if not nm.startswith("?") else ():
            names[at].add(nm)
    for (seg, off), ts in p.typed.items():
        i = next(iter(ts))
        if len(ts) != 1 or p.kind(i) not in ("class", "union", "array") or off % 4:
            continue
        w, z = words(i), p.size(i)
        d = e.read(seg, off, z) if z else None
        if w is None or d is None:
            n["variables whose type cannot be read" if w is None else "variables without first values"] += 1
            continue
        n["variables"] += 1
        for o, v in w.items():
            if o + 4 <= z:
                r, x = e.is_address(seg, off + o), struct.unpack_from("<I", d, o)[0]
                n[{True: "addresses", False: "numbers", None: "not known"}[v] + (", in the table" if r else "" if x else ", zero")] += 1
                if v is False and r or v is True and x and not r:
                    bad |= names[(seg, off)]
    return n, bad


for x in ("__TI1?AVx@@", "_TI1?AVx@@", "__CTA1?AVx@@", "_CTA2?AVx@@", "__CT??_R0?AVx@@@84", "_CT??_R0H@84", "??_7x@@6B@", "??_R0?AVx@@@8", "__real@3f800000", "$SG123", "__sehtable$x"):
    if not V.NOT.match(x):
        say(False, f"names: {x} is taken as a variable")
for x in ("_TIME_TO_LEAVE_SHOUT_MESSAGE", "__TIME__x", "_CTRL_KEYS", "_TITLE", "?TIME_TO_LEAVE@?A0x3d2abf54@@3JB", "_CTAB"):
    if V.NOT.match(x):
        say(False, f"names: the variable {x} is taken as exception data")
say(not fails, "names: exception data and variables that begin like it")
with tempfile.TemporaryDirectory() as d:
    os.makedirs(d + "/rebuild/src/compiled")
    os.makedirs(d + "/rebuild/include/engine")
    put = lambda f, x: open(d + "/rebuild/" + f, "w").write(x)
    put("include/engine/H.h", "typedef unsigned short WORD;\nstruct InHeader { WORD a; float b[3]; };\nextern int g_h[6];\n")
    ROW = {"00000001": """#include "engine/H.h"
extern float g_f[2 * 4]; extern int g_open[]; extern int g_n[N]; extern char* g_p; extern int g_two[3];   // extern int g_f[99];
extern const unsigned short g_2d[5][0x1f]; extern int (*g_fn[4])(void); extern InHeader g_in; extern InHeader g_ins[3];
struct Bits { unsigned int a : 3; }; extern Bits g_bits; struct Ptr { void* a; const char *b; }; extern Ptr g_ptr; struct Mix { void* a; int b; }; extern Mix g_mix;
struct Der : Bits { int x; }; extern Der g_der; extern "C" short c_tab[7]; extern "C" char* c_ptr; extern "C" long c_one;
""", "00000002": "extern int g_two[4]; struct Ptr { void* a; const char *b; }; extern Ptr g_ptr;\n"}
    put("build_candidates.ps1", "".join("[pscustomobject]@{\n    Address = '%s'\n    Source = 'r%s.cpp'\n    }\n" % (x, x) for x in ROW))
    for x, y in ROW.items():
        put(f"src/compiled/r{x}.cpp", y)
    f, bad = D.Facts([], None, d), []

    def want(what, got, need):
        if got != need:
            bad.append(f"{what}: {got}, not {need}")
    for n, k in (("?g_f@@3PAMA", 32), ("?g_open@@3PAHA", 0), ("?g_n@@3PAHA", 0), ("?g_p@@3PADA", 0), ("?g_2d@@3QAY0BP@$$CBGA", 0), ("?g_in@@3UInHeader@@A", 16), ("?g_ins@@3PAUInHeader@@A", 48),
                 ("?g_h@@3PAHA", 24), ("?g_bits@@3UBits@@A", 0), ("?g_ptr@@3UPtr@@A", 0), ("?g_mix@@3UMix@@A", 0), ("?g_der@@3UDer@@A", 0), ("_c_tab", 14), ("_c_ptr", 0), ("_c_one", 4)):
        want("declared " + n, f.declared(n, {"00000001"}), k)
    want("two rows that disagree", f.declared("?g_two@@3PAHA", {"00000001", "00000002"}), 0)
    want("pointers only", f.pointers_only("?g_ptr@@3UPtr@@A", {"00000001", "00000002"}), 8)
    want("a pointer and a number", f.pointers_only("?g_mix@@3UMix@@A", {"00000001"}), 0)
    # `T*` and `T[]` have one spelling: the members of T say something only if the name is known to be an array
    f.shapes["?g_x@@3PAUT@@A"] = f.shapes["?g_t@@3UT@@A"] = 8, {0: False, 4: True}
    for n, form, k, need in (("?g_x@@3PAUT@@A", None, 0, None), ("?g_x@@3PAUT@@A", "pointer", 0, True), ("?g_x@@3PAUT@@A", "array", 8, False), ("?g_x@@3PAUT@@A", "array", 12, True),
                             ("?g_t@@3UT@@A", None, 0, False), ("?g_t@@3UT@@A", None, 4, True), ("?g_t@@3UT@@A", None, 8, None)):
        want(f"decide {n} {form} +{k}", D.decide(n, k, f, form, True, b"\0\0\x40\0")[0], need)
    say(not bad, "declared: " + ("; ".join(bad) if bad else "sizes and words from made-up rows"))
a = sys.argv[1:]
for path, exe in zip(a[1::4], a[3::4]):
    p = pdbdata.Pdb(path)
    e = pdbdata.Exe(exe, p)
    n, bad = judge(p, e, p.words)
    say(bad == WRONG and n["variables"] > 1000 and n["addresses, in the table"] > 400, f"words, {os.path.basename(path)}: " + ", ".join(f"{k} {v}" for k, v in sorted(n.items())) +
        f"; contradictions in {len(bad)} variables, not in the list: {sorted(bad - WRONG)[:5]}, in the list only: {sorted(WRONG - bad)}")
    read = sum(p.words(i) is not None for i in p.full.values())
    print(f"      classes with members {len(p.full)}, read {read}")

    def wrong(name, f):
        _, b = judge(p, e, f)
        say(bool(b - WRONG), f"words, mistake `{name}`: {len(b - WRONG)} more variables contradict")
    old = pdbdata.Pdb._fields
    wrong("addresses four bytes further", lambda i: (lambda w: w and {k + 4: v for k, v in w.items()})(p.words(i)))
    pdbdata.Pdb._fields = lambda self, i: [x for x in old(self, i) if x[1] != "table"] + [(x[0], 0x22) for x in old(self, i) if x[1] == "table"]
    wrong("a virtual table is a number", p.words)
    pdbdata.Pdb._fields = lambda self, i: [(o, 0x22 if isinstance(t, int) and self.kind(t) == "pointer" else t) for o, t in old(self, i)]
    wrong("a pointer is a number", p.words)
    pdbdata.Pdb._fields = old
print("TEST " + ("FAILED" if fails else "OK"))
sys.exit(bool(fails))
