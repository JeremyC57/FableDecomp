# Agent BEH31 (2026-12-06): the behaviour lane after BEH30

You replace agent BEH30 (its uMZ / uNF / uFE / uGW landed, `batches/2026-12-06_landing_beh30_*`; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH30.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH31`). Workspace
   `$S/w23/agentBEH31` (write only there); worktree `$S/w23/wt_BEH31` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh30_uMZ/README.md`** (the hand steps, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv.
3. **`$S/w23/agentBEH30/`** (NOTES.md, tools), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH30. Before hand-back, check every gained NEQ pick-any copy pk reports at a table address against the landed build with symeq
(compile the landed emitters with catalog flags, e.g. `recheck.py` + `vland.py --recheck-landed`) and list the identical landed copies; a
copy no landed object carries holds the row. Header set: BEH30's plus CTCPerceiveThing.h, the CAIStateGroup_Maze*.h headers, CThingCreatureBase.h
and CWorld.h (add-only). Before editing a header not named here, check it is not in BRIEF_DEF25.md's set and say which in NOTES. Measure
EXPECTED_MOVES after your relabel.tsv and with the derived lines that would really apply. Evidence files hold address + mnemonic only.
**Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. DEF25 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. 0x0089B780, the last T3 nf437 row (943 bytes), onto CThing.h GetTC (the coordinator closes the family line when it lands).
2. 0x00834760 (GetWorld + CWorld slot 8 GetGameLODCentre), the last made-up binder of 0x004C7AA0; T3 nf305's three binders of 0x00661ED0
   (0x008B0610, 0x0093E2D0, 0x00856B10), closing that line.
3. 0x0083C800 / 0x0083CA90 CThingSwitch.h ports; 0x0074BAA0 full port; 0x00849700 / 0x00849380.
4. The behaviour pool rows in `$S/w23/beh_unlanded.tsv`, smallest first.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
