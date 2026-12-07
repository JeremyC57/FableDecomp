# Agent DEF29 (2026-12-07): the def lane after DEF28

You replace agent DEF28 (its cs / cc landed, `batches/2026-12-07_landing_def28_*`; your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF28.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF29`). Workspace
   `$S/w23/agentDEF29` (write only there); worktree `$S/w23/wt_DEF29` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def28_cs/README.md`** (rulings incl. R28-1, the open list) and its AGENT_NOTES.md /
   HELD.tsv / `held_setters/DIFF.txt`; the DEF27 record `2026-12-07_landing_def27_lr/README.md` (R27-1 to R27-3).
3. **`$S/w23/agentDEF28/`** (NOTES.md, runs/, held/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF28. **R28-1:** an add-only CCountedPointer.h opt-in may change only the inline body of `CCountedPointer& operator=(const
CCountedPointer&)` (the PDB spelling `QAEAAV0@ABV0@@Z`); never a `void` return. Header set: DEF28's plus **engine/CCountedPointer.h
(add-only, transitive includer proof)**. Before editing a header not in your set, check it is not in BRIEF_BEH35.md's set and say which in
NOTES. Derived `??_E` slot lines are never applied. No descriptive line for a plain std:: spelling (GOTCHAS 2026-12-07). Measure
EXPECTED_MOVES after your relabel.tsv and with only the derived lines that will really apply. Evidence files hold address + mnemonic only.
**Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. BEH35 runs at the same
time. land_check runs without the git shim on PATH.

## Scope, in order (stop when your context runs low; keep tool output short)
1. The CList setters 0x0053CE97 / 0x0053CED4 with ShareData 0x0053CEAE (R28-1), then RestoreState 0x00536C64.
2. Campaign run 3 rest: 0x0053852B, 0x00587A41, 0x0053D200, 0x0053DDD0.
3. Campaign runs 4-5 as full ports (0x0047E07F, 0x0056BE00, 0x00625ED0) onto the shared headers.
4. 0x0062A180; the CWorld rows 0x0062D3D0 / 0x0062BB70 / 0x0062B8E0 / 0x0062AE50 (CWorld.h is the BEH lane's: HEADER_REQUESTS).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
HELD.tsv, FLAGS.tsv if any, and the landing order. End with a short report.
