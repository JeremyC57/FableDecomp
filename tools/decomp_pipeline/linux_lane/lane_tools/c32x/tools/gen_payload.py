#!/usr/bin/env python3
"""gen_payload.py <outdir> <addr>=<src.cpp>[,<test.cpp>] ...: payload.json + oracle.tsv for NEW rows (not in the catalog) from row files.
module / name come from the Codex ROWS.tsv ($X) or the catalog name (auto-re-candidates.tsv); leaf from the source's `// Leaf:` line;
flags from its `// Flags:` line (the tokens beyond /O2 /Oy /W3, with /Oy- for a full /O1 /Os... set without /Oy, as recheck.py does);
oracle bytes from the catalog when the row is there, else from FABLE_EXE at the row's file offset (ROWS.tsv) and length.
Importable: build(outdir, [(addr, src, test)]) -> list of entries."""
import sys, os, re, json, csv
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool tree
import c32env as E
BASE = ["/O2", "/Oy", "/W3"]
def rows_tsv():
    p = f"{E.X}/ROWS.tsv"; d = {}
    if os.path.exists(p):
        for r in csv.DictReader(open(p), delimiter="\t"): d[r["address_va"].lower().replace("0x", "").zfill(8)] = r
    return d
def build(out, items):
    os.makedirs(out, exist_ok=True); RW = rows_tsv()
    cat = {l.split("\t")[0]: l.rstrip("\n").split("\t") for l in open(f"{E.W}/rebuild/oracles/auto-re-candidates.tsv") if "\t" in l}
    exe = os.environ.get("FABLE_EXE"); img = open(exe, "rb").read() if exe and os.path.exists(exe) else None
    auth, orc, info = [], ["address\tname\tlength\tbytes"], ["address\tmodule\tname\tlength\tflags\ttest"]
    for a, src, tst in items:
        s = open(src, encoding="utf-8").read(); t = open(tst, encoding="utf-8").read() if tst and os.path.exists(tst) else ""
        rw = RW.get(a)
        if rw: mod, name = rw["module"], rw["name"]
        elif a in cat: q = cat[a][1]; mod, name = q.rsplit("::", 1) if "::" in q else ("_global", q)
        else: mod, name = "_global", f"sub_{a}"
        m = re.search(r"^//\s*Leaf:\s*(\S+)", s, re.M); leaf = m.group(1) if m else name
        fm = re.search(r"^//\s*Flags:(.*)$", s, re.M); fl = [f for f in (fm.group(1).split() if fm else []) if f.startswith("/")]
        extra = [f for f in fl if f not in BASE]
        if fl and any(re.match(r"/O[12sxtdgib]", f) for f in fl) and "/Oy" not in fl and "/Oy-" not in extra: extra.append("/Oy-")
        e = dict(address=a, module=mod, name=name, source_cpp=s, test_cpp=t, pass_pattern=f"{a}_TEST PASS", leaf=leaf)
        if extra: e["flags"] = extra
        auth.append(e)
        if a in cat and len(cat[a]) > 3 and cat[a][3]: orc.append("\t".join(cat[a][:4]))
        elif rw and img:
            off, n = int(rw["file_offset"], 16), int(rw["length"]); orc.append(f"{a}\t{mod}::{name}\t{n}\t{img[off:off + n].hex()}")
        else: print(a, "no oracle (set FABLE_EXE)")
        info.append(f"{a}\t{mod}\t{name}\t{rw['length'] if rw else '-'}\t{' '.join(extra) or '-'}\t{os.path.basename(tst) if t else '-'}")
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
