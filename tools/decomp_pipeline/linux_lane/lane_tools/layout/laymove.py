#!/usr/bin/env python3
"""laymove.py (r3, HP38 2026-12-01: a member line ending in ` (empty)` is named, RHP38-2) <- laymove_hp37.py (HP37, 2026-12-01; r2 after the coordinator's RHP37-2 calibration): a re-implementation of NF548's lost
tools/laymove548.py (R484-1 layout check for class-move rows). Same spec shape, same LAYMOVE columns.

usage: laymove_hp37.py <spec.tsv> <out.tsv> <dumpdir> [--new-inc DIR] [--head-inc DIR]
  spec.tsv (no header): address, head_src, head_class, head_field, new_src, new_class, new_member
     head_field / new_member: a data member name, a dotted path into by-value member objects (`CreatureAction.Data`), or `sizeof`
     (the record's sizeof). A plain name (and each dotted part) is looked up among the record's own members first, then through its
     base-class subobjects (any depth, in dump order): an inherited member resolves to its offset in the derived record.
  Each source is dumped with clang MS-ABI (the NF438 precheck flags: i686-pc-windows-msvc, -fms-extensions -fms-compatibility
  -fms-compatibility-version=13.10 -Xclang -fno-wchar, -I rebuild/include, -isystem VC7.1 include); --new-inc / --head-inc put an
  overlay include dir first on that side (FABLE_HDR_OVERLAY's clang equivalent).
  Dump mode: `-fdump-record-layouts-complete` first. If clang crashes (it segfaults on many lane TUs), or a spec record is missing from the
  dump, the source is dumped again with `-fdump-record-layouts` on a FORCING COPY (in <dumpdir>, never the row): the row text with one
  `typedef char hp37_lay_force_<i>[sizeof(<record>)];` per spec record of that side appended, so clang lays out exactly the records the spec
  names. The mode used is written to <dumpdir>/<stem>_<key>.mode. Env LAY_FLAG / LAY_FORCE force one mode (calibration only).
  Offsets are clang's absolute byte offsets inside the named record; a bit-field prints `byte:bitlo-bithi`.
  verdict: SAME_OFFSET (equal offsets, or equal sizeof), DIFF, NO_FIELD (name not found), NO_RECORD (record not dumped).
  Coordinator rule (RHP37-2 interim): only a line with two offsets counts; NO_FIELD / NO_RECORD = gate not met.
"""
import sys, os, re, subprocess, hashlib
from pathlib import Path
R = "/home/user/FableDecomp"; S = os.environ.get("S", "")
args = sys.argv[1:]
def opt(n):
    if n in args: i = args.index(n); v = args[i + 1]; del args[i:i + 2]; return v
    return None
NEW_INC, HEAD_INC = opt("--new-inc"), opt("--head-inc")
spec, out, dd = args[:3]; Path(dd).mkdir(parents=True, exist_ok=True)

def clang(src, inc, flag):
    cmd = ["clang", "-x", "c++", "--target=i686-pc-windows-msvc", "-fms-extensions", "-fms-compatibility",
           "-fms-compatibility-version=13.10", "-w", "-Xclang", "-fno-wchar", "-Xclang", flag]
    if inc: cmd += ["-I" + inc]
    cmd += ["-I" + R + "/rebuild/include", "-isystem", S + "/wine/vc71/include", "-fsyntax-only", src]
    return subprocess.run(cmd, capture_output=True, text=True, errors="replace", timeout=600)

def crashed(r): return r.returncode != 0 and ("PLEASE submit a bug report" in r.stderr or "Stack dump" in r.stderr or r.returncode < 0
                                                or "frontend command failed" in r.stderr)

def force_copy(src, classes, key):
    f = Path(dd) / (Path(src).stem + "_" + key + "_force.cpp")
    f.write_text(open(src, encoding="utf-8", errors="replace").read() + "\n" + "".join(
        "typedef char hp37_lay_force_%d[sizeof(%s)];\n" % (i, c.replace("(anonymous namespace)::", "")) for i, c in enumerate(sorted(classes))))
    return str(f)

def dump(src, inc, classes):
    key = hashlib.sha1((src + "|" + (inc or "") + "|" + ",".join(sorted(classes))).encode()).hexdigest()[:12]
    p = Path(dd) / (Path(src).stem + "_" + key + ".lay"); m = Path(dd) / (Path(src).stem + "_" + key + ".mode")
    if not p.exists():
        lf, lfo = os.environ.get("LAY_FLAG"), os.environ.get("LAY_FORCE")
        if lf or lfo:                                           # calibration: one fixed mode
            s = force_copy(src, classes, key) if lfo == "1" else src
            r = clang(s, inc, lf or "-fdump-record-layouts-complete"); mode = "fixed %s force=%s" % (lf, lfo)
        else:
            r = clang(src, inc, "-fdump-record-layouts-complete"); mode = "complete"
            recs = records(r.stdout)
            if crashed(r) or any(c not in recs for c in classes):
                why = "crash" if crashed(r) else "missing " + ",".join(c for c in classes if c not in recs)
                r = clang(force_copy(src, classes, key), inc, "-fdump-record-layouts"); mode = "fallback plain+force (%s)" % why
        p.write_text(r.stdout); m.write_text(mode + "\n")
        if r.returncode: (Path(dd) / (p.name + ".err")).write_text(r.stderr[-4000:])
    return p.read_text(errors="replace")

LINE = re.compile(r"^\s*([0-9]+(?::[0-9]+-[0-9]+)?)?\s*\|( *)(.*)$")
def norm_name(s):
    s = re.sub(r"^(struct|class|union)\s+", "", s.strip())
    s = re.sub(r"\b(struct|class|union|enum)\s+", "", s)
    s = re.sub(r"\s+\((empty|base|primary base|virtual base)\)$", "", s)
    return re.sub(r"\s+", " ", s)

def records(text):
    """{record name: (root node, sizeof)}; a node = [offset, depth, name, text, is_base, children]."""
    recs = {}
    for blk in text.split("*** Dumping AST Record Layout")[1:]:
        ls = [l for l in blk.splitlines() if "|" in l]
        if not ls: continue
        m = LINE.match(ls[0]); name = norm_name(m.group(3))
        base = len(m.group(2)); root = ["0", 0, None, m.group(3), False, []]; stack = [root]; size = None
        for l in ls[1:]:
            m = LINE.match(l)
            if not m: continue
            body = m.group(3)
            sm = re.search(r"\[sizeof=(\d+)", body)
            if sm: size = int(sm.group(1)); continue
            if m.group(1) is None: continue
            depth = (len(m.group(2)) - base) // 2
            t = body.strip()
            is_base = bool(re.search(r"\((primary base|base|virtual base)\)", t))
            tn = re.sub(r"\s+\(empty\)$", "", t)   # HP38: an empty-class member prints `T name (empty)`; name it like any member
            n = None if tn.endswith(")") else tn.split()[-1].lstrip("*&")
            node = [m.group(1), depth, n, t, is_base, []]
            while len(stack) > 1 and stack[-1][1] >= depth: stack.pop()
            stack[-1][5].append(node); stack.append(node)
        recs.setdefault(name, (root, size))
    return recs

def lookup(node, part):
    """own members first, then each base subobject's (recursively, dump order)."""
    for c in node[5]:
        if not c[4] and c[2] == part: return c
    for c in node[5]:
        if c[4]:
            h = lookup(c, part)
            if h: return h
    return None

def find(recs, cls, path):
    if cls not in recs: return "NO_RECORD"
    root, size = recs[cls]
    if path == "sizeof": return "sizeof=%s" % size
    node = root
    for part in path.split("."):
        node = lookup(node, part)
        if node is None: return "NO_FIELD"
    return node[0]

if __name__ == "__main__":
    rows = [l.rstrip("\n").split("\t") for l in open(spec) if l.strip() and not l.startswith("#")]
    with open(out, "w") as f:
        f.write("address\thead_class\thead_field\thead_off\tnew_class\tnew_member\tnew_off\tverdict\n")
        for a, hs, hc, hf, ns, nc, nm in rows:
            hcl = sorted({r[2] for r in rows if r[1] == hs}); ncl = sorted({r[5] for r in rows if r[4] == ns})
            ho = find(records(dump(hs, HEAD_INC, hcl)), hc, hf); no = find(records(dump(ns, NEW_INC, ncl)), nc, nm)
            if "NO_RECORD" in (ho, no): v = "NO_RECORD"
            elif "NO_FIELD" in (ho, no): v = "NO_FIELD"
            else: v = "SAME_OFFSET" if ho == no else "DIFF"
            f.write("\t".join([a, hc, hf, ho, nc, nm, no, v]) + "\n")
    print(open(out).read())
