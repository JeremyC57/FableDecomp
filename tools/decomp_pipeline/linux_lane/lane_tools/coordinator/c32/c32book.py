# c32book.py: bookkeeping steps the Codex pass 32 landing wrappers (land_c32.sh / commit_c32.sh) run around session_kit/batch_template.sh.
# Rewritten 2026-12-12 after a container restart wiped the scratch copy. Run from the repo root.
#   bounds   RUN        add RUN/BOUNDS.tsv starts (start length name evidence) to rebuild/manifest/boundary-starts.tsv when absent
#   relabel  RUN        write RUN/relabel_in.tsv (addr module name) from RUN/MANIFEST_RELABEL.tsv for coordinator/relabel_tab.py
#   bsname   RUN        respell boundary-starts.tsv names of landed rows to the row's manifest name (when the line still has a placeholder)
#   flags    RUN        stop unless each row's catalog CompilerFlags equals its source `// Flags:` line (both absent counts as equal)
#   manifest RUN        stop unless functions.tsv has exactly one line per row, named as MANIFEST_RELABEL says (when listed)
#   book     RUN BATCH  drop the rows from UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv and mark their pass 32 RESERVED.tsv note landed
import sys, os, re, datetime
BASE = "/O2 /Oy /W3"
RES = "rebuild/candidates/manual/pending/2026-12-10_codex_pass32/RESERVED.tsv"
BS = "rebuild/manifest/boundary-starts.tsv"; FT = "rebuild/manifest/functions.tsv"; BC = "rebuild/build_candidates.ps1"
def rows(R): return [l.strip().lower() for l in open(f"{R}/rows.txt") if l.strip()]
def tsv(p): return [l.rstrip("\n").split("\t") for l in open(p, encoding="utf-8")] if os.path.exists(p) else []
def rd(p): return open(p, encoding="utf-8", newline="").read()
def wr(p, s): open(p, "w", encoding="utf-8", newline="").write(s)
def catalog_block(bc, a):
    m = re.search(r"Address = '%s'(.*?)\n\s*\}" % a, bc, re.S); return m.group(1) if m else None   # also the one-line form: Address = 'x'; Module = ...; Source = ...
cmd, R = sys.argv[1], sys.argv[2]
if cmd == "bounds":
    have = {l.split("\t")[0] for l in rd(BS).split("\n")}; add = []; bt = tsv(f"{R}/BOUNDS.tsv")
    if bt and bt[0][:3] != ["start", "length", "name"]:
        print("bounds: BOUNDS.tsv is not a new-start file (header", bt[0][:3], "): nothing added; it stays in the record"); bt = []
    for q in bt[1:]:
        if q and q[0] and q[0] not in have:
            mod, _, nm = q[2].rpartition("::") if "::" in q[2] and not q[2].startswith("?") else ("_global", "", q[2])
            add.append("\t".join([q[0], mod, nm, q[1], q[3] if len(q) > 3 else ""]))
    if add:
        s = rd(BS); s = s if s.endswith("\n") else s + "\n"; wr(BS, s + "\n".join(add) + "\n")
    print("bounds added", len(add))
elif cmd == "relabel":
    out = [f"{q[0]}\t{q[1]}\t{q[2]}" for q in tsv(f"{R}/MANIFEST_RELABEL.tsv")[1:] if len(q) >= 3 and q[0]]
    open(f"{R}/relabel_in.tsv", "w").write("".join(o + "\n" for o in out)); print("relabel lines", len(out))
elif cmd == "bsname":
    ft = {q[0]: q for q in tsv(FT)}; L = rd(BS).split("\n"); n = 0; rs = set(rows(R))
    for i, l in enumerate(L):
        q = l.split("\t")
        if q[0] in rs and len(q) > 2 and re.match(r"(sub|FUN)_[0-9a-f]{8}$", q[2]) and q[0] in ft:
            q[1], q[2] = ft[q[0]][2], ft[q[0]][1]; L[i] = "\t".join(q); n += 1
    if n: wr(BS, "\n".join(L))
    print("boundary-starts respelt", n)
elif cmd == "flags":
    import subprocess
    def headflags(src):   # the HEAD text's Flags value, read with the same strip as below
        r = subprocess.run(["git", "show", "HEAD:" + src], capture_output=True)
        m = re.search(r"^// Flags:[ \t]*(.*?)[ \t]*$", r.stdout.decode("utf-8", "replace"), re.M) if r.returncode == 0 else None
        return " ".join(x for x in (" ".join(m.group(1).split()) if m else "").split() if x not in ("/O2", "/Oy", "/W3", "none"))
    bc = rd(BC); bad = []; pre = []
    staged = {q[0] for q in tsv(f"{R}/FILES.tsv")[1:] if q and q[0]} if os.path.exists(f"{R}/FILES.tsv") else set()
    edited = set()
    for fn in ("CATALOG_EDITS.tsv", "NEW_ROWS.tsv"):
        if os.path.exists(f"{R}/{fn}"): edited |= {q[0].lower() for q in tsv(f"{R}/{fn}")[1:] if q and q[0]}
    for a in rows(R):
        blk = catalog_block(bc, a)
        if blk is None: bad.append((a, "no catalog entry")); continue
        m = re.search(r"Source = '([^']+)'", blk); src = f"rebuild/src/compiled/{m.group(1)}"
        f = re.search(r"^// Flags:[ \t]*(.*?)[ \t]*$", rd(src), re.M); c = re.search(r"CompilerFlags = '([^']*)'", blk)
        fs = " ".join(f.group(1).split()) if f else ""; cs = " ".join(c.group(1).split()) if c else ""
        # catalog = BASE_FLAGS + extra (verify_and_land.py:740); /W3 sets only the warning level (36 landed `// Flags: /O2 /Oy` rows carry no catalog flags)
        strip = lambda x: " ".join(t for t in x.split() if t not in ("/O2", "/Oy", "/W3", "none"))   # the gate's reading (respell_batch._flagstrip)
        fs = strip(fs); cs = strip(cs)
        if fs != cs:
            # (PLAN5, 2026-12-17) a row whose source the kit does not stage and whose catalog block it does not edit carries a HEAD
            # state the kit did not make (1,317 of 1,366 landed unwind thin rows have no `// Flags:` line): reported, not a stop
            # also when the kit stages the source but leaves its Flags line as HEAD has it (same value, or absent in both)
            if a not in edited and (src not in staged or headflags(src) == fs): pre.append((a, f"source '{fs}' catalog '{cs}'"))
            else: bad.append((a, f"source '{fs}' catalog '{cs}'"))
    if pre: print("flags pre-existing (Flags line as at HEAD, catalog not edited)", len(pre), *pre[:20], sep="\n  ")
    print("flags bad", len(bad), *bad, sep="\n  " if bad else " "); sys.exit(1 if bad else 0)
elif cmd == "manifest":
    want = {q[0]: (q[1], q[2]) for q in tsv(f"{R}/MANIFEST_RELABEL.tsv")[1:] if len(q) >= 3}
    cnt = {}; nm = {}
    for q in tsv(FT):
        if q[0] in set(rows(R)): cnt[q[0]] = cnt.get(q[0], 0) + 1; nm[q[0]] = (q[2], q[1])
    bad = [a for a in rows(R) if cnt.get(a, 0) != 1 or (a in want and nm.get(a) != want[a])]
    print("manifest bad", bad); sys.exit(1 if bad else 0)
elif cmd == "book":
    BN = sys.argv[3]; rs = set(rows(R)); day = BN[:10]
    for p in ("rebuild/candidates/manual/UNMATCHED_ROWS.tsv", "rebuild/candidates/manual/UNMATCHED_NOW.tsv"):
        L = rd(p).split("\n"); K = [l for l in L if l.split("\t")[0].lower() not in rs]; wr(p, "\n".join(K)); print(p, "dropped", len(L) - len(K))
    L = rd(RES).split("\n"); n = 0
    for i, l in enumerate(L):
        q = l.split("\t")
        if q[0].lower() in rs and not q[-1].startswith("landed"):
            q[-1] = f"landed {day} batches/{BN} (was: {q[-1]})"; L[i] = "\t".join(q); n += 1
    wr(RES, "\n".join(L)); print("RESERVED marked", n)
else:
    sys.exit("unknown command " + cmd)
