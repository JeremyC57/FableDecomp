# Agent BEH27 (2026-12-06): the behaviour lane after BEH26

You replace agent BEH26 (its uSW and uOBs landed, `batches/2026-12-06_landing_beh26_*`; your worktree HEAD is the later landing commit).
Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH26.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH27`). Workspace
   `$S/w23/agentBEH27` (write only there); worktree `$S/w23/wt_BEH27` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh26_uSW/README.md`** (ruling 1, the relabel hand step) and its AGENT_NOTES.md.
3. **`$S/w23/agentBEH26/`** (NOTES.md, HELD.tsv, **work/uOB_wip** with the graded CThingObject ctor draft and overlay, tools), read-only: copy
   what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH26 (beh25 ruling 2: a ctor run carries every slot respell its `??_7` needs). A run that respells a row whose catalog name is a
stand-in (`vfunc_N`, `sub_`) carries relabel.tsv (address, module, name). Header set: BEH26's (the CThing family incl. CThingSwitch.h,
CThingObject.h, CThingTrackNode.h) plus CTCSinglePersonOccupiable.h. Before editing a header not named here, check it is not in
BRIEF_DEF21.md's set and say which in NOTES. Measure EXPECTED_MOVES after your relabel.tsv and with the derived lines that would really apply.
Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep
the workspace small. DEF21 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The 0x007031C0 CThingObject ctor unit:** OnCreate 0x007032F0 (port), IsCover 0x00703780 with its callee 0x0087C420 respelt to
   `?IsOfType@CTCSinglePersonOccupiable@@QBE_NW4EOccupyType@@@Z`, ~CThingObject 0x007042A0 and `??_GCThingObject` 0x00704280 (FableWin), and
   the ctor from BEH26's draft, as one landing.
2. 0x004C7A70's five made-up binders onto `?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ`; 0x00411010's template `Transfer` spelling.
3. 0x0083D940 CThingPhysicalSwitch::SerialiseGameState (the last binder on T3 nf310 line 0x006A5AF0; close it).
4. T3 nf437's six rows (0x0089B780, 0x0089BB30, 0x0093B8B0, 0x009547D0, 0x00954B50, 0x00954E30) onto CThing.h GetTC; then the behaviour
   pool rows in `$S/w23/beh_unlanded.tsv`, smallest first.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
