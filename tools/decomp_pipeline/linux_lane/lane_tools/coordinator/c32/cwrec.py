# cwrec.py L GTAG RUN... : batch records for in-place runs landed by land_cw.sh (run_template). Writes, per run, into
# rebuild/candidates/manual/batches/<DAY>_landing_<BTAG>_<RUN>/: AGENT_README.md (the agent's README or NOTES), evidence/, the run's change
# files, logs/REPORT_*.md, and a README.md with the rows table (RESULTS.c32w) and the land_check report lines. The coordinator then edits
# README.md (intro, debt) by hand. Env: BTAG (default c32x), AGNAME (default C32X), DAY (default today). Run from the repo root.
import sys, os, shutil, datetime
BT = os.environ.get("BTAG", "c32x"); AG = os.environ.get("AGNAME", "C32X"); DAY = os.environ.get("DAY", datetime.date.today().isoformat())
L, G, runs = sys.argv[1], sys.argv[2], sys.argv[3:]
FILES = ("RESULTS.tsv", "RESULTS.c32w", "RESULTS.c32w.tsv", "relabel.tsv", "SELF_SYMBOLS.tsv", "TABLE_CHANGES.tsv", "HAND_TABLE_CHANGES.tsv", "CATALOG_CHANGES.tsv",
         "DESCRIPTIVE_CHANGES.tsv", "EXPECTED_MOVES.tsv", "NAME_FIXES.tsv", "DEBT.tsv", "rows.txt")
for r in runs:
    B = f"rebuild/candidates/manual/batches/{DAY}_landing_{BT}_{r}"; os.makedirs(f"{B}/logs", exist_ok=True); R = f"{L}/{r}"
    for a in ("README.md", "NOTES.md"):
        if os.path.exists(f"{R}/{a}"): shutil.copy(f"{R}/{a}", f"{B}/AGENT_README.md"); break
    if os.path.isdir(f"{R}/evidence"): shutil.copytree(f"{R}/evidence", f"{B}/evidence", dirs_exist_ok=True)
    for f in FILES:
        if os.path.exists(f"{R}/{f}"): shutil.copy(f"{R}/{f}", f"{B}/{f}")
    gates = []
    for st in ("pre", "land", "post"):
        p = f"{L}/lc_{r}/REPORT_{st}.md"
        if os.path.exists(p): shutil.copy(p, f"{B}/logs/REPORT_{st}.md"); gates += [l.rstrip() for l in open(p) if l.startswith("- ")]
    tp = f"{L}/lc_t0/REPORT_post.md"
    if os.path.exists(tp): gates += ["(group) " + l[2:].rstrip() for l in open(tp) if l.startswith("- ")]
    res = next((f"{R}/{f}" for f in ("RESULTS.c32w", "RESULTS.c32w.tsv") if os.path.exists(f"{R}/{f}")), None)
    out = [f"# Landing {BT}_{r} ({DAY}): in-place run {r} of landing group {G}", "",
           f"Agent {AG} (Codex pass 32 regate), coordinator account A, landing group {G} (land_cw.sh: session_kit/run_template.sh, land_check",
           "pre / land / post). Agent README: AGENT_README.md.", "", "## Rows (in place)", ""]
    if res:
        rows = [l.rstrip("\n").split("\t") for l in open(res) if l.strip()]; h = rows[0]
        out += ["| address | new leaf | HEAD strict | new strict | new plain | test |", "|---|---|---|---|---|---|"]
        for q in rows[1:]:
            d = dict(zip(h, q)); nl = d.get("new_leaf", ""); nl = nl if len(nl) <= 90 else nl[:87] + "..."
            out.append(f"| 0x{q[0].upper()} | `{nl}` | {d.get('head_st','')} | {d.get('new_st','')} | {d.get('new_ns','')} | {d.get('test','')} |")
    out += ["", "## Coordinator's checks (land_check reports)"] + gates + ["", "## Debt", "See DEBT.tsv." if os.path.exists(f"{R}/DEBT.tsv") else "None.", ""]
    open(f"{B}/README.md", "w").write("\n".join(out)); print(B, len(gates))
