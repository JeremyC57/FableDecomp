#!/usr/bin/env python3
"""test_private_names.py --work <folder> --exe Fable.exe --root <source root> --link link.exe --libnames names.tsv --pdb <Ego_r.pdb> --pdb <FableWin.pdb> --pdb-exe <FableWin.exe>
A variable of an anonymous namespace has another name in each source file (?A0x and a hash of the file). A row that uses such a variable of another row can be
bound by retail's address only. This compiles small objects for landed addresses and takes them through the steps of the chain up to gen_data.py:
  00581995 / 0121a8fb   returns / defines ITEM_NAME_TABLE_STRING, two hashes, external
  005c2de1 / 0121ab5a   returns / defines WEAPON_DESCRIPTION_STRING, `const`: private to its file
  0058199b              names ITEM_NAME_TABLE_STRING, but retail has ITEM_ICON_STRING there (a wrong name): it must not get the other variable
Then the real linker: in the image each getter returns the address that the constructor of its variable has, and the third one another."""
import argparse
import os
import re
import shutil
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L

HERE = os.path.dirname(os.path.abspath(__file__))
HEAD = "struct CCharString {{ CCharString(const char*, long); ~CCharString(); void* p; }};\n"
GET = HEAD + "namespace {{ extern {1}CCharString {0}; }}\nconst CCharString& __fastcall Get_{2}() {{ return {0}; }}\n"
DEF = HEAD + 'namespace {{ {1}CCharString {0}("{3}", -1); }}\n'
ROWS = {"00581995": (GET, "ITEM_NAME_TABLE_STRING", "", "00581995", ""), "0121a8fb": (DEF, "ITEM_NAME_TABLE_STRING", "", "", "Item_Name_Table"),
        "005c2de1": (GET, "WEAPON_DESCRIPTION_STRING", "const ", "005c2de1", ""), "0121ab5a": (DEF, "WEAPON_DESCRIPTION_STRING", "const ", "", "Weapon_Descriptions"),
        "0058199b": (GET, "ITEM_NAME_TABLE_STRING", "", "0058199b", "")}
PAIRS = (("00581995", "0121a8fb"), ("005c2de1", "0121ab5a"))
fails = 0


def say(good, what):
    global fails
    fails += not good
    print(("pass  " if good else "FAIL  ") + what)


ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
for x in ("work", "exe", "root", "link", "libnames", "pdb-exe"):
    ap.add_argument("--" + x, required=True)
ap.add_argument("--pdb", action="append", default=[])
a = ap.parse_args()
wine = [os.environ.get("FABLE_WINE", "wine")] if os.name != "nt" else []
win = lambda p: "Z:" + os.path.abspath(p).replace("/", "\\") if wine else os.path.abspath(p)
env = {k: v for k, v in os.environ.items() if k not in ("LINK", "CL")}
W = os.path.abspath(a.work) + "/private_names"
shutil.rmtree(W, ignore_errors=True)
for d in ("obj", "alias", "vft", "cut", "link", "vars", "data"):
    os.makedirs(f"{W}/{d}")
for r, (text, name, const, fn, lit) in ROWS.items():
    open(f"{W}/{r}.cpp", "w").write(text.format(name, const, fn, lit))
cl = subprocess.run(wine + [os.path.join(os.path.dirname(a.link), "cl.exe"), "/nologo", "/c", "/O2", "/Oy", "/W3", "/Fo" + win(W + "/obj") + "\\"] + [win(f"{W}/{r}.cpp") for r in ROWS], capture_output=True, text=True, env=env)
objs = {r: L.Obj(open(f"{W}/obj/{r}.obj", "rb").read()) for r in ROWS if os.path.exists(f"{W}/obj/{r}.obj")}
if len(objs) != len(ROWS):
    sys.exit("cl failed: " + (cl.stdout + cl.stderr)[-800:])


def symbol(r, name):
    return next(s for s in objs[r].syms.values() if name in s[0] and not s[0].startswith(("??_C", "??__")))


for g, d in PAIRS:
    x, y = symbol(g, ROWS[g][1]), symbol(d, ROWS[d][1])
    say(x[0] != y[0] and x[1] == 0 and y[1] > 0, f"two names for one variable: {x[0]} used, {y[0]} defined ({'external' if y[3] == 2 else 'private to its file'})")
# a probe folder with these objects
own = {r: next(s[0] for s in objs[r].syms.values() if s[1] > 0 and s[4] and (s[0].startswith("?Get_") or s[0] == "_$E1")) for r in ROWS}
open(W + "/rows.tsv", "w").write("addr\tkind\ttoolset\tflags\tincludes\n" + "".join(f"{r}\trow\t\t/O2 /Oy /W3\t\n" for r in sorted(ROWS)))
open(W + "/self.tsv", "w").write("".join(f"{r}\t{own[r]}\n" for r in sorted(ROWS)))
undef = sorted({s[0] for ob in objs.values() for s in ob.syms.values() if s[3] == 2 and s[1] == 0 and not s[2]})
open(W + "/unresolved.tsv", "w").write("class\tsymbol\n" + "".join(f"b_missing_data_data\t{n}\n" for n in undef))
open(W + "/unres_names.txt", "w").write("".join(n + "\n" for n in undef))
for f in ("dropped.txt", "dropped.tsv", "dropped_alias.rsp"):
    open(f"{W}/{f}", "w").write("object\trow\tname\tlibrary\tresult\n" if f.endswith("tsv") else "")


def step(script, *args, need=True):
    r = subprocess.run([sys.executable, os.path.join(HERE, script + ".py") if "/" not in script else script, *args], capture_output=True, text=True)
    if r.returncode and need:
        print(r.stdout[-600:] + r.stderr[-1200:])
        sys.exit(f"FAIL  {script} stopped (rc {r.returncode})")


src = ["--exe", a.exe, "--root", a.root, "--rows", W + "/rows.tsv", "--self", W + "/self.tsv"]
ob_, coff, names, drop = ["--objdir", W + "/obj"], ["--coff", W + "/coff.tsv"], ["--libnames", a.libnames], ["--dropped", W + "/dropped.txt"]
libs = ["--libs", os.path.join(os.path.dirname(os.path.abspath(a.libnames)), "../libs/imports.rsp")]
pdb = [x for p in a.pdb for x in ("--pdb", p)]
step(os.path.join(HERE, "../probe/coffscan.py"), W + "/obj", W + "/coff.tsv")
for plus, out in (("", "uses"), ("+", "uses_all")):
    step("uses", W + "/obj", W + "/rows.tsv", W + "/self.tsv", a.exe, plus + W + "/unres_names.txt", f"{W}/{out}.tsv")
step("gen_alias", *src, "--uses", W + "/uses_all.tsv", "--defined", "--unresolved", W + "/unresolved.tsv", *coff, *ob_, *names, *drop, "--out", W + "/alias")
step("vft_census", W + "/obj", W + "/rows.tsv", W + "/self.tsv", a.exe, W + "/alias/names_alias.tsv", a.libnames, a.root, W + "/vft", *drop)
step("gen_cut", *src, *ob_, *coff, "--alias", W + "/alias", "--vft", W + "/vft", *names, *libs, *drop, *pdb, "--out", W + "/cut")
step("check_link", *src, *names, *libs, "--dropped", W + "/dropped.tsv", *ob_, "--vft", W + "/vft/vft_names.tsv", "--objs", W + "/cut/objs.txt", "--alias", W + "/cut/alias.rsp", "--out", W + "/link", need=False)
step("gen_vars", *src, *ob_, "--cut", W + "/cut", *pdb, "--out", W + "/vars")
step("gen_data", *src, *ob_, *coff, "--uses", W + "/uses_all.tsv", "--alias", W + "/alias", "--vft", W + "/vft", "--cut", W + "/cut", "--vars", W + "/vars", "--open", W + "/link/open.tsv",
     *names, *drop, *pdb, "--pdb-exe", a.pdb_exe, "--out", W + "/data")
# the real linker, with every other name forced
paths = open(W + "/data/objs.txt").read().split()
f = W + "/image"
r = subprocess.run(wine + [a.link, "/nologo", "/DLL", "/NOENTRY", "/NODEFAULTLIB", "/FORCE", "/OPT:NOREF", "/OPT:NOICF", "/MAP:" + win(f + ".map"), "/out:" + win(f + ".dll"),
                           "@" + win(W + "/data/alias.rsp")] + [win(p) for p in paths], capture_output=True, text=True, errors="replace", env=env)
if not os.path.exists(f + ".dll"):
    sys.exit("FAIL  no image: " + r.stdout[-800:])
im, at = L.PE(f + ".dll"), {}
for l in open(f + ".map", encoding="latin-1"):
    q = l.split()
    if len(q) >= 4 and re.fullmatch("[0-9a-f]{8}", q[2]) and ":" in q[0]:
        at[(q[1], q[-1].lower().replace(".obj", ""))] = int(q[2], 16)


def place(r):
    """address of the row's own function in the image"""
    return at[(own[r], r)]


ret = {r: im.u32(place(r) + 1) for r in ROWS if own[r] != "_$E1"}                                     # mov eax, address
new = {r: im.u32(place(r) + 8) for r in ROWS if own[r] == "_$E1"}                                     # push -1 ; push text ; mov ecx, address
for g, d in PAIRS:
    say(im.read(place(g), 1) == b"\xb8" and im.read(place(d) + 7, 1) == b"\xb9" and ret[g] == new[d] and im.base < new[d], f"{g} returns the variable that {d} constructs (image: {ret[g]:08x}, {new[d]:08x})")
say(ret["0058199b"] not in new.values(), f"0058199b, whose name is wrong, does not get the variable of 0121a8fb (image: {ret['0058199b']:08x})")
shutil.rmtree(W)
print("TEST " + ("FAILED" if fails else "OK"))
sys.exit(bool(fails))
