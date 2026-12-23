#!/usr/bin/env python3
"""carry.py <step> --old-lp DIR --old-root TREE --root TREE --lp DIR [...]
Carries a probe folder forward to a newer commit without compiling every row again (build_objs.py compiles what is missing).

  plan     compares the two trees and writes <lp>/plan.tsv: addr, group, reason. Then links the objects that stay from the old folder (hard link,
           never a copy; no other file is shared). Groups:
             own      the row's source, a row it includes, its flags or its toolset changed: compile
             text     only headers changed, and the preprocessed text (gcc -E, both trees) differs or could not be made: compile
             staged   a kit that came between the two commits staged the row (its FILES.tsv or rows.txt), nothing above holds: compile
             header   only headers changed and the text is the same: keep the old object, `sample` proves it on some of them
             same     nothing in its include closure changed: keep the old object
           gcc is not cl. Its text only ever adds rows to the compile list; the proof for the kept ones is `sample`.
  sample   compiles --count kept `header` rows (at least two includers of every changed header, the rest at random) and --control `same` rows
           again in <lp>/sample, and compares each object with the kept one: sections, relocations, symbols; not the time stamp, the
           paths in .file and .debug$S and the path hash of anonymous namespaces. A difference among the `same` rows means that the comparison is wrong, one among
           the `header` rows that a header changed code: the exit code is 1 and the row and its changed headers are named.
  check    the folder is complete: one object for each row that is compiled, none for the others, and every kept object is still the
           old folder's file (same inode) while every compiled one is not.
  census   --census-root TREE (the tree that the census cache belongs to) --cache DIR: links the cache to <lp>/cs/census/cache without the entries of rows
           whose source, headers, flags or oracle row changed since that tree, and lists the rows to read again in <lp>/cs/rows.txt for drv.py.

`compile_failures`: a row whose object is missing after build_objs.py is reported by `check`. The old folder is only read."""
import argparse, collections, concurrent.futures, hashlib, os, random, re, struct, subprocess, sys, time

INC = re.compile(rb'^[ \t]*#[ \t]*include[ \t]*["<]([^">\n]+)[">]', re.M)
ANON = re.compile(rb"\?A0x[0-9a-f]{8}")


class Tree:
    """a source tree: its catalog and what each row includes"""
    def __init__(self, root):
        self.root = os.path.abspath(root)
        self.files = {}
        text = open(f"{root}/rebuild/build_candidates.ps1", encoding="utf-8-sig").read()
        self.rows = {}
        for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", text, re.S):
            kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
            if "Address" in kv:
                self.rows[kv["Address"].lower()] = kv
        self.incdir = self.root + "/rebuild/include"

    def read(self, path):
        if path not in self.files:
            try:
                b = open(path, "rb").read()
                self.files[path] = hashlib.sha1(b).hexdigest(), [x.decode("latin1").replace("\\", "/") for x in INC.findall(b)]
            except OSError:
                self.files[path] = None
        return self.files[path]

    def source(self, addr):
        return "rebuild/src/compiled/" + self.rows[addr]["Source"]

    def closure(self, addr):
        """{path below the tree: sha1} of the row's source and all it includes from the tree. As cl does it: the folder of the including
        file, the folders of the files that include that one, then rebuild/include. A file of the compiler itself is not listed."""
        top = self.root + "/" + self.source(addr)
        seen, todo = {}, [(top, (os.path.dirname(top),))]
        while todo:
            path, dirs = todo.pop()
            if path in seen:
                continue
            got = self.read(path)
            if got is None:
                seen[path] = ""
                continue
            seen[path] = got[0]
            for i in got[1]:
                for d in dirs + (self.incdir,):
                    p = os.path.normpath(d + "/" + i)
                    if self.read(p):
                        todo.append((p, (os.path.dirname(p),) + dirs))
                        break
        return {p[len(self.root) + 1:]: h for p, h in seen.items()}


def head(root):
    return subprocess.run(["git", "-C", root, "rev-parse", "HEAD"], capture_output=True, text=True, check=True).stdout.strip()


def flags_of(kv):
    return kv.get("CompilerFlags", "").split()


def text_of(root, source, flags):
    """sha1 of the preprocessed text, or None when gcc could not finish"""
    d = [f.replace("/D", "-D", 1) for f in flags if f.startswith("/D")]
    if not any(f in ("/MD", "/MDd", "/MT", "/MTd") for f in flags):
        d.append("-D_USE_ANSI_CPP")
    else:
        d.append("-D_MT")
        d += ["-D_DLL"] if any(f.startswith("/MD") for f in flags) else []
    if any(f.startswith(("/GX", "/EH")) for f in flags):
        d.append("-D_CPPUNWIND")
    if "/GR" in flags:
        d.append("-D_CPPRTTI")
    r = subprocess.run(["gcc", "-E", "-P", "-w", "-undef", "-nostdinc", "-x", "c++", "-std=c++98", "-D_MSC_VER=1310", "-D_WIN32", "-D_M_IX86=600",
                        *d, "-I" + os.environ["FABLE_VC71"] + "/include", "-Irebuild/include", source], cwd=root, capture_output=True)
    return hashlib.sha1(r.stdout).hexdigest() if r.returncode == 0 else None


def compare_trees(old, new, workers, only=None):
    """{addr: (group, reason)} without the `staged` group, and {addr: changed headers}"""
    out, headers = {}, {}
    for a, kv in new.rows.items():
        if a not in old.rows:
            out[a] = "own", "new row"
            continue
        kv0 = old.rows[a]
        c0, c1 = old.closure(a), new.closure(a)
        diff = sorted(p for p in set(c0) | set(c1) if c0.get(p) != c1.get(p))
        src = [p for p in diff if p.startswith("rebuild/src/")]
        if flags_of(kv) != flags_of(kv0) or kv.get("Compiler", "") != kv0.get("Compiler", ""):
            out[a] = "own", "flags"
        elif src:
            out[a] = "own", src[0]
        elif diff:
            out[a] = "header", ""
            headers[a] = diff
        else:
            out[a] = "same", ""

    def texts(a):
        t1 = text_of(new.root, new.source(a), flags_of(new.rows[a]))
        return a, t1, t1 and text_of(old.root, old.source(a), flags_of(new.rows[a]))
    with concurrent.futures.ThreadPoolExecutor(workers) as ex:
        for a, t1, t0 in ex.map(texts, sorted(headers)):
            if t1 is None or t0 is None:
                out[a] = "text", "gcc could not finish"
            elif t0 != t1:
                out[a] = "text", ",".join(headers[a])
    return out, headers


def kit_rows(root, old, new):
    """(row lists that kits brought or changed between the commits, the rows they name): FILES.tsv (each staged file) and rows.txt"""
    base = "rebuild/candidates/manual/"
    names = subprocess.run(["git", "-C", root, "diff", "--diff-filter=AM", "--name-only", old, new, "--", base + "pending", base + "batches"],
                           capture_output=True, text=True, check=True).stdout.split("\n")
    lists = [n for n in names if re.search(r"/(FILES\.tsv|rows\.txt|ROWS\.txt)$", n) and "/logs/" not in n]
    rows = set()
    for k in lists:
        t = subprocess.run(["git", "-C", root, "show", f"{new}:{k}"], capture_output=True, text=True, check=True).stdout
        if k.endswith("FILES.tsv"):
            rows.update(x.lower() for x in re.findall(r"^rebuild/src/compiled/\S*_([0-9a-fA-F]{8})\.cpp\t", t, re.M))
        else:
            rows.update(x.lower() for x in re.findall(r"^\s*(?:0x)?([0-9a-fA-F]{8})\b", t, re.M))
    return lists, rows


def canon(b):
    """an object without what depends on when and where it was compiled"""
    b = ANON.sub(b"?A0x________", b)
    _, nsec, _, symp, nsym, opt, _ = struct.unpack_from("<HHIIIHH", b, 0)
    strt = symp + 18 * nsym

    def name(raw):
        if raw[:4] == b"\0\0\0\0":
            o = strt + struct.unpack_from("<I", raw, 4)[0]
            return b[o:b.index(b"\0", o)]
        return raw.rstrip(b"\0")
    syms, i, short = [], 0, {}
    while i < nsym:
        p = symp + 18 * i
        val, sec, typ, scl, aux = struct.unpack_from("<IhHBB", b, p + 8)
        short[i] = name(b[p:p + 8]), val, sec
        a = b[p + 18:p + 18 + 18 * aux]
        if scl == 3 and aux == 1 and val == 0 and sec > 0:       # section symbol: its checksum follows from the data compared below
            a = a[:8] + b"\0\0\0\0" + a[12:]
            if short[i][0] == b".debug$S":
                a = b""
        if scl != 103:                                           # .file: the source's path, longer or shorter in another folder
            syms.append([short[i], typ, scl, a])
        i += 1 + aux
    for s in syms:
        if s[2] == 105:                                          # weak: the default, by name instead of its number
            s[3] = short[struct.unpack_from("<I", s[3], 0)[0]], s[3][4:8]
    secs = []
    for s in range(nsec):
        nm, vs, va, size, raw, rel, _, nrel, _, ch = struct.unpack_from("<8sIIIIIIHHI", b, 20 + opt + 40 * s)
        if nm == b".debug$S":
            secs.append((nm, ch))
            continue
        secs.append((nm, ch, size, b[raw:raw + size] if raw else b"",
                     [(r[0], r[2], short[r[1]]) for r in (struct.unpack_from("<IIH", b, rel + 10 * k) for k in range(nrel))]))
    return secs, syms


def differ(p, q):
    a, b = (canon(open(x, "rb").read()) for x in (p, q))
    if a == b:
        return ""
    if len(a[0]) != len(b[0]):
        return f"{len(a[0])} and {len(b[0])} sections"
    for x, y in zip(a[0], b[0]):
        if x != y:
            return f"section {x[0].rstrip(bytes(1)).decode()}: " + next(n for n, u, v in zip(("name", "kind", "size", "bytes", "relocations"), x, y) if u != v)
    return "symbols"


def rows_tsv(path):
    return {q[0]: q for q in (l.split("\t") for l in open(path).read().split("\n")[1:]) if len(q) > 1}


def read_plan(lp):
    return {q[0]: q for q in (l.split("\t") for l in open(f"{lp}/plan.tsv").read().split("\n")[1:]) if len(q) == 4}


def put(path, text):
    """write a file anew; the old name goes first, so that a hard link never leads into another folder"""
    if os.path.lexists(path):
        os.unlink(path)
    open(path, "w").write(text)


def link_dir(src, dst, names):
    os.makedirs(dst, exist_ok=True)
    n = 0
    for x in names:
        if not os.path.lexists(f"{dst}/{x}"):
            os.link(f"{src}/{x}", f"{dst}/{x}")
            n += 1
    return n


def plan(a):
    t = time.time()
    old, new = Tree(a.old_root), Tree(a.root)
    got, headers = compare_trees(old, new, a.workers)
    c0, c1 = head(a.old_root), head(a.root)
    kits, listed = kit_rows(a.root, c0, c1)
    extra = 0
    for x in listed & set(got):
        if got[x][0] in ("same", "header"):
            got[x] = "staged", ""
            extra += 1
    os.makedirs(a.lp, exist_ok=True)
    put(f"{a.lp}/SNAPSHOT.txt", c1 + "\n")
    put(f"{a.lp}/plan.tsv", "addr\tgroup\treason\theaders\n" + "".join(f"{x}\t{g}\t{r}\t{','.join(headers.get(x, []))}\n" for x, (g, r) in sorted(got.items())))
    kinds = rows_tsv(f"{a.old_lp}/rows.tsv")
    keep = [x + ".obj" for x, (g, _) in got.items() if g in ("same", "header") and kinds[x][1] in ("row", "fat") and os.path.exists(f"{a.old_lp}/obj/{x}.obj")]
    n = link_dir(f"{a.old_lp}/obj", f"{a.lp}/obj", keep)
    print(f"{c0[:10]} -> {c1[:10]}: rows {len(old.rows)} -> {len(new.rows)}; " + ", ".join(f"{k} {v}" for k, v in sorted(collections.Counter(g for g, _ in got.values()).items())))
    print(f"changed headers {len({h for v in headers.values() for h in v})}; kit row lists {len(kits)} with {len(listed)} rows, {extra} of them not changed otherwise")
    print(f"objects kept {len(keep)} (linked now {n}); {time.time() - t:.0f} s")


def sample(a):
    pl, kinds = read_plan(a.lp), rows_tsv(f"{a.lp}/rows.tsv")
    rnd = random.Random(open(f"{a.lp}/SNAPSHOT.txt").read())
    pool = [x for x in sorted(pl) if pl[x][1] == "header" and kinds[x][1] in ("row", "fat")]
    rnd.shuffle(pool)
    by = collections.defaultdict(list)
    for x in pool:
        for h in pl[x][3].split(","):
            by[h].append(x)
    pick = {}
    for h in sorted(by, key=lambda h: len(by[h])):
        have = sum(1 for x in pick if h in pl[x][3].split(","))
        for x in by[h][:]:
            if have >= 2:
                break
            if x not in pick:
                pick[x] = h
                have += 1
    byhdr = len(pick)
    for x in pool:
        if len(pick) >= a.count:
            break
        pick.setdefault(x, "")
    same = [x for x in sorted(pl) if pl[x][1] == "same" and kinds[x][1] in ("row", "fat")]
    ctl = rnd.sample(same, min(a.control, len(same)))
    d = f"{a.lp}/sample"
    os.makedirs(d, exist_ok=True)
    put(f"{d}/only.txt", "".join(x + "\n" for x in list(pick) + ctl))
    for f in os.listdir(d + "/obj") if os.path.isdir(d + "/obj") else ():
        if f[:-4] not in pick and f[:-4] not in ctl:
            os.unlink(f"{d}/obj/{f}")
    r = subprocess.run([sys.executable, os.path.dirname(os.path.abspath(__file__)) + "/build_objs.py", str(a.workers), f"{d}/only.txt"],
                       env=dict(os.environ, LP=d, FABLE_ROOT=os.path.abspath(a.root)), capture_output=True, text=True)
    if r.returncode:
        sys.exit("build_objs.py: " + r.stderr[-600:])
    bad, wrong = [], 0
    for x in list(pick) + ctl:
        new = f"{d}/obj/{x}.obj"
        why = differ(f"{a.lp}/obj/{x}.obj", new) if os.path.exists(new) else "no object"
        if why:
            wrong += x in ctl
            bad.append((x, pl[x][1], why, pl[x][3]))
    put(f"{d}/differ.tsv", "addr\tgroup\tdifference\tchanged headers\n" + "".join("\t".join(q) + "\n" for q in bad))
    print(f"kept `header` rows {len(pool)} under {len(by)} changed headers; compiled again {len(pick)} ({byhdr} for two includers of each header) and {len(ctl)} `same` rows")
    print(f"objects that differ: header {len(bad) - wrong}, same {wrong}")
    for q in bad[:20]:
        print("  ", *q)
    sys.exit(bool(bad))


def check(a):
    pl, kinds = read_plan(a.lp), rows_tsv(f"{a.lp}/rows.tsv")
    want = {x for x, q in kinds.items() if q[1] in ("row", "fat")}
    have = {f[:-4] for f in os.listdir(f"{a.lp}/obj")}
    bad = [f"{x}: no object" for x in sorted(want - have)] + [f"{x}: an object, but its row is not compiled ({kinds[x][1] if x in kinds else 'no row'})" for x in sorted(have - want)]
    kept = made = 0
    for x in sorted(want & have):
        q = f"{a.old_lp}/obj/{x}.obj"
        shared = os.path.exists(q) and os.path.samefile(q, f"{a.lp}/obj/{x}.obj")
        keep = x in pl and pl[x][1] in ("same", "header")
        kept, made = kept + shared, made + (not shared)
        if shared and not keep:
            bad.append(f"{x}: has to be compiled again ({pl[x][1]}), but it is the old object")
        if keep and not shared and os.path.exists(q):
            bad.append(f"{x}: is not the old folder's file")
    print(f"objects {len(have)}: {kept} from the old folder, {made} compiled; mistakes {len(bad)}")
    for b in bad[:20]:
        print("  ", b)
    sys.exit(bool(bad))


def census(a):
    """the cache is keyed by the source's sha1, so a changed header or oracle row does not show in the key"""
    c0 = head(a.census_root)
    old, new = Tree(a.census_root), Tree(a.root)
    got, _ = compare_trees(old, new, a.workers)
    orc = [{l.split("\t", 1)[0].lower(): l for l in open(f"{r}/rebuild/oracles/auto-re-candidates.tsv").read().split("\n")[1:]} for r in (a.census_root, a.root)]
    again = {x for x, (g, _) in got.items() if g in ("own", "text") or old.rows.get(x) != new.rows[x] or orc[0].get(x) != orc[1].get(x)}
    dst = f"{a.lp}/cs/census/cache"
    os.makedirs(f"{a.lp}/cs/census/logs", exist_ok=True)
    names = [f for f in os.listdir(a.cache) if f.endswith(".tsv") and f[:8] not in again]
    n = link_dir(a.cache, dst, names)
    if head(a.census_root) != c0:
        sys.exit("the census tree moved while its cache was linked: run this step again")
    have, miss = set(names), []
    for x in sorted(new.rows):
        got_ = new.read(new.root + "/" + new.source(x))
        if not got_ or f"{x}.{got_[0]}.tsv" not in have:
            miss.append(x)
    put(f"{a.lp}/cs/rows.txt", "".join(x + "\n" for x in miss))
    print(f"census of {c0[:10]}: entries linked {n}; rows changed since {len(again)}; rows to read again {len(miss)}")


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("step", choices=("plan", "sample", "check", "census"))
    p.add_argument("--old-lp", required=True)
    p.add_argument("--old-root", required=True)
    p.add_argument("--root", required=True)
    p.add_argument("--lp", required=True)
    p.add_argument("--workers", type=int, default=2)
    p.add_argument("--count", type=int, default=400)
    p.add_argument("--control", type=int, default=20)
    p.add_argument("--census-root")
    p.add_argument("--cache")
    a = p.parse_args()
    if os.path.realpath(a.lp) == os.path.realpath(a.old_lp):
        sys.exit("--lp has to be a new folder")
    {"plan": plan, "sample": sample, "check": check, "census": census}[a.step](a)


if __name__ == "__main__":
    main()
