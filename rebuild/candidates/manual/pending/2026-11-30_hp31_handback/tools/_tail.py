def cmd_slots_obj(tag, objdir, lst):
    """HP26: census ingest. For each address in <lst>, read the `??_7` slots of the existing object <objdir>/<addr>.obj (no compile, no
    lock: a read of a file) and write work/<tag>/xr/<addr>.json {addr, status CENSUS_OBJ, pairs [], vftables}. derive reads these slot
    pairs like any row's; control skips them (no leaf grade)."""
    d = wdir(tag); xd = d / "xr"; xd.mkdir(exist_ok=True); n = collections.Counter()
    for a in rd(lst):
        p = Path(objdir) / (a + ".obj")
        if not p.exists(): (xd / (a + ".json")).write_text(json.dumps(dict(addr=a, status="NO_OBJECT"))); n["NO_OBJECT"] += 1; continue
        vt = obj_vftables(p)
        (xd / (a + ".json")).write_text(json.dumps(dict(addr=a, status="CENSUS_OBJ", leaf="", pairs=[], obj=str(p), **slot_fields(vt))))
        n["CENSUS_OBJ" if vt is not None else "UNREADABLE"] += 1
    print(dict(n))

def cmd_derive(tag, recp, outdir=None, per=500, slots=True):
    rec = json.load(open(recp)); tb = table(); sf = selfs(rec); xr = load_xr(tag)
    # the ?A0x<hash>@ anonymous-namespace tag depends on the build path (GOTCHAS 2026-11-24): match the table under the merged tag
    tbn = collections.defaultdict(set)
    for (s0, t0), ws in tb.items(): tbn[(ANON.sub("?A0x@", s0), t0)] |= ws
    od = Path(outdir) if outdir else (A / "work" / tag / "derive"); od.mkdir(parents=True, exist_ok=True)
    old = [str(p) for p in od.glob("HAND_TABLE_CHANGES_*.tsv")] + [str(p) for p in od.glob("SLOT_TABLE_CHANGES_*.tsv")]
    if old: subprocess.run(["python3", CLEAN, str(A)] + old, capture_output=True)
    rows = collections.Counter(); kinds = collections.Counter(); pr = []; oth = collections.Counter()
    seen_add = {}
    for a, j in sorted(xr.items()):
        rows[j["status"].split("(")[0]] += 1
        for off, k, s, t in j.get("pairs", []):
            if t == a: kinds["self_target"] += 1; continue       # the row's own address (recursion / own data): not a binding line
            w = tb.get((s, t)) or tbn.get((ANON.sub("?A0x@", s), t))
            where = "missing" if not w else ("same_witness" if a in w else "other_witness")
            if where == "missing" and ANON.search(s): where = "missing_anon"      # our hash is not the landed build's: listed, not added
            st = sf.get(t, ("", "untracked"))
            if E_THUNK.match(s): sk = "e_thunk_symbol"
            elif not st[0]: sk = "no_self"
            elif normsym(s) == normsym(st[0]): sk = "self"
            else: sk = "other_spelling"
            dk = "data" if DATA_SYM.match(s) else ("vftable" if s.startswith("??_7") else ("c" if not s.startswith("?") else "func"))
            kinds[(where, sk, dk)] += 1
            if sk == "other_spelling": oth[(where, st[1])] += 1
            pr.append((a, "%d" % off, k, s, t, where, sk, dk, st[1], st[0][:120], "leaf", "-"))
            if where == "missing" and sk != "e_thunk_symbol" and (s, t) not in seen_add: seen_add[(s, t)] = (a, sk, dk, st[1])
    # HP26: the vftable slots, a second pass so the leaf pairs above keep their witnesses and lines unchanged. A slot pair is looked up in
    # the table with the ?A0x hash merged and `??_E` folded to `??_G` (normsym, both sides); an add keeps the object's own spelling and is
    # deduplicated on the folded key, and against every leaf add.
    sk_n = collections.Counter(); seen_slot = {}; vt_src = collections.Counter()
    if slots:
        tbf = collections.defaultdict(set); exact = set(tb)
        for (s0, t0), ws in tb.items(): tbf[(normsym(s0), t0)] |= ws
        leaf_fold = {(normsym(s0), t0) for (s0, t0) in seen_add}
        vt7 = vt_index(tb)
        for a, j in sorted(xr.items()):
            if j.get("vftables_unread"): sk_n["vftables_unread"] += 1
            for name, slot, s, t, src in slot_pairs(vt7, a, j):
                if slot < 0: vt_src[src] += 1; sk_n["vftable_unresolved"] += 1; continue
                if slot == 0 or True: pass
                sk_n["slots_read"] += 1
                if not t: sk_n["no_retail_slot"] += 1; continue
                if t == a: sk_n["self_target"] += 1; continue
                fk = (normsym(s), t); w = tbf.get(fk)
                where = "missing" if not w else ("same_witness" if a in w else "other_witness")
                match = "-" if not w else ("exact" if (s, t) in exact else ("anon" if tbn.get((ANON.sub("?A0x@", s), t)) else "alias"))
                if where == "missing" and ANON.search(s): where = "missing_anon"
                st = sf.get(t, ("", "untracked"))
                if not st[0]: sk = "no_self"
                elif s == "__purecall": sk = "purecall"
                elif normsym(s) == normsym(st[0]): sk = "self"
                else: sk = "other_spelling"
                kinds[("slot", where, sk)] += 1; sk_n["slot_" + where] += 1
                if match != "-": sk_n["slot_match_" + match] += 1
                pr.append((a, "-", "slot", s, t, where, sk, "slot", st[1], st[0][:120], "slot", "%s#%d" % (name, slot)))
                if where == "missing" and (s, t) not in seen_add and fk not in leaf_fold and fk not in seen_slot:
                    seen_slot[fk] = (s, t, a, sk, name, slot, st[1])
        for (name, sl) in []: pass
        vt_src_ok = collections.Counter()
        for a, j in sorted(xr.items()):
            for name, slot, s, t, src in slot_pairs(vt7, a, j):
                if slot >= 0: vt_src_ok[(name, a, src)] = 1
        for (name, a, src) in vt_src_ok: vt_src[src] += 1
    with open(od / "PAIRS.tsv", "w") as o:
        o.write("witness\toff\tkind\tsymbol\ttarget\ttable\tself_check\tsym_kind\ttarget_status\ttarget_self\tsource\tvftable_slot\n")
        for x in pr: o.write("\t".join(x) + "\n")
    # HAND_TABLE_CHANGES files: one add per missing (symbol, target), partitioned by target (no target in two files)
    bytgt = collections.defaultdict(list)
    for (s, t), (a, sk, dk, ts) in sorted(seen_add.items(), key=lambda kv: (kv[0][1], kv[0][0])): bytgt[t].append((s, t, a, sk, dk, ts))
    files, cur = [], []
    for t in sorted(bytgt):
        if cur and len(cur) + len(bytgt[t]) > per: files.append(cur); cur = []
        cur += bytgt[t]
    if cur: files.append(cur)
    for i, fl in enumerate(files, 1):
        with open(od / ("HAND_TABLE_CHANGES_%d.tsv" % i), "w") as o:
            o.write("action\tsymbol\ttarget\twitness\tnote\n")
            for s, t, a, sk, dk, ts in fl:
                o.write("add\t%s\t%s\t%s\tNF501 witness: leaf relocation of landed row %s (%s, %s; target %s)\n" % (s, t, a, a, dk, sk, ts))
    # HP26: SLOT_TABLE_CHANGES files (separate from the leaf files, so a slot add can be gated on its own; RHP25-5), partitioned by target
    sbt = collections.defaultdict(list)
    for fk, v in sorted(seen_slot.items(), key=lambda kv: (kv[1][1], kv[1][0])): sbt[v[1]].append(v)
    sfiles, cur = [], []
    for t in sorted(sbt):
        if cur and len(cur) + len(sbt[t]) > per: sfiles.append(cur); cur = []
        cur += sbt[t]
    if cur: sfiles.append(cur)
    for i, fl in enumerate(sfiles, 1):
        with open(od / ("SLOT_TABLE_CHANGES_%d.tsv" % i), "w") as o:
            o.write("action\tsymbol\ttarget\twitness\tnote\n")
            for s, t, a, sk, name, slot, ts in fl:
                o.write("add\t%s\t%s\t%s\tHP26 slot witness: %s slot %d emitted by landed row %s (%s; target %s)\n" % (s, t, a, name, slot, a, sk, ts))
    with open(od / "summary.txt", "w") as o:
        o.write("rows by grade: %s\n" % dict(rows))
        o.write("pairs by (table, self_check, sym_kind):\n")
        for k, v in sorted(kinds.items(), key=lambda kv: str(kv[0])):
            if not (isinstance(k, tuple) and k[0] == "slot"): o.write("  %s\t%d\n" % (k, v))
        o.write("R499-2 other-spelling pairs by (table, target status):\n")
        for k, v in sorted(oth.items()): o.write("  %s\t%d\n" % (k, v))
        o.write("rows with >= 1 missing pair: %d of %d\n" % (len({x[0] for x in pr if x[5] == "missing" and x[10] == "leaf"}), len(xr)))
        o.write("add lines: %d in %d files\n" % (sum(len(f) for f in files), len(files)))
        if slots:
            o.write("slots (HP26): vftables by resolution %s\n" % dict(vt_src))
            o.write("slots (HP26): %s\n" % dict(sorted(sk_n.items())))
            o.write("slot pairs by (slot, table, self_check):\n")
            for k, v in sorted(kinds.items(), key=lambda kv: str(kv[0])):
                if isinstance(k, tuple) and k[0] == "slot": o.write("  %s\t%d\n" % (k, v))
            o.write("slot rows with >= 1 missing slot pair: %d of %d\n" % (len({x[0] for x in pr if x[5] == "missing" and x[10] == "slot"}), len(xr)))
            o.write("slot add lines: %d in %d files (distinct folded (symbol, target), none already a leaf add)\n" % (sum(len(f) for f in sfiles), len(sfiles)))
    print(open(od / "summary.txt").read())

def cmd_control(tag, recp, slots=True):
    tb = table(); xr = load_xr(tag); byw = collections.defaultdict(set); vt7 = vt_index(tb)
    for (s, t), ws in tb.items():
        for w in ws: byw[w].add((s, t))
    tot = collections.Counter()
    for a, j in sorted(xr.items()):
        if not j["status"].startswith(("MATCH", "RELOCATION")): tot["not_graded"] += 1; continue
        got = {(ANON.sub("?A0x@", s), t) for _, _, s, t in j.get("pairs", [])}
        gots = {(normsym(s), t) for _, k, s, t, _ in slot_pairs(vt7, a, j) if k >= 0 and t} if slots else set()
        want = byw.get(a, set())
        for s, t in sorted(want):
            if (ANON.sub("?A0x@", s), t) in got: tot["reproduced"] += 1; tot["reproduced_leaf"] += 1
            elif (normsym(s), t) in gots: tot["reproduced"] += 1; tot["reproduced_slot"] += 1; print("REPRODUCED_SLOT", a, s, t)
            else: tot["not_reproduced"] += 1; print("NOT_REPRODUCED", a, s, t)
        tot["table_lines"] += len(want)
        if slots and j.get("vftables_unread"): tot["vftables_unread"] += 1
    print(dict(tot))

def opt(ar, k, d=None):
    return ar[ar.index(k) + 1] if k in ar else d

if __name__ == "__main__":
    c = sys.argv[1]; ar = sys.argv[2:]
    if opt(ar, "--table"): TABLE = Path(opt(ar, "--table"))
    slots = "--no-slots" not in ar
    if c == "lock": cmd_lock(sys.argv[2], sys.argv[3])
    elif c == "release": cmd_lock(sys.argv[2], sys.argv[3], release=True)
    elif c == "pre": cmd_pre(sys.argv[2], sys.argv[3])
    elif c == "one": cmd_one(sys.argv[2], sys.argv[3])
    elif c == "derive":
        cmd_derive(sys.argv[2], sys.argv[3], opt(ar, "--out"), int(opt(ar, "--lines-per-file", 500)), slots=slots)
    elif c == "control": cmd_control(sys.argv[2], sys.argv[3], slots=slots)
    elif c == "grade_src": cmd_grade_src(*sys.argv[2:6])
    elif c == "slots_obj": cmd_slots_obj(sys.argv[2], sys.argv[3], sys.argv[4])
    else: sys.exit(__doc__)
