#!/usr/bin/env python3
"""symclass501.py <tag> <addr> <regex>: compile a row's HEAD source (witness501 rule; lock + precheck required) and print objdump -t's
storage class (scl 2 external, 3 static) and section of every symbol matching <regex>. Run under `timeout 900`."""
import sys, os, re, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import witness501 as W
tag, a, rx = sys.argv[1:4]
if W.lock_owner(a) != W.OWNER or a not in W.pre_ok(tag): sys.exit("no lock / precheck " + a)
import verify_and_land as V
sp = W.row_spec(a); wd = W.wdir(tag) / "g" / ("sc_" + a); wd.mkdir(parents=True, exist_ok=True)
try:
    st, _, _ = V.parity_of(V.vc71(sp["src"]), a, sp["leaf"], sp["retail"], wd, V.env(), extra=tuple(sp["extra"]))
    t = subprocess.run(["objdump", "-t", str(wd / (a + ".obj"))], capture_output=True, text=True).stdout
    for l in t.splitlines():
        if re.search(rx, l): print(a, st, re.sub(r"\s+", " ", l.strip())[:220])
finally:
    subprocess.run(["python3", W.CLEAN, str(W.A), str(wd)], capture_output=True)
