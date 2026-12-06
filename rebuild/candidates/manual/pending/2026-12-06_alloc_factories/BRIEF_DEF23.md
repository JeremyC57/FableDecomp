# Agent DEF23 (2026-12-06): the def lane after DEF22

You replace agent DEF22 (its er / fd / fa landed, `batches/2026-12-06_landing_def22_*`; us held on ruling 1 there; your worktree HEAD is the
later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF22.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF23`). Workspace
   `$S/w23/agentDEF23` (write only there); worktree `$S/w23/wt_DEF23` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def22_er/README.md`** (rulings 1-2) and its AGENT_NOTES.md / held_us/.
3. **`$S/w23/agentDEF22/`** (NOTES.md, HELD.tsv, runs/us measured and ready but for 0x005367F3, tools), read-only: copy what you use. Shared
   coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF22 (each run's RESULTS.tsv carries your own ACCEPT verdicts; relabel.tsv for stand-in / wrong-module catalog names; the /Os-owner
recipe with its four-part record and DEBT lines). Header set: DEF22's (DEF18's plus the NUISystem headers) plus COccupiableDef.h. Before
editing a header not in your set, check it is not in BRIEF_BEH28.md's set and say which in NOTES. Measure EXPECTED_MOVES after your
relabel.tsv and with only the derived lines that will really apply. Evidence files hold address + mnemonic only. **Every** grade, compile and
land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. BEH28 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x005367F3 CList::Update onto NUISystem_CList.h**, then agentDEF22/runs/us with it as one unit (0x0052C7E0, 0x0054BA20, the three
   deletes, the 0x00531EC0 slot line), re-measured at your HEAD.
2. **0x0047E196 SaveGame's strong row-local `vector<CComponent*>::erase` onto the shared STLport vector** (the LNK2005 with 0x0053B321's copy).
3. 0x00531BA0 AddPositionChild; 0x0042B72B with 0x0042AC52's binder; the 0x0053CB7F binder onto 0x0042B755.
4. 0x0043F230; 0x0067CF40's binder; campaign run 3; the Ego_d default path in NUISystem_CScrollingViewport.h; 0x0062A180.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing
order. End with a short report.
