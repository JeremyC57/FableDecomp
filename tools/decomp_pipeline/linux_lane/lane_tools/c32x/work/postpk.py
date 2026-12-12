#!/usr/bin/env python3
"""postpk.py <outdir> <landed_run,...> <check_run,...>: land_check post's pk stage (stage_pk) replayed before landing.
A shadow of the worktree gets the oracles as they will be once <landed_run...> have landed, in order: reloc_bindings.tsv with each
run's TABLE_CHANGES (apply_table's rules; a miss stops), self_symbols.tsv with each run's SELF_SYMBOLS (replace the address line, else
append: land_scripted's self_lines), auto-re-candidates.tsv with each relabel.tsv (module::name). Then for every ACCEPT row of each
<check_run>: pk_all --leaf=<RESULTS new> --tsv --merge-anon --fold-eg on the new plain object in that shadow, and stage_pk's rules
against the HEAD pk output (evidence/PKLAND_head_<addr>.tsv; none for a new-row run, so every copy is gained):
  R524-1  a gained copy (symbol not in HEAD's output) that is not EQ and reachable / leaf-referenced  -> FAIL
  NF532-4 a gained copy, not EQ, at a table address                                                  -> FAIL
  RN564-2 a leaf-referenced NEQ also in HEAD: debt only when HEAD has it NEQ leaf-referenced, the disassembly is identical,
          the NEQ set is within HEAD's and the run gives it no self / table line; else FAIL
  reach-only NEQ: debt when HEAD has the address NEQ too, else FAIL
Writes <outdir>/pk_<run>_<addr>.tsv and <outdir>/POSTPK.txt; exit 1 on any FAIL."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool tree
import os, re, glob, subprocess, collections
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import c32env as E
out, landed, check = os.path.abspath(sys.argv[1]), sys.argv[2].split(","), sys.argv[3].split(",")
os.makedirs(out, exist_ok=True)
R = lambda r: f"{E.A}/runs/{r}"
def tsv(p): return [l.split("\t") for l in open(p).read().splitlines()[1:] if l.strip()] if os.path.exists(p) else []
# ---- oracles after the landed runs
L = open(f"{E.W}/rebuild/oracles/reloc_bindings.tsv").read().split("\n")[:-1]; hdr = L[0]; rows = [l.split("\t") for l in L[1:]]
for r in landed:
    idx = collections.defaultdict(list)
    for i, x in enumerate(rows): idx[(x[0], x[1])].append(i)
    dele = set(); miss = []
    for f in tsv(f"{R(r)}/TABLE_CHANGES.tsv"):
        act, sym, tg = f[0], f[1], f[2].lower().replace("0x", ""); wit = f[3].lower().replace("0x", "") if len(f) > 3 else ""
        if act == "delete":
            if (sym, tg) in idx: dele.update(idx[(sym, tg)])
            else: miss.append(f)
        elif act == "add":
            if (sym, tg) in idx: miss.append(f); continue
            rows.append([sym, tg, wit]); idx[(sym, tg)].append(len(rows) - 1)
        elif act == "replace":
            old, new = [s.strip() for s in sym.split(" -> ")]
            if (old, tg) not in idx: miss.append(f); continue
            for i in idx[(old, tg)]: rows[i] = [new, tg, wit or rows[i][2]]
        elif act == "rewitness":
            for i in idx.get((sym, tg), []): rows[i][2] = wit
    if miss: sys.exit(f"{r}: TABLE_CHANGES misses {miss[:3]}")
    rows = [x for i, x in enumerate(rows) if i not in dele]
open(f"{out}/reloc_bindings.tsv", "w").write("\n".join([hdr] + ["\t".join(x) for x in rows]) + "\n")
ss = open(f"{E.W}/rebuild/oracles/self_symbols.tsv").read().splitlines()
for r in landed:
    new = {f[0].lower(): "\t".join(f) for f in tsv(f"{R(r)}/SELF_SYMBOLS.tsv")}; seen = set(); o = []
    for l in ss:
        k = l.split("\t", 1)[0].lower()
        if k in new:
            if k not in seen: seen.add(k); o.append(new[k])
        else: o.append(l)
    ss = o + [new[a] for a in sorted(new) if a not in seen]
open(f"{out}/self_symbols.tsv", "w").write("\n".join(ss) + "\n")
ar = open(f"{E.W}/rebuild/oracles/auto-re-candidates.tsv", encoding="utf-8").read().split("\n")
for r in landed:
    d = {f[0]: f"{f[1]}::{f[2]}" for f in tsv(f"{R(r)}/relabel.tsv")}
    for i, l in enumerate(ar):
        q = l.split("\t")
        if q[0] in d: q[1] = d[q[0]]; ar[i] = "\t".join(q)
open(f"{out}/auto-re-candidates.tsv", "w", encoding="utf-8").write("\n".join(ar))
sh = f"{out}/root"
subprocess.run(["python3", f"{E.C}/tools/mkshadow.py", sh, E.W] + [f"rebuild/oracles/{n}={out}/{n}" for n in
               ("reloc_bindings.tsv", "self_symbols.tsv", "auto-re-candidates.tsv")], check=True, stdout=subprocess.DEVNULL)
# ---- stage_pk
P = f"{E.W}/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py"
def obj(r, a, head=False):
    pats = ([f"{E.A}/x/rw_{r}/lvw_head_ns/**/{a}.obj"] if head else
            [f"{E.A}/x/rw_{r}/lvw_new_ns/**/{a}.obj", f"{E.A}/work/run_{r}/lvw_ns/**/{a}.obj"])
    for p in pats:
        g = glob.glob(p, recursive=True)
        if g: return g[0]
def dis(o):
    d = {}; cur = None
    for l in subprocess.run(["llvm-objdump", "-d", "-r", o], capture_output=True, text=True).stdout.splitlines():
        m = re.match(r"^[0-9a-f]+ <(.+)>:$", l.strip())
        if m: cur = m.group(1); d.setdefault(cur, []); continue
        if l.startswith("Disassembly of section"): cur = None; continue
        if cur is not None and l.strip(): d[cur].append(re.sub(r"^\s*[0-9a-f]+:", "", l).strip())
    return d
env = dict(os.environ, FABLE_ROOT=sh); rep = []; nbad = 0
for r in check:
    res = {f[0].lower(): f for f in tsv(f"{R(r)}/RESULTS.tsv") if len(f) > 3 and f[1] == "ACCEPT"}
    if not res:   # new-row run (earlier format): every graded row, leaf from the row source
        for a in open(f"{R(r)}/rows.txt").read().split():
            m = re.search(r"^//\s*Leaf:\s*(\S+)", open(f"{R(r)}/rows/{a}.cpp").read(), re.M)
            res[a] = [a, "ACCEPT", "", m.group(1) if m else f"Unwind@{a}"]   # no Leaf line: an EH funclet row (self from SELF_SYMBOLS below)
    run_text = "".join(open(f"{R(r)}/{n}").read() for n in ("TABLE_CHANGES.tsv", "HAND_TABLE_CHANGES.tsv", "SELF_SYMBOLS.tsv")
                       if os.path.exists(f"{R(r)}/{n}"))
    ssr = {f[0].lower(): f[1] for f in tsv(f"{R(r)}/SELF_SYMBOLS.tsv") if len(f) > 1}
    for a, f0 in sorted(res.items()):
        o = obj(r, a); lf = f0[3]; bad = []; debt = []
        if lf.startswith("Unwind@") and a in ssr: lf = ssr[a]   # EH funclet row: its self symbol is the parent's (SELF_SYMBOLS)
        if not o: rep.append(f"FAIL {r} {a}: no object"); nbad += 1; continue
        t = subprocess.run(["python3", "-I", "-B", P, o, a, f"--leaf={lf}", "--tsv", "--merge-anon", "--fold-eg"], capture_output=True,
                           text=True, env=env, cwd=sh, timeout=900)
        if not t.stdout.strip(): bad.append("pk_all printed nothing: " + t.stderr.strip()[-300:])
        t = t.stdout
        open(f"{out}/pk_{r}_{a}.tsv", "w").write(t)
        anon = lambda x: re.sub(r"\?A0x[0-9a-f]{8}@", "?A0x@", x)
        if not any(anon(l).startswith(f"# leaf {anon(lf)}") for l in t.splitlines()): bad.append("`# leaf` line does not name the self")
        hp = f"{R(r)}/evidence/PKLAND_head_{a}.tsv"; ht = open(hp).read() if os.path.exists(hp) else ""
        hl = [l.split("\t") for l in ht.splitlines() if l.count("\t") >= 9 and not l.startswith("#")]
        hsyms = {x[9] for x in hl}; hneq = {x[2] for x in hl if x[0].startswith("NEQ")}
        hneq_leaf = {x[9] for x in hl if x[0].startswith("NEQ") and x[7] == "y"}
        nl = [l.split("\t") for l in t.splitlines() if l.count("\t") >= 9 and not l.startswith("#")]
        neq_new = {x[9] for x in nl if x[0].startswith("NEQ")}; neq_head = {x[9] for x in hl if x[0].startswith("NEQ")}
        ho = obj(r, a, True); hdis = dis(ho) if ho else {}; ndis = None
        for f in nl:
            line = "\t".join(f)
            if f[9] not in hsyms:
                if f[0] != "EQ" and (f[8] == "y" or f[7] == "y"): bad.append(f"gained copy, not EQ, reachable (R524-1): {line}")
                elif f[0] != "EQ" and f[2] not in ("-", ""): bad.append(f"gained copy, not EQ, at a table address (NF532-4): {line}")
                elif f[0] != "EQ": debt.append(f"note: gained copy, not EQ, leafref n / reach n: {line}")
                continue
            if not f[0].startswith("NEQ"): continue
            if f[7] == "y":
                if ndis is None: ndis = dis(o)
                why = [c for c, ok in (("HEAD has it NEQ leaf-referenced", f[9] in hneq_leaf),
                                       ("identical in HEAD and new", bool(hdis.get(f[9])) and hdis.get(f[9]) == ndis.get(f[9])),
                                       ("new NEQ set within HEAD's", neq_new <= neq_head),
                                       ("no self / table line in the run", f[9] not in run_text)) if not ok]
                (debt if not why else bad).append((f"RN564-2 debt: {line}" if not why else f"leaf-referenced NEQ ({'; '.join(why)} fails): {line}"))
            elif f[2] in hneq: debt.append(f"reach-only NEQ, also NEQ in HEAD (debt): {line}")
            else: bad.append(f"reach-only NEQ that HEAD's object does not have: {line}")
        counts = collections.Counter(x[0] for x in nl)
        rep.append(f"{'FAIL' if bad else 'OK  '} {r} {a}: {dict(counts)}"); rep += [f"    {b[:300]}" for b in bad + debt]; nbad += bool(bad)
rep.append(f"# postpk: landed {','.join(landed)}; checked {','.join(check)}; rows failing: {nbad}")
open(f"{out}/POSTPK.txt", "w").write("\n".join(rep) + "\n"); print("\n".join(rep[-40:]))
sys.exit(1 if nbad else 0)
