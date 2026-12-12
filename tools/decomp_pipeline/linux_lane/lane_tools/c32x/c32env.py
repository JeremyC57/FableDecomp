"""c32env.py: the same path conventions as env.sh for the Python tools (import it from the tool's directory or C/)."""
import os, sys
sys.dont_write_bytecode = True
from pathlib import Path
S = os.environ.get("S") or sys.exit("set S to the scratchpad root")
A = os.environ.get("A") or f"{S}/w23/agentC32X"
W = os.environ.get("W") or f"{S}/w23/wt_BEH69"
X = os.environ.get("X") or f"{W}/rebuild/candidates/manual/pending/2026-12-11_codex_pass32_return"
C = str(Path(__file__).resolve().parent)
LT = f"{W}/tools/decomp_pipeline/linux_lane/lane_tools"
def obj(d, a):
    """first <a>.obj under d (verify_and_land's sharded layout), or None"""
    for p in Path(d).rglob(f"{a}.obj"): return str(p)
    return None
def table(path=None):
    """reloc_bindings.tsv rows (symbol, target, witness), header dropped"""
    p = path or f"{W}/rebuild/oracles/reloc_bindings.tsv"
    return [l.rstrip("\n").split("\t") for l in open(p).read().splitlines()[1:] if l.strip()]
def rows_of(run):
    return [a.lower().replace("0x", "") for a in open(f"{A}/runs/{run}/rows.txt").read().split()]
def pdb_sets():
    """{name: set of PDB name-set tags}: egor / fablewin (col 2), egod (carved demangling lines, col 1)"""
    d = {}
    for tag, f, col in (("egor", "egor_pdb_names", 1), ("fablewin", "fablewin_pdb_names", 1), ("egod", "egod_carved_names", 0)):
        p = f"{W}/ghidra_out/{f}.tsv"
        if not os.path.exists(p): continue
        for l in open(p, errors="replace"):
            q = l.rstrip("\n").split("\t")
            if len(q) > col: d.setdefault(q[col], set()).add(tag)
    return d
_SRC = None
def codex_row(a):
    """(dir, source, test) of a Codex pass 32 row, or (None, None, None). The coordinator's grade table verify/ROWS_C32.tsv
    (column `source`) decides when an address is in both rows/ and t1b/ (7 are: 00cf4ec0 00d0ee70 00d0fe80 00d34b30 00d6bac0
    00daadd0 00ee82d0); otherwise rows/<a>/ then t1b/<a>/. test = <dir>/<a>_test.cpp, else the other dir's, else None."""
    global _SRC
    a = a.lower().replace("0x", "")
    if _SRC is None:
        _SRC = {}
        p = f"{X}/verify/ROWS_C32.tsv"
        if os.path.exists(p):
            L = open(p, errors="replace").read().splitlines()
            h = L[0].split("\t"); i = h.index("source") if "source" in h else None
            for l in L[1:]:
                q = l.split("\t")
                if i is not None and len(q) > i and q[i]: _SRC[q[0].lower()] = q[i]
    s = _SRC.get(a)
    if s and os.path.exists(f"{X}/{s}"):
        d = f"{X}/{s.split('/')[0]}/{a}"; src = f"{X}/{s}"
    else:
        d = next((f"{X}/{sub}/{a}" for sub in ("rows", "t1b") if os.path.exists(f"{X}/{sub}/{a}/{a}.cpp")), None)
        if not d: return None, None, None
        src = f"{d}/{a}.cpp"
    # the test: <dir>/<a>_test.cpp, else the other dir's (00cf4ec0 / 00d0ee70 / 00d34b30: graded source in rows/, test in t1b/)
    t = next((c for c in (f"{d}/{a}_test.cpp", f"{X}/rows/{a}/{a}_test.cpp", f"{X}/t1b/{a}/{a}_test.cpp") if os.path.exists(c)), None)
    return d, src, t
