#!/usr/bin/env python3
"""gcen508.py (NF508, R507-3 grouped census): split a tpcensus506 class set into the rows whose OWN text (source or test) names the class
(compiled, every one) and the closure-only rows (they reach the class only through rebuild/include). Each closure-only source is
preprocessed with equiv_check.py's cpp pass (same gcc cpp arguments, against the repo's rebuild/include, plus the row's catalog /D
defines), and the class's declaration is cut out of the preprocessed text; rows are grouped by that text and one row per group is
compiled (the group's representative, the lowest address).

usage: python3 tools/gcen508.py <class> <set.txt> <outdir> [--key A|B|AF|BF] [--jobs N]
  key A  (default, the ruling): every definition / forward declaration of `class|struct <class>` and every out-of-class definition of a
         `<class>::` member, in preprocessed order (token text, whitespace-normalised);
  key B  (wider, reported for comparison): every top-level declaration of the preprocessed text that contains the token <class>
         (so derived-class declarations and any inline header code that names it join the key);
  AF/BF  the same, plus the row's catalog CompilerFlags.
Writes <outdir>/naming.txt, groups.tsv (key n rep members), compile.txt (naming + representatives), member2rep.tsv, keys.tsv
(row, A, B, flags), cpp_errors.txt. Reads only; the cpp stub headers go to <outdir>/stubinc (my folder)."""
import os, re, sys, hashlib, subprocess, collections
from concurrent.futures import ProcessPoolExecutor
R = "/home/user/FableDecomp"
cls, setf, out = sys.argv[1], sys.argv[2], sys.argv[3]; argv = sys.argv[4:]
KEY = argv[argv.index("--key") + 1] if "--key" in argv else "A"
JOBS = int(argv[argv.index("--jobs") + 1]) if "--jobs" in argv else 4
os.makedirs(out, exist_ok=True); STUB = f"{out}/stubinc"; os.makedirs(STUB, exist_ok=True)
ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
    if a and kv.get("Source"): ent[a] = kv
TOK = re.compile(r"\b" + re.escape(cls) + r"\b")

def cpp(src, flags):
    defs = []
    for f in flags.split():
        if f.startswith(("/D", "-D")) and len(f) > 2: defs.append("-D" + f[2:])
    args = ["cpp", "-P", "-nostdinc", "-undef", "-D_MSC_VER=1310", "-D_M_IX86=600", "-D_WIN32", *defs, "-x", "c++",
            "-I", f"{R}/rebuild/include", "-I", STUB, "-idirafter", f"{R}/rebuild/include", src]
    for _ in range(60):
        r = subprocess.run(args, capture_output=True, text=True, errors="replace")
        m = re.search(r"fatal error: ([^:\n]+): No such file", r.stderr)
        if not m: break
        p = os.path.join(STUB, m.group(1).strip())
        if ".." in p: break
        os.makedirs(os.path.dirname(p), exist_ok=True); open(p, "a").close()
    err = sorted(set(l for l in r.stderr.split("\n") if "error" in l))
    return " ".join(r.stdout.split()), err

DELIM = re.compile(r'"(?:[^"\\]|\\.)*"|\'(?:[^\'\\]|\\.)*\'|[{};]')
NSOPEN = re.compile(r'(?:\bnamespace\s*\w*|\bextern\s*"C(?:\+\+)?")\s*$')
def segments(t):
    """top-level declarations: text between depth-0 `;` / closing `}`; namespace / extern "C" braces are transparent."""
    segs, stack, start = [], [], 0
    for m in DELIM.finditer(t):
        c = m.group(0)
        if c[0] in "\"'": continue
        blk = [s for s in stack if s == "b"]
        if c == "{":
            if not blk and NSOPEN.search(t[start:m.start()]):
                stack.append("n"); start = m.end()
            else: stack.append("b")
        elif c == "}":
            if not stack: continue
            k = stack.pop()
            if k == "n": start = m.end()
            elif not [s for s in stack if s == "b"]:
                nxt = t[m.end():m.end() + 2].lstrip()
                if not nxt.startswith(";"):
                    segs.append(t[start:m.end()].strip()); start = m.end()
        elif c == ";" and not blk:
            segs.append(t[start:m.end()].strip()); start = m.end()
    return [s for s in segs if s]

CLASSDEF = re.compile(r"^(?:template\s*<[^{;]*?>\s*)?(?:typedef\s+)?(?:class|struct)\s+(?:__declspec\s*\([^)]*\)\s*)?" + re.escape(cls) + r"\b")
MEMBERDEF = re.compile(r"\b" + re.escape(cls) + r"\s*::\s*~?\s*(?:operator\b[^(]*|\w+)\s*\(")
def keys(a):
    kv = ent[a]; src = f"{R}/rebuild/src/compiled/{kv['Source']}"
    t, err = cpp(src, kv.get("CompilerFlags", ""))
    if not TOK.search(t): return a, "ABSENT", "ABSENT", kv.get("CompilerFlags", ""), err
    segs = segments(t)
    ka = [s for s in segs if CLASSDEF.search(s) or MEMBERDEF.search(s.split("{", 1)[0])]
    kb = [s for s in segs if TOK.search(s)]
    h = lambda L: hashlib.sha1("\n".join(L).encode("utf-8", "replace")).hexdigest() if L else "NONE"
    return a, h(ka), h(kb), kv.get("CompilerFlags", ""), err

why = {l.split("\t")[0]: l.split("\t")[1] for l in open(setf + ".why.tsv").read().splitlines() if l.strip()}
rows = [x for x in open(setf).read().split() if x]
naming = sorted(a for a in rows if "names:" in why.get(a, ""))
clos = sorted(a for a in rows if a not in naming and a in ent)
nocat = sorted(a for a in rows if a not in naming and a not in ent)
res = {}
with ProcessPoolExecutor(JOBS) as ex:
    for a, ka, kb, fl, err in ex.map(keys, clos, chunksize=8): res[a] = (ka, kb, fl, err)
with open(f"{out}/keys.tsv", "w") as o:
    o.write("address\tkeyA\tkeyB\tflags\n" + "".join(f"{a}\t{v[0]}\t{v[1]}\t{v[2]}\n" for a, v in sorted(res.items())))
open(f"{out}/cpp_errors.txt", "w").write("".join(f"{a}\t{' | '.join(v[3])[:400]}\n" for a, v in sorted(res.items()) if v[3]))
def k(v):
    return {"A": v[0], "B": v[1], "AF": v[0] + "|" + v[2], "BF": v[1] + "|" + v[2]}[KEY]
grp = collections.defaultdict(list)
for a, v in res.items(): grp[k(v)].append(a)
reps = sorted(min(m) for m in grp.values())
open(f"{out}/naming.txt", "w").write("".join(a + "\n" for a in naming))
open(f"{out}/compile.txt", "w").write("".join(a + "\n" for a in sorted(set(naming) | set(reps))))
with open(f"{out}/groups.tsv", "w") as o:
    o.write("key\tn\trep\tmembers\n")
    for kk, m in sorted(grp.items(), key=lambda x: -len(x[1])): o.write(f"{kk}\t{len(m)}\t{min(m)}\t{','.join(sorted(m))}\n")
# NF508 (advisor): the census is made sound by construction. A closure-only row whose preprocessed text never carries the class token
# (ABSENT) cannot name any of its symbols; every other closure-only row is compiled, not only its group's representative.
present = sorted(a for a, v in res.items() if v[0] != "ABSENT")
absent = sorted(a for a, v in res.items() if v[0] == "ABSENT")
open(f"{out}/compile_sound.txt", "w").write("".join(a + "\n" for a in sorted(set(naming) | set(present) | set(absent[:1]))))
print(f"  sound list: naming {len(naming)} + class-present closure rows {len(present)} + ABSENT representative {min(1, len(absent))} "
      f"(ABSENT rows {len(absent)}) = {len(set(naming) | set(present) | set(absent[:1]))}")
open(f"{out}/member2rep.tsv", "w").write("".join(f"{a}\t{min(grp[k(v)])}\n" for a, v in sorted(res.items())))
cnt = {kk: len({v[{'A':0,'B':1}[kk]] + ('|' + v[2] if f else '') for v in res.values()}) for kk in ("A", "B") for f in (0,)}
cntf = {kk + "F": len({v[{'A':0,'B':1}[kk]] + '|' + v[2] for v in res.values()}) for kk in ("A", "B")}
print(f"{cls}: rows {len(rows)} naming {len(naming)} closure-only {len(clos)} (no catalog source {len(nocat)}) cpp-error rows "
      f"{sum(1 for v in res.values() if v[3])}; groups by key A {cnt['A']} B {cnt['B']} AF {cntf['AF']} BF {cntf['BF']}; "
      f"using {KEY}: {len(grp)} groups -> compile {len(set(naming) | set(reps))} rows")
