# Agent DEF16 (2026-12-06): the def lane after DEF15

You replace agent DEF15 (its orm / orm2 landed, `batches/2026-12-06_landing_def15_*`; your worktree HEAD is that commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF15.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF16`). Workspace
   `$S/w23/agentDEF16` (write only there); worktree `$S/w23/wt_DEF16` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def15_orm/README.md`** (rulings 1-3, follow-ups) and its AGENT_NOTES.md (the
   0x0062CBB0 decode and the five-run 0x013B8A98 / 0x013B8AAC plan).
3. **`$S/w23/agentDEF15/`** (NOTES.md, HELD.tsv, gen/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF15. A row's `// Leaf:` line is its full self symbol (the lander rejects a truncated prefix). A strong `template<>` row that a new
shared-header includer would duplicate is re-authored as an explicit instantiation of the shared body (`landing_def15_orm`). RESULTS.tsv
old / new columns hold bare symbols only; relabel.tsv when a name or class changes. **Every** grade, compile and land_check call waits while
`$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set: DEF15's. Before editing a header not in it, check it is not in
BRIEF_BEH19.md's set (the CThing-family headers are BEH's: file HEADER_REQUESTS lines) and say which in NOTES. BEH19 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **`PRIORITY def17`:** 0x0067C020 / 0x0067C110 / 0x0067C200 onto the shared map (PDB template selves); 0x0067BFB0 / 0x0067B820 selves to
   the one-argument Transfer<T>; 0x004ECD6B to its PDB GFSerialiseMapBinaryOut spelling (then the last nf311 0x00679740 line closes).
2. **The unlanded CWorld tier-1b rows** (new rows): 0x0062A180, 0x0062AE50, 0x0062B8E0, 0x0062BB70, 0x0062D190 (one register off; 30
   spellings tried before: read its HELD notes first), and 0x0062CBB0 (DEF15's decode; its CThing-family needs go in HEADER_REQUESTS).
3. **0x013B8A98 / 0x013B8AAC campaign, run 1 only:** compile every emitter and record which spelling each emits; hand back the census.
4. If context remains: the unlanded tier-1b quest-script rows in `$S/w23/t1b_unlanded.tsv` (address, length, PDB symbol), smallest first;
   skip any over 1,500 bytes.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7`; hdrcheck2 `=same`
plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own PIDs. Hand back per
run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short
report.
