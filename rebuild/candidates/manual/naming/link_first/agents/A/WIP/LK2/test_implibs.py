#!/usr/bin/env python3
"""test_implibs.py <libs dir> -- <the arguments of a check_implibs.py run that passes, without --link>
Runs check_implibs.py once as given (must pass) and then on inputs with one deliberate mistake each (every one must be caught).
Also runs the generator's ordinal check against the wrong DLL. Works in a temporary directory."""
import os
import re
import shutil
import subprocess
import sys
import tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import implib


def main(argv):
    libs, args = os.path.abspath(argv[0]), argv[2:]
    val = lambda k: args[args.index(k) + 1]
    sys.path.insert(0, val("--root") + "/tools/decomp_pipeline/libsig")
    import coff_lib as C
    rows = [l.split("\t") for l in open(f"{libs}/implibs.tsv", encoding="utf-8").read().splitlines()[1:]]
    uses = open(val("--uses"), encoding="utf-8").read().splitlines(True)
    bad = 0

    def run(what, td, lib=None, edit=None, uedit=None, want=None, refused=None):
        nonlocal bad
        a, d = list(args), f"{td}/{what.replace(' ', '_')}"
        shutil.copytree(libs, d)
        there = lambda p: os.path.realpath(os.path.dirname(p)) == os.path.realpath(libs)          # the list can name the folder through a link
        rsp = open(f"{libs}/imports.rsp").read().splitlines()
        assert any(map(there, rsp)), "imports.rsp names no library of this folder"
        open(f"{d}/imports.rsp", "w").write("".join((f"{d}/{os.path.basename(p)}" if there(p) else p) + "\n" for p in rsp))
        if lib:
            ar = C.Archive(f"{libs}/{lib}")
            recs = [i for _, i in ar.imports()]
            L = edit([(r.symbol, None if r.name_type == 0 else r.export_name, r.hint, r.type_name) for r in recs])
            open(f"{d}/{lib}", "wb").write(implib.build(recs[0].dll, L))
        if uedit:
            open(f"{d}/uses.tsv", "w", encoding="utf-8").writelines(map(uedit, uses))
            a[a.index("--uses") + 1] = f"{d}/uses.tsv"
        a[a.index("--libs") + 1], a[a.index("--out") + 1] = f"{d}/imports.rsp", f"{d}/out"
        r = subprocess.run([sys.executable, HERE + "/check_implibs.py"] + a + ([] if what == "unchanged" else ["--no-verify"]), capture_output=True, text=True)
        n = {q[0]: q[2] for q in (l.split("\t") for l in open(f"{d}/out/names.tsv", encoding="utf-8").read().splitlines())} \
            if os.path.exists(f"{d}/out/names.tsv") else {}
        ok = (r.returncode == 0 and "CHECK OK" in r.stdout) if what == "unchanged" else \
            (want is None or (r.returncode == 1 and re.search(want, r.stdout) is not None)) and all(n.get(s) == "refused" for s in refused or ())
        bad += not ok
        print(("pass  " if ok else "FAIL  ") + what + ("" if ok else "\n" + r.stdout[-600:] + r.stderr[-600:]))
        shutil.rmtree(d)

    def swap(L):
        i, j = (next(k for k, x in enumerate(L) if x[2] == o) for o in (2, 4))
        L[i], L[j] = (L[i][0],) + L[j][1:], (L[j][0],) + L[i][1:]
        return L

    def move(name, to):
        def f(l):
            q = l.split("\t")
            if q[0] == name and re.match(r"[0-9a-f]{8}$", q[6]):
                q[6] = "%08x" % to(int(q[6], 16))
            return "\t".join(q)
        return f

    with tempfile.TemporaryDirectory(dir=os.path.dirname(libs)) as td:
        run("unchanged", td)
        run("two ordinals swapped", td, "wsock32.lib", swap, want="contradicts retail: __imp__bind@12", refused=["__imp__bind@12", "__imp__connect@12"])
        run("one import left out", td, "gdi32.lib", lambda L: L[1:], want=r"without a library record 1;")
        run("one import too many", td, "gdi32.lib", lambda L: L + [("_TextOutA@20", "TextOutA", 0, "CODE")], want=r"does not import 1")
        run("one slot off", td, uedit=move("__imp__timeGetTime@0", lambda t: t + 4), want="contradicts retail: __imp__timeGetTime@0", refused=["__imp__timeGetTime@0"])
        run("body at a wrong address", td, uedit=move("__allmul", lambda t: t + 0x10), refused=["__allmul"])
        mul = next(int(l.split("\t")[6], 16) for l in uses if l.startswith("__allmul\t") and "\t?" not in l and "\tnone\t" not in l)
        run("body of another member", td, uedit=move("__alldiv", lambda t: mul), refused=["__alldiv"])
        run("data at a wrong address", td, uedit=move("___security_cookie", lambda t: t + 4), refused=["___security_cookie"])
        # the generator, with the export table of another DLL behind WSOCK32's name
        w = os.environ.get("TEST_OTHER_DLL")
        if w:
            shutil.copy(w, f"{td}/wsock32.dll")
            r = subprocess.run([sys.executable, HERE + "/gen_implibs.py", "--exe", val("--exe"), "--root", val("--root"), "--uses", val("--uses"), "--out",
                                f"{td}/g", "--ordinals", f"{td}/wsock32.dll"], capture_output=True, text=True)
            n = sum(1 for l in open(f"{td}/g/implibs.tsv") if l.startswith("WSOCK32.dll\t") and "\tREFUSED\t" in l)
            ok = r.returncode == 1 and n == sum(x[0] == "WSOCK32.dll" for x in rows)
            bad += not ok
            print(("pass  " if ok else "FAIL  ") + f"generator refuses ordinals that the DLL does not confirm ({n} refused)")
    print("TEST " + ("FAILED" if bad else "OK"))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
