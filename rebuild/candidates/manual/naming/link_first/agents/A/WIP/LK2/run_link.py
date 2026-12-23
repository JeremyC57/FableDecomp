#!/usr/bin/env python3
"""run_link.py <link.exe> <response file> <log> [link options ...]
Runs link.exe on a response file and says where the time goes: the linker's own phase messages (/VERBOSE:LIB) with the seconds since the start, its CPU time and its
largest memory. The whole output goes to the log. Returns the linker's code."""
import collections
import os
import re
import resource
import subprocess
import sys
import time

link, rsp, log, more = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]
wine = [os.environ.get("FABLE_WINE", "wine")] if os.name != "nt" else []
win = lambda p: "Z:" + os.path.abspath(p).replace("/", "\\") if wine else os.path.abspath(p)
env = {k: v for k, v in os.environ.items() if k not in ("LINK", "CL")}
t0, last, codes = time.time(), None, collections.Counter()
p = subprocess.Popen(wine + [link, "@" + win(rsp), "/VERBOSE:LIB"] + more, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env)
with open(log, "wb") as f:
    for l in p.stdout:
        f.write(l)
        s = l.decode("latin-1").strip()
        for c in re.findall(r"\bLNK\d{4}\b", s[:4000])[:1]:
            codes[c] += 1
        kind = "Searching" if s.startswith("Searching") else s if re.match(r"(Starting|Finished|Done|Invoking|Pass|Generat|Creating)", s) else None
        if kind and kind != last:
            print(f"{time.time() - t0:8.0f} s  {s[:120]}", flush=True)
            last = kind
rc = p.wait()
u = resource.getrusage(resource.RUSAGE_CHILDREN)
print(f"{time.time() - t0:8.0f} s  end, rc {rc}; CPU {u.ru_utime:.0f} s in the program, {u.ru_stime:.0f} s in the system; largest process {u.ru_maxrss >> 10} MB; messages " +
      (", ".join(f"{k} {v}" for k, v in sorted(codes.items())) or "none"))
sys.exit(rc)
