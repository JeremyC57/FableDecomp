# Agent DEF32 (2026-12-07): the def lane after DEF31

You replace agent DEF31 (its gl / dm landed, `batches/2026-12-07_landing_def31_*`; your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF31.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF32`). Workspace
   `$S/w23/agentDEF32` (write only there); worktree `$S/w23/wt_DEF32` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def31_gl/README.md`** (R31-1, the header grants, the open list) and its
   AGENT_NOTES.md / HELD.tsv / NAME_FIXES.tsv / HEADER_REQUESTS.tsv; the DEF27 record `2026-12-07_landing_def27_lr/README.md` (R27-3 on runs 4-5).
3. **`$S/w23/agentDEF31/`** (NOTES.md, runs/, gen/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF31. Header set: DEF31's plus **engine/CTCHeroExperience.h and engine/CTCInGameMenu.h** (granted, add-only: a retail-layout class
variant behind an opt-in, with the transitive includer proof). The one non-add-only change allowed: removing the unused `extern double
g_MenuTimer;` from NUISystem_CMenuEntry.h, with every landed includer compiled before and after and its object compared. CWorld.h stays with
the BEH lane. Before editing any other header, check it is not in BRIEF_BEH38.md's set and say which in NOTES. A TABLE_CHANGES line witnessed
by a row outside your run goes in HAND_TABLE_CHANGES.tsv. Derived `??_E` slot lines are never applied. Never leave a background job running
when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits while
`$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. BEH38 runs at the same time. land_check runs without the git shim on PATH.

## Scope, in order (stop when your context runs low; keep tool output short)
1. GForceProcessing 0x013B8AA8 to `?GForceProcessing@CMenuEntry@NUISystem@@1_NA` (protected; binder 0x0041E6D3 and the CMenuEntry rows that
   read it); the `g_MenuTimer` extern removal.
2. ~CTCHeroExperience 0x006DB7E0 ported on CTCHeroExperience.h (drops the made-up `??1CPickupList@@QAE@XZ` / `??1CAttackHistoryList@@QAE@XZ`
   binders; moves 0x0053C965).
3. Campaign run 4: ~CTCInGameMenu 0x0047E07F on a CTCInGameMenu.h retail-layout (12-byte vector) opt-in; run 5 (0x0056BE00 / 0x00625ED0) as
   full ports.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
HELD.tsv, FLAGS.tsv if any, and the landing order. End with a short report.
