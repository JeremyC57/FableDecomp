#!/usr/bin/env python3
"""mkns502.py <out.py>: git-free copy of the working tree's tools/decomp_pipeline/naming_status.py (NS_ROOT read only, NS_OVERLAY
checked first for sandbox dry runs, git never run). Rerun before each batch: HEAD moves."""
import sys
src = open("/home/user/FableDecomp/tools/decomp_pipeline/naming_status.py", encoding="utf-8").read()
a = 'ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))\nP = lambda *a: os.path.join(ROOT, *a)\n'
b = ('ROOT = os.environ.get("NS_ROOT", "/home/user/FableDecomp")\nOVL = os.environ.get("NS_OVERLAY", "")   # NF502: overlay first; git disabled\n'
     'def P(*a):\n    if OVL:\n        q = os.path.join(OVL, *a)\n        if os.path.exists(q): return q\n    return os.path.join(ROOT, *a)\n')
g = '    return subprocess.run(["git", "-C", ROOT] + list(a), capture_output=True, text=True, errors="replace").stdout\n'
assert src.count(a) == 1 and src.count(g) == 1
src = src.replace(a, b).replace(g, '    return os.environ.get("NS_HEAD", "worktree")   # NF502: never run git\n')
open(sys.argv[1], "w").write("# NF502 copy of tools/decomp_pipeline/naming_status.py (working tree): git stubbed, NS_ROOT / NS_OVERLAY\n" + src)
