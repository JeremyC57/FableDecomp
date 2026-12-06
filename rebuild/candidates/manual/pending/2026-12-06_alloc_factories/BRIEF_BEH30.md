# Agent BEH30 (2026-12-06): the behaviour lane after BEH29

You replace agent BEH29 (its uWF / uDD / uSB / uUE landed, `batches/2026-12-06_landing_beh29_*`; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH29.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH30`). Workspace
   `$S/w23/agentBEH30` (write only there); worktree `$S/w23/wt_BEH30` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh29_uWF/README.md`** (the hand steps, the open list) and its AGENT_NOTES.md /
   HELD.tsv; the newest GOTCHAS lines (dependent runs, cross-run witnesses).
3. **`$S/w23/agentBEH29/`** (NOTES.md, tools lcpre.sh / lcnc.sh), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`
   (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH29 (each run's RESULTS.tsv carries your own ACCEPT verdicts; relabel.tsv for stand-in / wrong-module catalog names; a stale table
line a respell leaves goes in TABLE_CHANGES as a delete, witnessed by a row of the same run, else in HAND_TABLE_CHANGES; R522-7 in-place
renames only as ruled in landing_beh28_uTF). Prefer runs that stand on HEAD alone; if one run needs another, say so and build its orig/ and
head/ on HEAD, not on the sandbox. Header set: BEH29's plus CThingSwitch.h, CThingHolySite.h, CThingMarker.h. Before editing a header not
named here, check it is not in BRIEF_DEF24.md's set and say which in NOTES. Measure EXPECTED_MOVES after your relabel.tsv and with the derived
lines that would really apply. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits while
`$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. DEF24 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. T3 nf437's six rows (0x0089B780, 0x0089BB30, 0x0093B8B0, 0x009547D0, 0x00954B50, 0x00954E30) onto CThing.h GetTC, closing the family
   line when the last lands.
2. 0x00661ED0 / 0x00834760 (last made-up binders of 0x004C7AA0 GetWorld); 0x00957B80 HandyMan::IsRunnable; 0x0083C800 / 0x0083CA90
   CThingSwitch.h ports; 0x0074BAA0 full port.
3. 0x00849700 / 0x00849380 (last binders of 0x004C7A70).
4. The behaviour pool rows in `$S/w23/beh_unlanded.tsv`, smallest first.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
