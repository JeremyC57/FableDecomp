# Agent DEF31 (2026-12-07): the def lane after DEF30

You replace agent DEF30 (its nf / ss / pe landed, `batches/2026-12-07_landing_def30_*`; your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF30.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF31`). Workspace
   `$S/w23/agentDEF31` (write only there); worktree `$S/w23/wt_DEF31` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def30_nf/README.md`** (R30-1, the 0x013B8AA0 ruling, the open list) and its
   AGENT_NOTES.md / HELD.tsv / NAME_FIXES.tsv; the DEF29 record `2026-12-07_landing_def29_su/README.md`.
3. **`$S/w23/agentDEF30/`** (NOTES.md, runs/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF30. Before a descriptive name, search every PDB name set (Ego_r, FableWin, `ghidra_out/egod_carved_names.tsv` incl. PUB32 data
names with no address) for a class static or global whose type and users fit; a fitting one-set name beats a style name. Header set:
DEF30's (NUISystem headers, CCountedPointer.h add-only). Before editing a header not in your set, check it is not in BRIEF_BEH37.md's set
and say which in NOTES. A TABLE_CHANGES line witnessed by a row outside your run goes in HAND_TABLE_CHANGES.tsv. Derived `??_E` slot lines
are never applied. Measure EXPECTED_MOVES after your relabel.tsv and with only the derived lines that will really apply. Evidence files hold
address + mnemonic only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace
small. BEH37 runs at the same time. land_check runs without the git shim on PATH.

## Scope, in order (stop when your context runs low; keep tool output short)
1. 0x013B8AA0 `?GLastInputTime@CMenuEntry@NUISystem@@1NA` (protected static, Ego_d) for the made-up `?g_MenuTimer@@3NA`, one unit: GoForward
   0x0053D720, ProcessEvent 0x0053D200, GoBackwards 0x0053DDD0 (its port, reusing GOFORWARD_BACKWARDS and CList::GetPreviousSelected) and
   NUISystem_CMenuEntry.h (add-only: an opt-in declaring the static; the old `extern` stays for unconverted includers until none remain).
2. 0x00587A41 DeleteMenuComponents; the 0x0053C965 binders 0x006DB7E0 / 0x0056FC5D (made-up `??1CPickupList@@QAE@XZ`; CTCHeroExperience is
   not in your set: check the BEH set and HEADER_REQUESTS).
3. Campaign runs 4-5 as full ports (0x0047E07F, 0x0056BE00, 0x00625ED0); then 0x0062A180 and the CWorld rows (CWorld.h: HEADER_REQUESTS).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
HELD.tsv, FLAGS.tsv if any, and the landing order. End with a short report.
