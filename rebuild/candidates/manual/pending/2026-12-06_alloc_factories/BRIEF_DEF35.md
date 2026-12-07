# Agent DEF35 (2026-12-07): the def lane after DEF34

You replace agent DEF34 (its vs / vl / hs2 / hu landed, `batches/2026-12-07_landing_def34_*`; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF34.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF35`). Workspace
   `$S/w23/agentDEF35` (write only there); worktree `$S/w23/wt_DEF35` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def34_vs/README.md`** (R34-1 to R34-3, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv / HEADER_REQUESTS.tsv; the DEF33 record `2026-12-07_landing_def33_he/README.md` (R-LINKORDER-1).
3. **`$S/w23/agentDEF34/`** (NOTES.md, gen/, runs/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_DEF34. Header set: DEF34's (fable_containers.h only as R34-3 allows) plus **engine/CTCInventoryExperience.h,
engine/NInventory_CTCInventoryBase.h and engine/CTCInGameMenu.h**. CWorld.h stays with the BEH lane. Before editing any other header, check it
is not in BRIEF_BEH42.md's set and say which in NOTES. A T3 line your run retires goes in the run's T3_PULL.tsv with the exact line. A
TABLE_CHANGES line witnessed by a row outside your run goes in HAND_TABLE_CHANGES.tsv. Derived `??_E` slot lines are never applied. Never
leave a background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call
waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. BEH42 runs at the same time. land_check runs without the git shim on PATH.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x00D38F30 under R34-3:** search all three PDB name sets (and the FableWin public symbols) for the `_Vector_base(n,a)` instance at
   0x0050FA40 and for the `vector<long>(n)` instance at 0x00D38F30. Rename 0x0050FA40 only on a PDB spelling; if retail folded several
   instances at 0x0050FA40, hand back the evidence as a ruling instead of a second spelling. The decl-only opt-in is granted with that name.
2. 0x0056FC5D CTCInventoryExperience::GlobalUpdate (DEF34's HELD plan) onto CTCInventoryExperience.h / NInventory_CTCInventoryBase.h.
3. 0x005F3BCF onto the shared headers (drops the made-up `??0CLongFillVector` line at 0x00512630, NAME_FIXES).
4. Campaign run 4 (0x0047E07F on a full retail-layout CTCInGameMenu.h variant) and run 5 (0x0056BE00 / 0x00625ED0).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
HELD.tsv, FLAGS.tsv if any, and the landing order. End with a short report.
