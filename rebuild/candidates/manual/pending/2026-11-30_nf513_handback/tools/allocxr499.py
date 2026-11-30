#!/usr/bin/env python3
"""allocxr499.py <batch...>: for every ACCEPT alloc row, the retail call target of the constructor call (nf.py xr: the new object's leaf
relocations resolved against the retail bytes) must be the address whose tracker self reads agree_pdb `??0X@@...`, and the relocation's
symbol must be that constructor's spelling class X. Writes batches/<b>/evidence/alloc_xr.tsv; prints OK / BAD counts."""
import sys, os, re, json, subprocess
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
rec = json.load(open(os.environ.get("REC499", W + "/work/st2/rec.json")))
for b in sys.argv[1:]:
    B = f"{W}/batches/{b}"; out = []; bad = 0
    for l in open(f"{B}/RESULTS.tsv").read().splitlines()[1:]:
        f = l.split("\t")
        if f[1] != "ACCEPT" or not f[3].startswith("?Alloc@"): continue
        a = f[0]; X = re.match(r"\?Alloc@(\w+)@@", f[3]).group(1)
        obj = f"{W}/work/wd_{b}n/{a[:2]}/{a[2:4]}/{a}/{a}.obj"
        x = subprocess.run(["python3", f"{W}/tools/nf.py", "xr", a, obj], capture_output=True, text=True).stdout
        ct = [ln.split("\t") for ln in x.splitlines() if "\t??0" in ln]
        v = "BAD no constructor relocation"
        if len(ct) == 1:
            t, sym = ct[0][0], ct[0][1]; r = rec.get(t, {})
            ok = sym.startswith(f"??0{X}@@") and r.get("status") == "agree_pdb" and (r.get("self_leaf") or "").startswith(f"??0{X}@@")
            v = ("OK" if ok else "BAD") + f"\t{t}\t{sym}\t{r.get('status')}\t{r.get('self_leaf')}"
        bad += not v.startswith("OK"); out.append(f"{a}\t{X}\t{v}")
    open(f"{B}/evidence/alloc_xr.tsv", "w").write("address\tclass\tverdict\tretail_call_target\treloc_symbol\ttarget_status\ttarget_self\n" + "\n".join(out) + "\n")
    print(b, "alloc rows", len(out), "BAD", bad)
