# Agent DEF22 (2026-12-06): the def lane after DEF21

You replace agent DEF21 (its me1 / me2 / cc / fc / tp landed, `batches/2026-12-06_landing_def21_*`: the CComponent ctor / dtor unit is done;
your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF21.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF22`). Workspace
   `$S/w23/agentDEF22` (write only there); worktree `$S/w23/wt_DEF22` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def21_me1/README.md`** (the /Os-owner recipe as satisfied, the open list) and
   its AGENT_NOTES.md; `..._def21_cc/AGENT_README.md` and evidence/ (CENSUS, LINK) as the worked example.
3. **`$S/w23/agentDEF21/`** (NOTES.md, HELD.tsv, tools), `$S/w23/agentDEF19/held/` and `$S/w23/agentDEF20/gen/mivt.py`, read-only: copy what
   you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF21. Every run's RESULTS.tsv carries your own verdicts (a carried-over run is re-graded and re-marked: land_scripted lands only
`ACCEPT`). A run whose rows' catalog names are stand-ins or wrong modules carries relabel.tsv. Header set: DEF21's (DEF18's plus the
NUISystem headers). Before editing a header not in your set, check it is not in BRIEF_BEH27.md's set and say which in NOTES. Measure
EXPECTED_MOVES after your relabel.tsv and with only the derived lines that will really apply. Evidence files hold address + mnemonic only.
**Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. BEH27 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **DEF19's held list rows** 0x00530F30 FindAllChildren / 0x00531000 FindAllChildrenOfType (STLport `list<CComponent*>` push_back / insert
   copies v retail 0x0042B6B8 / 0x0042AB8A) and 0x0054E980 FakeChildDying (`__find` v 0x00535FE4) by the /Os-owner recipe: land the retail
   owners under their STLport spellings first, then the rows with the four-part record and DEBT lines.
2. 0x00531BA0 AddPositionChild and 0x00531EC0 Update (the last CComponent slot conflicts); 0x0042B72B with 0x0042AC52's binder; the 0x0053CB7F
   binder onto 0x0042B755.
3. 0x0043F230; 0x0067CF40's binder; campaign run 3; the Ego_d default path in NUISystem_CScrollingViewport.h; 0x0062A180.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing
order. End with a short report.
