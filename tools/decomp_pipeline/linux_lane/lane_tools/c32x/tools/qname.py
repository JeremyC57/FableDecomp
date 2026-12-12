#!/usr/bin/env python3
"""qname.py <mangled>...: module and name of a mangled MSVC symbol, as `module<TAB>name` (llvm-undname, then the qualified name split at
its last top-level '::'; `_global` for a free function or data). Importable: qname(sym) -> (module, name) or None."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool or worktree tree
import subprocess, sys
def qname(sym):
    try: t = subprocess.run(["llvm-undname", sym], capture_output=True, text=True).stdout.strip().splitlines()[-1]
    except Exception: return None
    if not t or t == sym or t.startswith("error"): return None
    d = 0; end = len(t)
    for i, c in enumerate(t):
        if c == "<": d += 1
        elif c == ">": d -= 1
        elif c == "(" and d == 0: end = i; break
    head = t[:end].rstrip(); d = 0; cut = 0
    for j, c in enumerate(head):
        if c == "<": d += 1
        elif c == ">": d -= 1
        elif c == " " and d == 0: cut = j + 1
    q = head[cut:]; d = 0; k = -1; j = 0
    while j < len(q):
        c = q[j]
        if c == "<": d += 1
        elif c == ">": d -= 1
        elif c == ":" and d == 0 and q[j:j + 2] == "::": k = j; j += 1
        j += 1
    return ("_global", q) if k < 0 else (q[:k], q[k + 2:])
if __name__ == "__main__":
    for s in sys.argv[1:]: print("\t".join(qname(s) or ("?", "?")))
