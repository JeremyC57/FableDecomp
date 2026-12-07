# Agent DEF33 (2026-12-07): the def lane after DEF32

You replace agent DEF32 (its gf landed, `batches/2026-12-07_landing_def32_gf`; he held under R32-2; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF32.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF33`). Workspace
   `$S/w23/agentDEF33` (write only there); worktree `$S/w23/wt_DEF33` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def32_gf/README.md`** (R32-1 to R32-3, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv / `held_he/`; the R-LINKORDER-1 /Os-owner precedent in `batches/2026-12-06_landing_def21_cc/README.md` (11 DEBT
   symbols) and `2026-12-06_landing_beh24_*`.
3. **`$S/w23/agentDEF32/`** (NOTES.md, runs/he), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF32. Header set: DEF32's (NUISystem headers, CCountedPointer.h, CTCHeroExperience.h, CTCInGameMenu.h; add-only). CWorld.h stays
with the BEH lane. Before editing any other header, check it is not in BRIEF_BEH39.md's set (incl. the CAnimFilter headers) and say which in
NOTES. A TABLE_CHANGES line witnessed by a row outside your run goes in HAND_TABLE_CHANGES.tsv. Derived `??_E` slot lines are never applied.
Never leave a background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile and
land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. BEH39 runs at the same time. land_check runs without
the git shim on PATH.

## Scope, in order (stop when your context runs low; keep tool output short)
1. Run he (CTCHeroExperience ctor 0x006D7170 / implicit dtor 0x006DB7E0 / 0x006DA9A0) under R32-2: for each of the five gained STLport copies
   give its retail address and owner; symeq it against every landed object that carries the symbol; for each copy no landed object carries
   identically, complete the /Os-owner recipe (owner landed or landed in the same hand-back, a retail-order VC7.1 link that keeps the owner's
   copy, DEBT lines in the record). Then hand he back with that evidence.
2. The CTCHeroExperience slot owners 0x006D8B00 / 0x006D6330 / 0x006D8CA0 (respell to the PDB selves).
3. Campaign run 4 (~CTCInGameMenu 0x0047E07F on a full retail-layout CTCInGameMenu.h variant) and run 5 (0x0056BE00 / 0x00625ED0); 0x0056FC5D.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
HELD.tsv, FLAGS.tsv if any, and the landing order. End with a short report.
