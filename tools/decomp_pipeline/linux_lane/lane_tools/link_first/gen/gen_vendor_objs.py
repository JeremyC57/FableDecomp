#!/usr/bin/env python3
"""gen_vendor_objs.py --exe Fable.exe --root <source root> --names <check>/names.tsv --out <dir>
Build-only: the vendor objects behind the names no import or C runtime library defines. The landed stub at the name's retail
address names the vendor file; lib_verify.py's own routines fetch it and prove it, this script only writes the object:
  <lib>.lib(<member>)     the member is copied out of the vendor's library   (FABLE_LIBSIG_LIBDIRS=tag=dir)
  <tree>(<file>.asm)      ML 7.10 assembles the vendor file                  (FABLE_THIRDPARTY)
  <tag>(<file>.c)         cl 13.10.3077 compiles the unmodified file         (FABLE_THIRDPARTY, vendor_libs.tsv)
Writes the objects and vendor.tsv (object, address, result of lib_verify). An object without a MATCH is not written."""
import argparse
import os
import re
import shutil
import sys
import tempfile
from pathlib import Path


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--exe", required=True)
    ap.add_argument("--root", required=True)
    ap.add_argument("--names", required=True)
    ap.add_argument("--out", required=True)
    a = ap.parse_args()
    sys.path.insert(0, f"{a.root}/tools/decomp_pipeline/libsig")
    import coff_lib as C
    import lib_verify as LV
    pe, cfg = LV.LS.PE(a.exe), LV.VL.load_config()
    os.makedirs(a.out, exist_ok=True)
    os.environ["FABLE_EXE"] = a.exe
    os.environ["FABLE_VENDOR_OBJ"] = os.path.abspath(a.out) + "/cache"      # vendor_lib's default is inside the shared vendor tree
    todo = {}
    for l in open(a.names, encoding="utf-8").read().splitlines()[1:]:
        q = l.split("\t")
        m = re.search(r"; retail has .* at ([0-9a-f]{8})$", q[3])
        if q[2] == "refused" and m:
            todo[int(m.group(1), 16)] = q[0]
    log, bad = [], 0
    for t, name in sorted(todo.items()):
        c = LV.parse_claim(Path(LV.catalog_source(t)).read_text(encoding="utf-8", errors="replace"))
        r = LV.verify(c, pe)
        ok, why = r[0], r[1]
        out = f"{a.out}/{re.split(r'[/\\]', c['member'])[-1].rsplit('.', 1)[0]}.obj"
        if ok:
            if c["lib"] in cfg and not c["member"].lower().endswith(".asm"):
                shutil.copy(LV.VL.build_tu(cfg, c["lib"], c["member"])[0], out)
            elif c["member"].lower().endswith(".asm"):
                with tempfile.TemporaryDirectory() as wd:
                    obj, w = LV.assemble_masm(LV.find_thirdparty_source(c), wd)
                    ok, why = bool(obj), why if obj else w
                    if obj:
                        shutil.copy(obj, out)
            else:
                p = LV.find_libs(c["lib"])[0][1]
                open(out, "wb").write(next(m for m in C.Archive(p).members if m.name == c["member"]).data)
        bad += not ok
        log.append((os.path.basename(out) if ok else "-", "%08x" % t, name, "MATCH" if ok else "NOT WRITTEN", why[:200]))
    open(f"{a.out}/vendor.tsv", "w", encoding="utf-8").write("object\taddress\tsymbol\tresult\treason\n" + "".join("\t".join(x) + "\n" for x in log))
    for x in log:
        print("  ".join(x[:4]), "" if x[3] == "MATCH" else x[4])
    print(f"vendor names {len(log)}, objects written {len({x[0] for x in log if x[3] == 'MATCH'})}, not written {bad}")


if __name__ == "__main__":
    main()
