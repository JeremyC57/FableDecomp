#!/usr/bin/env python3
"""gen_vendor_objs.py --exe Fable.exe --root <source root> (--names <check>/names.tsv [--not <tag>] | --stubs <list.tsv>) --out <dir>
Build-only: the vendor objects behind the names no import or C runtime library defines. The landed stub at the name's retail
address names the vendor file; lib_verify.py's own routines fetch it and prove it, this script only writes the object:
  <lib>.lib(<member>)     the member is copied out of the vendor's library   (FABLE_LIBSIG_LIBDIRS=tag=dir) and cut down to the proven names: the
                          other functions of the member are landed rows of their own
  <tree>(<file>.asm)      ML 7.10 assembles the vendor file                  (FABLE_THIRDPARTY)
  <tag>(<file>.c)         cl 13.10.3077 compiles the unmodified file         (FABLE_THIRDPARTY, vendor_libs.tsv)
--stubs: landed stubs of vendor source by address (first column); with --rows rows.tsv it is a tag of vendor_libs.tsv instead and means every landed stub of it. The objects of a vendor are written only if every stub of that vendor in the
list is a MATCH, and are cut down to exactly these names, so that they define no landed row a second time; the rest becomes undefined.
--not: a vendor of vendor_libs.tsv that --stubs makes in its own run; its names are left to that run, which cuts the objects (one object of each vendor file in the link).
Writes the objects and vendor.tsv (object, address, result of lib_verify). An object without a MATCH is not written."""
import argparse
import os
import re
import shutil
import sys
import tempfile
from pathlib import Path
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coffedit
import lkcommon as L


def only(b, keep):
    """(object with no other external definition than keep, [external names that could not be taken out])"""
    ob = L.Obj(b)
    names = {s[0] for s in ob.syms.values() if s[1] > 0 and s[3] == 2 and s[2] == 0 and ob.secs[s[1] - 1][9] & coffedit.COMDAT} - set(keep)
    names = {n for n in names if not n.startswith(("??_C@", "__real@"))}                      # strings and constants: pick-any, equal everywhere
    lead = {s[1] for s in ob.syms.values() if s[0] in names and s[1] > 0}
    both = {s[0] for s in ob.syms.values() if s[0] in keep and s[1] in lead}
    if both:
        raise ValueError(f"{sorted(both)[0]} shares a section with another name")
    b = coffedit.cut(b, names)
    d = {s[0] for s in L.Obj(b).syms.values() if s[1] > 0 and s[3] == 2 and not s[0].startswith(("??_C@", "__real@"))}
    if set(keep) - d:
        raise ValueError(f"{sorted(set(keep) - d)[0]} is not defined")
    return b, sorted(d - set(keep))


def stubs(a, LV, pe, cfg):
    log, objs, bad = [], {}, set()
    if a.rows:
        lines = [x for x, (k, _) in sorted(L.read_rows(a.rows).items()) if k == "library" and (LV.parse_claim(Path(LV.catalog_source(int(x, 16))).read_text(encoding="utf-8", errors="replace"))
                                                                                             or {}).get("lib") == a.stubs]
    else:
        lines = open(a.stubs, encoding="utf-8").read().splitlines()
    for l in lines:
        if not re.match(r"[0-9a-f]{8}(\t|$)", l):
            continue
        t = int(l[:8], 16)
        src = LV.catalog_source(t)
        c = LV.parse_claim(Path(src).read_text(encoding="utf-8", errors="replace")) if src else None
        if not c or c["lib"] not in cfg or c["address"] != t:
            log.append(["-", "%08x" % t, c["symbol"] if c else "", "NOT WRITTEN", "no vendor claim in the row"])
            bad.add(c["lib"] if c else "")
            continue
        ok, why = LV.verify(c, pe)[:2]
        log.append([re.split(r"[/\\]", c["member"])[-1].rsplit(".", 1)[0] + ".obj", "%08x" % t, c["symbol"], "MATCH" if ok else "NOT WRITTEN", why[:200]])
        objs.setdefault((c["lib"], c["member"]), []).append(log[-1])
        if not ok:
            bad.add(c["lib"])
    built = {}
    for (lib, member), rows in objs.items():
        if lib not in bad and "" not in bad:
            try:
                built[(lib, member)] = only(open(LV.VL.build_tu(cfg, lib, member)[0], "rb").read(), {x[2] for x in rows})
            except ValueError as e:
                bad.add(lib)
                for x in rows:
                    x[3:] = ["NOT WRITTEN", str(e)]
    for (lib, member), rows in objs.items():
        if bad & {lib, ""}:
            for x in rows:
                x[4] = x[4] if x[3] != "MATCH" else "another stub of the list cannot be used"
                x[0], x[3] = "-", "NOT WRITTEN"
            continue
        b, more = built[(lib, member)]
        open(f"{a.out}/{rows[0][0]}", "wb").write(b)
        if more:
            print(f"{rows[0][0]} also defines (not in a section of their own): {' '.join(more[:5])}")
    return log


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--exe", required=True)
    ap.add_argument("--root", required=True)
    ap.add_argument("--names")
    ap.add_argument("--stubs")
    ap.add_argument("--rows")
    ap.add_argument("--not", dest="other", action="append", default=[])
    ap.add_argument("--out", required=True)
    a = ap.parse_args()
    if bool(a.names) == bool(a.stubs):
        ap.error("either --names or --stubs")
    sys.path.insert(0, f"{a.root}/tools/decomp_pipeline/libsig")
    import coff_lib as C
    import lib_verify as LV
    pe, cfg = LV.LS.PE(a.exe), LV.VL.load_config()
    os.makedirs(a.out, exist_ok=True)
    os.environ["FABLE_EXE"] = a.exe
    os.environ["FABLE_VENDOR_OBJ"] = os.path.abspath(a.out) + "/cache"      # vendor_lib's default is inside the shared vendor tree
    todo, left = {}, []
    for l in open(a.names, encoding="utf-8").read().splitlines()[1:] if a.names else ():
        q = l.split("\t")
        m = re.search(r"; retail has .* at ([0-9a-f]{8})$", q[3])
        if q[2] == "refused" and m:
            c = LV.parse_claim(Path(LV.catalog_source(int(m.group(1), 16))).read_text(encoding="utf-8", errors="replace"))
            if c["lib"] in a.other:
                left.append(q[0])
            else:
                todo[int(m.group(1), 16)] = q[0]
    log, bad = stubs(a, LV, pe, cfg) if a.stubs else [], 0
    bad = sum(x[3] != "MATCH" for x in log)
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
                b = next(m for m in C.Archive(LV.find_libs(c["lib"])[0][1]).members if m.name == c["member"]).data
                keep = {n for t2, n in todo.items() for c2 in [LV.parse_claim(Path(LV.catalog_source(t2)).read_text(encoding="utf-8", errors="replace"))]
                        if (c2["lib"], c2["member"]) == (c["lib"], c["member"]) and LV.verify(c2, pe)[0]}
                b, more = only(b, keep)
                ok, why = not more, why if not more else f"the cut member still defines {more[0]}"
                if ok:
                    open(out, "wb").write(b)
        bad += not ok
        log.append((os.path.basename(out) if ok else "-", "%08x" % t, name, "MATCH" if ok else "NOT WRITTEN", why[:200]))
    open(f"{a.out}/vendor.tsv", "w", encoding="utf-8").write("object\taddress\tsymbol\tresult\treason\n" + "".join("\t".join(x) + "\n" for x in log))
    for x in log:
        print("  ".join(x[:4]), "" if x[3] == "MATCH" else x[4])
    if left:
        print(f"left to the run with --stubs {' '.join(a.other)}: {len(left)} names")
    print(f"vendor names {len(log)}, objects written {len({x[0] for x in log if x[3] == 'MATCH'})}, not written {bad}")


if __name__ == "__main__":
    main()
