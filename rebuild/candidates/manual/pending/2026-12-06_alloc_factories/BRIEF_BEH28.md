# Agent BEH28 (2026-12-06): the behaviour lane after BEH27

You replace agent BEH27 (its uOB / uPS / uVL landed, `batches/2026-12-06_landing_beh27_*`: the CThingObject ctor unit is done and T3 nf310's
0x006A5AF0 line closed; your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH27.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH28`). Workspace
   `$S/w23/agentBEH28` (write only there); worktree `$S/w23/wt_BEH28` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh27_uOB/README.md`** (the open list) and its AGENT_NOTES.md / HELD.tsv /
   NAME_FIXES.tsv.
3. **`$S/w23/agentBEH27/`** (NOTES.md, tools such as lcpre.sh and binds.py), read-only: copy what you use. Shared coordinator tools:
   `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH27 (beh25 ruling 2; relabel.tsv for stand-in / wrong-module catalog names; each run's RESULTS.tsv carries your own ACCEPT
verdicts). Header set: BEH27's (the CThing family, CTCSinglePersonOccupiable.h, EOccupyType.h, NGraphicAppearance_CTCGraphicAppearanceSprite.h)
plus CMainGameComponent.h. COccupiableDef.h stays DEF's: ask by HEADER_REQUESTS if you need it again. Before editing a header not named here,
check it is not in BRIEF_DEF22.md's set and say which in NOTES. Measure EXPECTED_MOVES after your relabel.tsv and with the derived lines that
would really apply. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits while
`$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. DEF22 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x006A89E0 / 0x006A8930** (CThingFilter local models calling 0x0087C420 under other spellings) onto the shared headers, so 0x0087C420
   reads agree_pdb.
2. **0x00415FD3** `?DivideByGameSpeed@@YGMM@Z` -> `?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z` with 0x00702C60 and the 0x0096F570 port, as
   one unit.
3. 0x004C7A70's four remaining made-up binders onto `?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ`; 0x00411010's template `Transfer`
   (scan its 49 call sites' objects first).
4. T3 nf437's six rows (0x0089B780, 0x0089BB30, 0x0093B8B0, 0x009547D0, 0x00954B50, 0x00954E30) onto CThing.h GetTC; then the behaviour
   pool rows in `$S/w23/beh_unlanded.tsv`, smallest first.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
