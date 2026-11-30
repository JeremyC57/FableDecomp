"""vthelp503.py: the helper functions of vtunit500.py (catalog, payload, entry, sandbox, exe), importable without running it."""
import os, re, sys, csv, json, struct, shutil, subprocess, collections
S = os.environ["S"]; R = "/home/user/FableDecomp"
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LT = f"{R}/tools/decomp_pipeline/linux_lane/lane_tools"; CLEAN = f"{LT}/naming_batch/clean.py"
def tsv(p): return list(csv.DictReader(open(p), delimiter="\t")) if os.path.exists(p) else []
def catalog():
    ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower().replace("0x", "")
        if a and kv.get("Source"): ent[a] = kv
    return ent
def rd(p): return open(p, encoding="utf-8", errors="replace").read()
def leaf(t):
    m = re.search(r"^//\s*Leaf:\s*(\S+)", t, re.M); return m.group(1) if m else ""
def exe():
    d = open(os.environ["FABLE_EXE"], "rb").read(); pe = struct.unpack_from("<I", d, 0x3c)[0]
    n, so = struct.unpack_from("<H", d, pe + 6)[0], struct.unpack_from("<H", d, pe + 20)[0]; secs = []
    for i in range(n):
        o = pe + 24 + so + 40 * i; vs, va, rs, rp = struct.unpack_from("<IIII", d, o + 8); secs.append((0x400000 + va, max(vs, rs), rp, d))
    def read(a, k):
        for va, vs, rp, dd in secs:
            if va <= a < va + vs: return dd[rp + a - va: rp + a - va + k]
        return b""
    return read
def calls(read, a, n):
    """retail rel32 call / jmp targets inside [a, a+n) (no bytes are written anywhere)"""
    bb = read(a, n); out = []
    for i in range(len(bb) - 4):
        if bb[i] in (0xE8, 0xE9): out.append((i, (a + i + 5 + struct.unpack_from("<i", bb, i + 1)[0]) & 0xffffffff))
    return out
def payload(path, rows):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    json.dump({"result": {"authored": rows}}, open(path, "w"))
    cat = {}
    for l in open(f"{R}/rebuild/oracles/auto-re-candidates.tsv", encoding="utf-8", errors="replace"):
        a = l.split("\t", 1)[0].lower()
        if a in {r["address"] for r in rows}: cat[a] = "\t".join(l.rstrip("\n").split("\t")[:4])
    open(os.path.join(os.path.dirname(path), "oracle.tsv"), "w").write("address\tname\tlength\tbytes\n" + "".join(cat[r["address"]] + "\n" for r in rows))
def entry(ent, a, src, lf):
    kv = ent[a]; tp = f"{R}/rebuild/tests/{kv['TestSource']}" if kv.get("TestSource") else ""
    d = dict(address=a, module=kv.get("Module", ""), name=a, source_cpp=src, test_cpp=rd(tp) if tp and os.path.exists(tp) else "", leaf=lf,
             pass_pattern=kv.get("PassPattern", f"{a}_TEST PASS"))
    ex = [f for f in kv.get("CompilerFlags", "").split() if f not in ("/O2", "/Oy", "/W3")]
    if ex: d["flags"] = ex
    return d
def sandbox(root, files):
    """root: a FABLE_ROOT whose rebuild/src/compiled holds `files` ({Source: text}) and the repo everywhere else (symlinks)."""
    if os.path.exists(root): subprocess.run(["python3", CLEAN, W, root], capture_output=True)
    os.makedirs(f"{root}/rebuild/src/compiled", exist_ok=True)
    for x in ("docs", "ghidra_out", "refs", "tools"): os.symlink(f"{R}/{x}", f"{root}/{x}")
    for x in os.listdir(f"{R}/rebuild"):     # include is a real dir (its children linked) so `include/../src/compiled` stays in the sandbox
        if x not in ("src", "include"): os.symlink(f"{R}/rebuild/{x}", f"{root}/rebuild/{x}")
    os.makedirs(f"{root}/rebuild/include")
    for x in os.listdir(f"{R}/rebuild/include"): os.symlink(f"{R}/rebuild/include/{x}", f"{root}/rebuild/include/{x}")
    for x in os.listdir(f"{R}/rebuild/src"):
        if x != "compiled": os.symlink(f"{R}/rebuild/src/{x}", f"{root}/rebuild/src/{x}")
    need = collections.defaultdict(set)
    for s in files: need[s.split("/")[0]].add(s.split("/")[1])
    for d1 in os.listdir(f"{R}/rebuild/src/compiled"):
        p1 = f"{R}/rebuild/src/compiled/{d1}"
        if d1 not in need or not os.path.isdir(p1): os.symlink(p1, f"{root}/rebuild/src/compiled/{d1}"); continue
        os.makedirs(f"{root}/rebuild/src/compiled/{d1}")
        for d2 in os.listdir(p1):
            if d2 not in need[d1]: os.symlink(f"{p1}/{d2}", f"{root}/rebuild/src/compiled/{d1}/{d2}"); continue
            os.makedirs(f"{root}/rebuild/src/compiled/{d1}/{d2}")
            for f in os.listdir(f"{p1}/{d2}"):
                if f"{d1}/{d2}/{f}" not in files: os.symlink(f"{p1}/{d2}/{f}", f"{root}/rebuild/src/compiled/{d1}/{d2}/{f}")
    for s, t in files.items(): open(f"{root}/rebuild/src/compiled/{s}", "w", encoding="utf-8").write(t)

