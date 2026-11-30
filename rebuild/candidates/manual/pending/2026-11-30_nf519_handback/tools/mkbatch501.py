#!/usr/bin/env python3
"""mkbatch501.py <batch dir> <rec.json> <PAIRS.tsv...> [--exclude-batches DIR,...]: a table-only witness batch from witness501 `derive` output.
Every (symbol, target) with table column `missing` becomes one `add` (first witness in address order), unless it is held:
  e_thunk_symbol   `_$E<n>`: the number depends on TU order, a line could plant a split at the thunk (listed, not added)
  anon_hash        `?A0x<hash>`: our build path's hash, not the landed build's
  internal_multi   one non-`?` symbol at 2+ targets (a TU-local name per TU, e.g. _WATER_MESH_VERT_SPAN_COSINE): apply_table would
                   report a new multi-target symbol (RELOC_CONFLICT); a ruling decides whether such lines go in
  multi_target     a `?` symbol the table (or this batch) already binds at another target: a stand-in name reused for two functions
                   (`??_7T@@6B@`, `?Invoke@AutoTinyThunkTarget@@QAEXXZ`); apply_table reports it as a new RELOC_CONFLICT, so it is held
  new_address      the target is not tracked yet (no table line, no landed row): the line creates a tracked address
No target and no line is shared with an excluded batch. Writes <dir>/HAND_TABLE_CHANGES.tsv (<= 500 lines; more -> _2, _3 ...),
<dir>/HELD_LINES.tsv (reason column), <dir>/LINES_SUMMARY.txt."""
import sys, os, json, collections, re
args = sys.argv[1:]; ex = []
if "--exclude-batches" in args:
    i = args.index("--exclude-batches"); ex = args[i + 1].split(","); args = args[:i] + args[i + 2:]
bd, recp, pairs = args[0], args[1], args[2:]
rec = json.load(open(recp)); os.makedirs(bd, exist_ok=True)
R = "/home/user/FableDecomp"
tbl_syms = collections.defaultdict(set)
for l in open(R + "/rebuild/oracles/reloc_bindings.tsv", encoding="utf-8", errors="replace").read().splitlines()[1:]:
    f = l.split("\t")
    if len(f) >= 2: tbl_syms[f[0]].add(f[1].lower())
used_t, used_l = set(), set()
for d in ex:
    for fn in os.listdir(d):
        if fn.startswith(("HAND_TABLE_CHANGES", "HELD_LINES")):
            for l in open(os.path.join(d, fn)).read().splitlines()[1:]:
                f = l.split("\t")
                if len(f) > 2: used_t.add(f[2]); used_l.add((f[1], f[2]))
cand = {}
for p in pairs:
    for l in open(p).read().splitlines()[1:]:
        f = l.split("\t")
        w, s, t, where, sk, dk, ts = f[0], f[3], f[4], f[5], f[6], f[7], f[8]
        if where not in ("missing", "missing_anon"): continue
        if (s, t) in cand and cand[(s, t)][0] <= w: continue
        cand[(s, t)] = (w, sk, dk, ts, where)
sym_targets = collections.defaultdict(set)
for (s, t) in cand: sym_targets[s].add(t)
add, held = [], []
for (s, t), (w, sk, dk, ts, where) in sorted(cand.items(), key=lambda kv: (kv[0][1], kv[0][0])):
    if t in used_t or (s, t) in used_l: continue
    if sk == "e_thunk_symbol": r = "e_thunk_symbol"
    elif where == "missing_anon": r = "anon_hash"
    elif not s.startswith("?") and len(sym_targets[s] | tbl_syms.get(s, set())) > 1: r = "internal_multi"
    elif len(sym_targets[s] | tbl_syms.get(s, set())) > 1: r = "multi_target"   # apply_table: a new multi-target symbol is a RELOC_CONFLICT
    elif t not in rec: r = "new_address"
    else: r = ""
    (held if r else add).append((s, t, w, sk, dk, ts, r))
files = [add[i:i + 500] for i in range(0, len(add), 500)] or [[]]
for k, fl in enumerate(files, 1):
    with open(os.path.join(bd, "HAND_TABLE_CHANGES%s.tsv" % ("" if k == 1 else "_%d" % k)), "w") as o:
        o.write("action\tsymbol\ttarget\twitness\tnote\n")
        for s, t, w, sk, dk, ts, r in fl:
            o.write("add\t%s\t%s\t%s\tNF501 witness pass: leaf relocation of landed row %s resolved against retail (%s; self check %s; target %s)\n" % (s, t, w, w, dk, sk, ts))
with open(os.path.join(bd, "HELD_LINES.tsv"), "w") as o:
    o.write("reason\tsymbol\ttarget\twitness\tnote\n")
    for s, t, w, sk, dk, ts, r in held: o.write("%s\t%s\t%s\t%s\t%s; self check %s; target %s\n" % (r, s, t, w, dk, sk, ts))
c = collections.Counter((x[3], x[5]) for x in add); h = collections.Counter(x[6] for x in held)
with open(os.path.join(bd, "LINES_SUMMARY.txt"), "w") as o:
    o.write("add %d (by self check, target status): %s\nheld %d: %s\n" % (len(add), dict(c), len(held), dict(h)))
print(open(os.path.join(bd, "LINES_SUMMARY.txt")).read())
