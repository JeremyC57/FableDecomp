# Agent BEH32 (2026-12-06): the behaviour lane after BEH31

You replace agent BEH31 (its uTP landed, `batches/2026-12-06_landing_beh31_uTP`: T3 nf437 closed; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH31.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH32`). Workspace
   `$S/w23/agentBEH32` (write only there); worktree `$S/w23/wt_BEH32` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh31_uTP/README.md`** (the open list) and its AGENT_NOTES.md / HELD.tsv (the
   0x00834760 plan) / NAME_FIXES.tsv.
3. **`$S/w23/agentBEH31/`** (NOTES.md, tools), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH31 (symeq check of every gained NEQ pick-any copy against the landed build; relabel.tsv; orig/ and head/ on HEAD; stale table
lines as deletes witnessed in-run else HAND; R522-7 in-place renames as ruled in landing_beh28_uTF). Header set: BEH31's plus CTCCarrying.h.
Before editing a header not named here, check it is not in BRIEF_DEF26.md's set and say which in NOTES. Measure EXPECTED_MOVES after your
relabel.tsv and with the derived lines that would really apply. Evidence files hold address + mnemonic only. **Every** grade, compile and
land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. DEF26 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x006643C0 `?UpdateAction@CThingCreatureBase@@IAEXXZ`** (landed QAE; Ego_r + FableWin protected): the access rename across its binders
   0x0082FD90, 0x00834760, 0x006AD9D0 and the holder of call site 0x006645CF (R522-7 in place where row-local; ported rows on the header
   opt-in), as one unit; then **0x00834760** ported (GetWorld + CWorld slot 8 GetGameLODCentre), which moves 0x004C7AA0 to agree_pdb.
2. T3 nf305's three binders of 0x00661ED0 (0x008B0610, 0x0093E2D0, 0x00856B10) onto `?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ`,
   closing that line.
3. 0x0083C800 / 0x0083CA90 CThingSwitch.h ports; 0x0074BAA0 full port; 0x00849700 / 0x00849380.
4. The behaviour pool rows in `$S/w23/beh_unlanded.tsv`, smallest first.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
