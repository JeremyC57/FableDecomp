#!/usr/bin/env python3
"""defcheck.py <wd> <rec.json> <addrs...>: per object, the defined ??_7 vftables, the GetDimensions/??4CVolume refs, and (R499-2) every
relocation symbol bound at an agree_pdb address that differs from that address's self.
Limit (advisor, 2026-11-29): the callee pairs come from nf.py `xr`, which keeps the relocation addend, so a DATA reference at an offset
(`sym+4`) is looked up at the wrong address and passes silently. Calls are exact. For data-side checks use reloc_identity.check, as
NF501's witness501.py `one` does (pending/2026-11-29_nf501_handback/tools/).
"""
import sys, os, json, subprocess, re, glob
wd, recp = sys.argv[1], sys.argv[2]; addrs = sys.argv[3:]
rec = json.load(open(recp))
NF = os.environ.get("NF_PY", os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../../../../rebuild/candidates/manual/pending/2026-11-29_nf499_handback/tools/nf.py"))
for a in addrs:
    objs = [o for o in glob.glob(f"{wd}/**/{a}.obj", recursive=True)]
    if not objs: print(a, "NO_OBJ"); continue
    o = objs[0]
    t = subprocess.run(["objdump", "-t", o], capture_output=True, text=True).stdout
    vt = sorted({l.split()[-1] for l in t.splitlines() if "??_7" in l and "(sec  0)" not in l and "(sec" in l and "scl   2" in l})
    refs = sorted({l.split()[-1] for l in t.splitlines() if re.search(r"GetDimensions@CVolume|\?\?4CVolume@@", l)})
    xp = subprocess.run(["python3", NF, "xr", a, o], capture_output=True, text=True)
    if xp.returncode: print(a, "XR_FAILED", xp.stderr.strip()[-200:]); continue
    x = xp.stdout
    bad = []
    for ln in x.splitlines():
        f = ln.split("\t")
        if len(f) < 2 or not re.match(r"^[0-9a-f]{8}$", f[0]): continue
        r = rec.get(f[0], {})
        if r.get("status") == "agree_pdb":
            good = r.get("pdb_spelling") or r.get("self_leaf") or ""
            if good and f[1] != good and not (f[1].startswith("??_E") and good == "??_G" + f[1][4:]): bad.append(f"{f[0]}:{f[1]}!={good}")
    print(a, "VT=" + ",".join(vt), "REFS=" + ",".join(refs), "CALLEE_BAD=" + ";".join(bad))
