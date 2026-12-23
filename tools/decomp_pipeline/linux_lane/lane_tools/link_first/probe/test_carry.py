#!/usr/bin/env python3
"""test_carry.py <work folder>: carry.py on a small made-up repository with two commits; no snapshot and no exe needed. The folder is emptied first.
Every row stands for one reason to compile again or to keep the old object. A stand-in for build_objs.py writes objects from the text of the source
and its headers without comments, so that a changed comment gives the same object, and a changed word another one. Deliberate mistakes: a
header that changes code though the plan keeps the row, a missing object, an old object for a changed row, a copy instead of the link, an object of a
thin row. With FABLE_VC71 and wine the comparison is also run on real objects: one source compiled in two folders, and with another number in it."""
import os
import re
import shutil
import struct
import subprocess
import sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, HERE + "/../gen")
import carry
import coffedit

STANDIN = '''import os, re, sys
sys.path.insert(0, %r); sys.path.insert(0, %r)
import carry, coffedit
only = set(open(sys.argv[2]).read().split()) if len(sys.argv) > 2 else None
t, lp = carry.Tree(os.environ["FABLE_ROOT"]), os.environ["LP"]
os.makedirs(lp + "/obj", exist_ok=True)
kind = lambda a: "thin" if "THIN" in open(t.root + "/" + t.source(a)).read() else "row"
open(lp + "/rows.tsv", "w").write("addr\\tkind\\ttoolset\\tflags\\tincludes\\n" + "".join(f"{a}\\t{kind(a)}\\t\\t\\t\\n" for a in sorted(t.rows)))
for a in t.rows:
    o = f"{lp}/obj/{a}.obj"
    if kind(a) == "thin" or os.path.exists(o) or only is not None and a not in only:
        continue
    text = "".join(open(t.root + "/" + p).read() for p in sorted(t.closure(a)))
    text = " ".join(re.sub(r"//.*", "", text).split()) + " ".join(carry.flags_of(t.rows[a]))
    if os.environ.get("LIE") and "one.h" in text and os.path.basename(lp) == "sample":
        text += "!"
    open(o, "wb").write(coffedit.image([(".data", 0xC0300040, text.encode() + bytes(-len(text) %% 4), [])], [("_x" + a, 0, 0)]))
'''
HEAD = {"one.h": "struct One { int a; };\n", "two.h": "struct Two { int a; };\n", "in/three.h": '#include "four.h"\n', "in/four.h": "struct Four { int a; };\n",
        "bad.h": "#error no\n", "five.h": "struct Five { int a; };\n"}
SRC = {"00000001": '#include "engine/one.h"\nint a1;\n', "00000002": '#include "engine/two.h"\nint a2;\n', "00000003": '#include "engine/five.h"\nint a3;\n', "00000004": "int a4;\n",
       "00000005": "int a5;\n", "00000007": "// THIN\n", "00000008": "int a8;\n", "00000009": '#include "engine/in/three.h"\nint a9;\n', "0000000a": '#include "engine/bad.h"\nint a10;\n',
       "0000000b": "int a11;\n", "0000000c": "int a12;\n"}
WANT = {"00000001": "header", "00000002": "text", "00000003": "same", "00000004": "own", "00000005": "own", "00000006": "own", "00000007": "same", "00000008": "staged",
        "00000009": "text", "0000000a": "text", "0000000b": "same", "0000000c": "own"}


def put(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, "w").write(t)


def tree(root, src, headers, flags, oracle):
    for a, t in src.items():
        put(f"{root}/rebuild/src/compiled/F_{a}.cpp", t)
    for h, t in headers.items():
        put(f"{root}/rebuild/include/engine/{h}", t)
    put(f"{root}/rebuild/build_candidates.ps1", "".join("[pscustomobject]@{\n    Address = '%s'\n    Source = 'F_%s.cpp'\n    CompilerFlags = '%s'\n    Compiler = '%s'\n    }\n" % ((a, a) + flags.get(a, ("/O2", ""))) for a in sorted(src)))
    put(f"{root}/rebuild/oracles/auto-re-candidates.tsv", "address\tname\n" + "".join(f"{a}\t{oracle.get(a, 'f')}\n" for a in sorted(src)))


def main():
    w = os.path.abspath(sys.argv[1])
    shutil.rmtree(w, ignore_errors=True)
    os.makedirs(w + "/tool")
    shutil.copy(HERE + "/carry.py", w + "/tool")
    put(w + "/tool/build_objs.py", STANDIN % (HERE, HERE + "/../gen"))
    git = lambda d, *x: subprocess.run(["git", "-C", d, "-c", "user.name=t", "-c", "user.email=t@t", "-c", "commit.gpgsign=false", *x], check=True, capture_output=True, text=True)
    old, new, lp0, lp = w + "/old", w + "/new", w + "/lp0", w + "/lp"
    tree(old, SRC, HEAD, {}, {})
    git(old, "init", "-q")
    git(old, "add", "-A")
    git(old, "commit", "-qm", "1")
    git(old, "worktree", "add", "-q", "--detach", new)
    src = dict(SRC, **{"00000004": "int a4 = 1;\n", "00000006": "int a6;\n"})
    headers = dict(HEAD, **{"one.h": "struct One { int a; };   // one\n", "two.h": "struct Two { short a; };\n", "in/four.h": "struct Four { short a; };\n", "bad.h": "#error not\n"})
    tree(new, src, headers, {"00000005": ("/O2 /Gy", ""), "0000000c": ("/O2", "qfe")}, {"0000000b": "g"})
    put(new + "/rebuild/candidates/manual/pending/k/FILES.tsv", "file\nrebuild/src/compiled/F_00000008.cpp\tx\n")
    git(new, "add", "-A")
    git(new, "commit", "-qm", "2")
    bad = []

    def ok(what, good, more=""):
        print(("ok      " if good else "FAILED  ") + what + ("" if good else ": " + str(more)[-700:]))
        bad.extend([] if good else [what])
    env = lambda lp, root: dict(os.environ, LP=lp, FABLE_ROOT=root, PYTHONDONTWRITEBYTECODE="1", FABLE_VC71=os.environ.get("FABLE_VC71", w))
    os.makedirs(lp0)
    build = lambda lp, root: subprocess.run([sys.executable, w + "/tool/build_objs.py", "1"], env=env(lp, root), check=True)
    build(lp0, old)

    def run(step, *more, **e):
        r = subprocess.run([sys.executable, w + "/tool/carry.py", step, "--old-lp", lp0, "--old-root", old, "--root", new, "--lp", lp, *more], env=dict(env(lp, new), **e), capture_output=True, text=True)
        return r.returncode, r.stdout + r.stderr
    before = {f: open(f"{lp0}/obj/{f}", "rb").read() for f in os.listdir(lp0 + "/obj")}
    rc, out = run("plan")
    got = {a: q[1] for a, q in carry.read_plan(lp).items()} if rc == 0 else {}
    ok("plan: the group of every row", got == WANT, out + str({a: (g, WANT.get(a)) for a, g in got.items() if g != WANT.get(a)}))
    keep = {a for a, g in WANT.items() if g in ("same", "header") and a != "00000007"}
    ok("plan: the objects that stay, and no others", {f[:-4] for f in os.listdir(lp + "/obj")} == keep, os.listdir(lp + "/obj"))
    build(lp, new)
    rc, out = run("check")
    ok("check: complete", rc == 0 and f"{len(keep)} from the old folder" in out, out)
    rc, out = run("sample")
    ok("sample: equal", rc == 0 and "header 0, same 0" in out, out)
    shutil.rmtree(lp + "/sample")
    rc, out = run("sample", LIE="1")
    ok("sample: a header that changed code is named", rc == 1 and "header 1, same 0" in out and "one.h" in out, out)
    # mistakes in the folder
    o = lambda a, l=lp: f"{l}/obj/{a}.obj"
    os.rename(o("00000004"), w + "/x")
    ok("check: an object is missing", run("check")[0] == 1)
    os.link(o("00000004", lp0), o("00000004"))
    ok("check: the old object for a changed row", run("check")[0] == 1)
    os.remove(o("00000004"))
    os.rename(w + "/x", o("00000004"))
    os.rename(o("00000003"), w + "/x")
    shutil.copy(w + "/x", o("00000003"))
    ok("check: a copy instead of the old file", run("check")[0] == 1)
    os.replace(w + "/x", o("00000003"))
    shutil.copy(o("00000003"), o("00000007"))
    ok("check: an object of a row that is not compiled", run("check")[0] == 1)
    os.remove(o("00000007"))
    ok("check: complete again", run("check")[0] == 0)
    # census
    t0 = carry.Tree(old)
    for a in t0.rows:
        put(f"{w}/cache/{a}.{t0.read(old + '/' + t0.source(a))[0]}.tsv", "#\n")
    os.remove(next(w + "/cache/" + f for f in os.listdir(w + "/cache") if f.startswith("00000003")))
    rc, out = run("census", "--census-root", old, "--cache", w + "/cache")
    miss = set(open(lp + "/cs/rows.txt").read().split()) if rc == 0 else set()
    # 00000003 has no entry, 0000000b another oracle row; 00000001 has another comment in its header only, 00000008 did not change
    ok("census: the rows to read again", miss == {"00000002", "00000003", "00000004", "00000005", "00000006", "00000009", "0000000a", "0000000b", "0000000c"}, out + str(sorted(miss)))
    ok("the old folder is as it was", {f: open(f"{lp0}/obj/{f}", "rb").read() for f in os.listdir(lp0 + "/obj")} == before)
    # the comparison of objects
    img = lambda d=b"\1\2\3\4\0\0\0\0", to="_y", add=0, name="?x@?A0x11111111@@3HA": coffedit.image([(".data", 0xC0300040, d, [(4, to, add)])], [(name, 0, 0)])
    put(w + "/a.obj", "")
    open(w + "/a.obj", "wb").write(img())

    def cmp(b):
        open(w + "/b.obj", "wb").write(b)
        return carry.differ(w + "/a.obj", w + "/b.obj")
    stamp = bytearray(img(name="?x@?A0x22222222@@3HA"))
    struct.pack_into("<I", stamp, 4, 77)
    ok("compare: time stamp and path hash do not count", cmp(bytes(stamp)) == "")
    ok("compare: bytes, target, offset, name count", all(cmp(b) for b in (img(b"\1\2\3\5\0\0\0\0"), img(to="_z"), img(add=4), img(name="?y@?A0x11111111@@3HA"))))
    cl = os.environ.get("FABLE_VC71", "") + "/bin/cl.exe"
    if os.path.exists(cl) and shutil.which("wine"):
        text = 'namespace { struct S { virtual ~S(); int i; }; S::~S() { i = %d; } }\nvoid* f() { return new S; }\nconst char* g() { return "x"; }\ndouble h(double d) { try { return d * 1.5; } catch (int) { return 0; } }\n'
        for d, k in (("p", 5), ("a much longer folder", 5), ("r", 6)):
            put(f"{w}/{d}/s.cpp", text % k)
            win = "Z:" + f"{w}/{d}".replace("/", "\\")
            subprocess.run(["wine", cl, "/nologo", "/c", "/O2", "/Oy", "/W3", "/GX", "/Fo" + win + "\\", win + "\\s.cpp"], capture_output=True, env={k: v for k, v in os.environ.items() if k not in ("CL", "LINK")})
        x = [f"{w}/{d}/s.obj" for d in ("p", "a much longer folder", "r")]
        ok("compare: real objects of two folders are equal, with another number they are not", all(map(os.path.exists, x)) and carry.differ(x[0], x[1]) == "" and carry.differ(x[0], x[2]) != "" and
           open(x[0], "rb").read() != open(x[1], "rb").read())
    else:
        print("not run  compare: real objects (FABLE_VC71 and wine)")
    print("TEST " + ("FAILED" if bad else "OK"))
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
