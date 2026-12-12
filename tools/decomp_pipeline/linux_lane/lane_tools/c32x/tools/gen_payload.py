#!/usr/bin/env python3
"""gen_payload.py <outdir> <addr>=<src.cpp>[,<test.cpp>] ...: payload.json + oracle.tsv for NEW rows (not in the catalog) from row files.
module / name as the coordinator's verify/tools/gen_payload.py: name = the catalog name (auto-re-candidates.tsv) else functions.tsv,
module = the build_candidates.ps1 entry's Module, else functions.tsv's (when not _global/_gapscan/_unattributed), else the name's scope;
leaf from the source's `// Leaf:` line;
flags from its `// Flags:` line (the tokens beyond /O2 /Oy /W3, with /Oy- for a full /O1 /Os... set without /Oy, as recheck.py does);
oracle: length = Codex's proven extent ($X/STATUS.tsv proven_body_bytes, as the coordinator's grade), else the catalog length;
bytes cut from FABLE_EXE at the VA (PE section map), else the catalog bytes cut to that length.
Importable: build(outdir, [(addr, src, test)]) -> list of entries."""
import sys, os, re, json, csv
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool tree
import c32env as E
BASE = ["/O2", "/Oy", "/W3"]
def rows_tsv():  # (kept for callers; the oracle no longer uses ROWS.tsv)
    p = f"{E.X}/ROWS.tsv"; d = {}
    if os.path.exists(p):
        for r in csv.DictReader(open(p), delimiter="\t"): d[r["address_va"].lower().replace("0x", "").zfill(8)] = r
    return d
def pe_cut(img):
    import struct
    lf = struct.unpack_from("<I", img, 0x3c)[0]; ns = struct.unpack_from("<H", img, lf + 6)[0]; osz = struct.unpack_from("<H", img, lf + 20)[0]
    ib = struct.unpack_from("<I", img, lf + 24 + 28)[0]; secs = []
    for i in range(ns):
        o = lf + 24 + osz + 40 * i; vs, va, rs, rp = struct.unpack_from("<IIII", img, o + 8); secs.append((va, max(vs, rs), rp))
    def cut(addr, n):
        rva = addr - ib
        for va, sz, rp in secs:
            if va <= rva < va + sz: return img[rp + rva - va: rp + rva - va + n]
        raise ValueError(hex(addr))
    return cut
def build(out, items):
    os.makedirs(out, exist_ok=True)
    cat = {l.split("\t")[0]: l.rstrip("\n").split("\t") for l in open(f"{E.W}/rebuild/oracles/auto-re-candidates.tsv") if "\t" in l}
    fn = {}
    for r in csv.DictReader(open(f"{E.W}/rebuild/manifest/functions.tsv", encoding="utf-8-sig"), delimiter="\t"):
        if r.get("address"): fn[r["address"].lower().replace("0x", "")] = (r.get("name", ""), r.get("module", ""))
    ps = open(f"{E.W}/rebuild/build_candidates.ps1", encoding="utf-8-sig").read(); ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
        if "Address" in kv: ent[kv["Address"].lower()] = kv
    st = {l.split("\t")[0]: l.split("\t") for l in open(f"{E.X}/STATUS.tsv", encoding="utf-8", errors="replace").read().splitlines()[1:]}
    exe = os.environ.get("FABLE_EXE"); cut = pe_cut(open(exe, "rb").read()) if exe and os.path.exists(exe) else None
    auth, orc, info = [], ["address\tname\tlength\tbytes"], ["address\tmodule\tname\tlength\tflags\ttest"]
    for a, src, tst in items:
        s = open(src, encoding="utf-8").read(); t = open(tst, encoding="utf-8").read() if tst and os.path.exists(tst) else ""
        full = cat[a][1] if a in cat else fn.get(a, (f"sub_{a}", "_global"))[0]
        mod, name = full.rsplit("::", 1) if "::" in full else ("_global", full)
        if a in fn and fn[a][1] not in ("", "_gapscan", "_unattributed", "_global"): mod = fn[a][1]
        mod = ent.get(a, {}).get("Module", mod)
        m = re.search(r"^//\s*Leaf:\s*(\S+)", s, re.M); leaf = m.group(1) if m else name
        fm = re.search(r"^//\s*Flags:(.*)$", s, re.M); fl = [f for f in (fm.group(1).split() if fm else []) if f.startswith("/")]
        extra = [f for f in fl if f not in BASE]
        e = dict(address=a, module=mod, name=name, source_cpp=s, test_cpp=t, pass_pattern=f"{a}_TEST PASS", leaf=leaf)
        if extra: e["flags"] = extra
        fo = re.search(r"funclet block offset (0x[0-9a-fA-F]+|\d+)", s)   # an EH unwind funclet grades as a slice of its parent's block (recheck.py)
        if fo and "Unwind@" in name: e["funclet_offset"] = int(fo.group(1), 0)
        if ent.get(a, {}).get("Compiler"): e["compiler"] = ent[a]["Compiler"]
        auth.append(e)
        try: n = int(st[a][3])
        except Exception: n = int(cat[a][2]) if a in cat else 0
        if cut and n: orc.append(f"{a}\t{full}\t{n}\t{cut(int(a, 16), n).hex()}")
        elif a in cat and n and len(cat[a]) > 3 and cat[a][3]: orc.append(f"{a}\t{full}\t{n}\t{cat[a][3][:2 * n]}")
        else: print(a, "no oracle (set FABLE_EXE)")
        info.append(f"{a}\t{mod}\t{name}\t{n or '-'}\t{' '.join(extra) or '-'}\t{os.path.basename(tst) if t else '-'}")
    json.dump({"result": {"authored": auth}}, open(f"{out}/payload.json", "w"))
    open(f"{out}/oracle.tsv", "w").write("\n".join(orc) + "\n"); open(f"{out}/rows_info.tsv", "w").write("\n".join(info) + "\n")
    open(f"{out}/rows.txt", "w").write("".join(e["address"] + "\n" for e in auth))
    return auth
if __name__ == "__main__":
    if len(sys.argv) < 3: sys.exit(__doc__)
    it = []
    for x in sys.argv[2:]:
        a, f = x.split("=", 1); src, _, tst = f.partition(","); it.append((a.lower().replace("0x", ""), src, tst or None))
    print(len(build(sys.argv[1], it)), "rows")
