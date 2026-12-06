# Agent BEH29 (2026-12-06): the behaviour lane after BEH28

You replace agent BEH28 (its uTF / uTR landed, `batches/2026-12-06_landing_beh28_*`; uWF ruled; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH28.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH29`). Workspace
   `$S/w23/agentBEH29` (write only there); worktree `$S/w23/wt_BEH29` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh28_uTF/README.md`** (the uWF ruling and its three conditions) and its
   AGENT_NOTES.md / HELD.tsv / NAME_FIXES.tsv / held_uWF/.
3. **`$S/w23/agentBEH28/`** (NOTES.md, runs/uWF graded, tools), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`
   (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH28 (each run's RESULTS.tsv carries your own ACCEPT verdicts; relabel.tsv for stand-in / wrong-module catalog names; a stale table
line a respell leaves goes in TABLE_CHANGES as a delete). Header set: BEH28's (the CThing family, CTCSinglePersonOccupiable.h, EOccupyType.h,
NGraphicAppearance_CTCGraphicAppearanceSprite.h, CMainGameComponent.h) plus CAIStateGroupBehaviourBase.h, CTCCreatureGenerator.h,
CThingCreatureBase.h, CTCIdleScheduler.h. Before editing a header not named here, check it is not in BRIEF_DEF23.md's set and say which in
NOTES. Measure EXPECTED_MOVES after your relabel.tsv and with the derived lines that would really apply. Evidence files hold address +
mnemonic only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. DEF23 runs
at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **uWF** (0x00415FD3 ConvertWFToSeconds with 0x00702C60, 0x0096F570, 0x006FDD60, 0x0074BAA0, 0x00957A20) re-measured at your HEAD under the
   ruling: the two row-local rows as name-only R522-7 renames at HEAD's grade; land_check pre on all six; RESULTS ACCEPT.
2. 0x00833010 SetNewBrain with its binders (0x008018B0 `?Clear@CTCIdleScheduler@@QAEXXZ`, 0x004C7A00 `?GetPlayerManager@CThing@@IAEAAVCPlayerManager@@XZ`,
   0x004C7AA0's made-up self) and 0x0083C800, so 0x004C7A70 / 0x004C7A00 lose their made-up binders.
3. The full ports of 0x00957A20 (self `?UpdateEmote@CAIStateGroupBehaviourBase@@IAE_NXZ`) and 0x0074BAA0.
4. T3 nf437's six rows (0x0089B780, 0x0089BB30, 0x0093B8B0, 0x009547D0, 0x00954B50, 0x00954E30) onto CThing.h GetTC; then the behaviour
   pool rows in `$S/w23/beh_unlanded.tsv`, smallest first.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
