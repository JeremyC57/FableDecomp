# Agent DEF26 (2026-12-06): the def lane after DEF25

You replace agent DEF25 (its rm / sl landed, `batches/2026-12-06_landing_def25_*`; your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF25.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF26`). Workspace
   `$S/w23/agentDEF26` (write only there); worktree `$S/w23/wt_DEF26` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def25_rm/README.md`** (the C2DVector.h grant, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv / HEADER_REQUESTS.tsv.
3. **`$S/w23/agentDEF25/`** (NOTES.md incl. the pkcmp NOOBJ gotcha, held/00531ba0 v7 / v9, gen/), read-only: copy what you use. Shared
   coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF25. Before hand-back, check every gained NEQ pick-any copy pk reports at a table address against the landed build with symeq and
list the identical landed copies; a copy no landed object carries holds the row unless the /Os-owner recipe covers it. Header set: DEF25's
(DEF18's plus the NUISystem headers, COccupiableDef.h, COpinionReactionManager*.h, CReactionMatch*.h) plus **engine/C2DVector.h (add-only,
granted for 0x00531BA0)**. Before editing a header not in your set, check it is not in BRIEF_BEH31.md's set and say which in NOTES. Measure
EXPECTED_MOVES after your relabel.tsv and with only the derived lines that will really apply. Evidence files hold address + mnemonic only.
**Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. BEH31 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. 0x00531BA0 AddPositionChild with an add-only C2DVector.h operator+ form for its last sum.
2. Campaign run 3's `g_ListRegistry` cascade as one unit: 0x00536A30 / 0x0053B7F0 ports with 0x0053C8D0 (std::find, /Gr) and 0x0053C7B9 (list
   erase) respelt from their stand-in / made-up selves; then delete the `g_ListRegistry` line.
3. 0x00556540 CanAcceptChanges (`?CanAcceptChanges@CRedefinerList@NUISystem@@SI_NXZ`) and the 0x013B8AC4 static
   `?PRedefinerList@CRedefinerList@NUISystem@@1PAV12@A` (Ego_d, one PDB set) across its three made-up emitters.
4. Run 4's 0x0047E07F, run 5's 0x0056BE00 / 0x00625ED0; then 0x0062A180 and the CWorld rows.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing
order. End with a short report.
