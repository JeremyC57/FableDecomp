# Agent DEF27 (2026-12-06): the def lane after DEF26

You replace agent DEF26 (its ba / rd landed, `batches/2026-12-06_landing_def26_*`; your worktree HEAD is that landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF26.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF27`). Workspace
   `$S/w23/agentDEF27` (write only there); worktree `$S/w23/wt_DEF27` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def26_ba/README.md`** (the open list) and its AGENT_NOTES.md / HELD.tsv (the
   g_ListRegistry scope-2 plan) / NAME_FIXES.tsv / HEADER_REQUESTS.tsv.
3. **`$S/w23/agentDEF26/`** (NOTES.md, held/, gen/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF26 (R522-7 rename / port per row; ruling 9; NF532-4 identity by symeq.py against the landed build, listing the identical landed
copies; a copy no landed object carries holds the row unless the /Os-owner recipe covers it; RN564-2; R-WFB1-AMBIG; one PDB set = proven;
T3-named rows held unless your run is that port; no made-up name where a PDB name exists, a best-guess name only with a descriptive line).
Header set: DEF26's (incl. engine/C2DVector.h add-only). Before editing a header not in your set, check it is not in BRIEF_BEH32.md's /
BRIEF_BEH33.md's set and say which in NOTES; CWorld.h is the BEH lane's: ask by HEADER_REQUESTS. Measure EXPECTED_MOVES after your
relabel.tsv and with only the derived lines that will really apply. A row whose manifest name is a stand-in gets its relabel line. Evidence
files hold address + mnemonic only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the
workspace small. The BEH lane runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. Campaign run 3's `g_ListRegistry` cascade as one unit (DEF26's HELD plan): ~CList 0x0053B7F0 over its three vftables, the member-dtor
   callees 0x005357E0 / 0x0053CD46 off their wrong-module stand-ins, 0x00535F38 `__find<CList*>` (catalogued as CComponent*), 0x0053C8D0
   std::find (/Gr), 0x0053C7B9 list erase, Die 0x00536A30 with its NUISystem declarations; then delete the `g_ListRegistry` line.
2. Run 4's 0x0047E07F, run 5's 0x0056BE00 / 0x00625ED0 (`PRIORITY def27` campaign line).
3. 0x0062A180; the CWorld rows 0x0062D3D0 / 0x0062BB70 / 0x0062B8E0 / 0x0062AE50 (HEADER_REQUESTS for CWorld.h if needed).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, HELD.tsv and the
landing order. End with a short report.
