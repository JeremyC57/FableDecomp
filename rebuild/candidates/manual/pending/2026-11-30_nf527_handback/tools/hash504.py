#!/usr/bin/env python3
"""hash504.py [--overlay DIR] <Source path under rebuild/src/compiled>...: the R503-6 row hash, computed by the working tree's own
naming_status.row_sha1 (thin / fold row: its bytes then every ../src/compiled/ file it includes; NS_OVERLAY files first), loaded from
tracker/ns505.py (mkns502 copy of the tree's naming_status.py, git stubbed). Prints `<source>\t<sha1>`."""
import os, sys, importlib.util
a = sys.argv[1:]
if a and a[0] == "--overlay": os.environ["NS_OVERLAY"] = a[1]; a = a[2:]
os.environ.setdefault("NS_ROOT", "/home/user/FableDecomp"); sys.dont_write_bytecode = True
here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sp = importlib.util.spec_from_file_location("ns505", f"{here}/tracker/ns505.py"); m = importlib.util.module_from_spec(sp)
sys.argv = ["ns505"]; sp.loader.exec_module(m)
for s in a: print(f"{s}\t{m.row_sha1(s)}")
