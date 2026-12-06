# Agent DEF25 (2026-12-06): the def lane after DEF24

You replace agent DEF24 (its p5 / pe / lc / vd landed, `batches/2026-12-06_landing_def24_*`; rm held on ruling 2 there; your worktree HEAD is
the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF24.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF25`). Workspace
   `$S/w23/agentDEF25` (write only there); worktree `$S/w23/wt_DEF25` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def24_p5/README.md`** (rulings 1-2, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv / held_rm/; the newest GOTCHAS lines.
3. **`$S/w23/agentDEF24/`** (NOTES.md, runs/rm, the 179-source census tool), read-only: copy what you use. Shared coordinator tools:
   `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF24 (each run's RESULTS.tsv carries your own ACCEPT verdicts; relabel.tsv for stand-in / wrong-module catalog names; a stale table
line goes in TABLE_CHANGES as a delete witnessed by a row of that run, else in HAND_TABLE_CHANGES; each run's orig/ and head/ built on HEAD;
R522-7 in-place renames (name / access / qualifiers only, HEAD's grade) as ruled in landing_beh28_uTF; a model change is a port onto the
shared headers). Header set: DEF24's (DEF18's plus the NUISystem headers and COccupiableDef.h) plus COpinionReactionManager.h and
CReactionMatch*.h. Before editing a header not in your set, check it is not in BRIEF_BEH30.md's set and say which in NOTES. Measure
EXPECTED_MOVES after your relabel.tsv and with only the derived lines that will really apply. Evidence files hold address + mnemonic only.
**Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. BEH30 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **rm:** 0x0067CE50 fully onto the shared headers (`std::list<CReactionMatch*>`), then the 0x0067CF40 `??4CReactionMatchList` binder delete.
2. 0x00555CF0's self `UAEXH` -> `?ProcessEvent@CScrollableList@NUISystem@@UAEXW4EEvent@2@@Z` with its made-up `Observer` base binder of
   0x0052E830 (port 0x00555CF0 onto the shared headers if the rename alone cannot carry it).
3. The 0x013B8A98 campaign: run 3's `g_ListRegistry` line (port both emitters 0x00536A30 and 0x0053B7F0, then delete it), run 4's 0x0047E07F,
   run 5's 0x0056BE00 / 0x00625ED0.
4. 0x00531BA0 (DEF23's held port); 0x0062A180 and the CWorld rows 0x0062AE50 / 0x0062D190 / 0x0062B8E0 / 0x0062BB70 / 0x0062CBB0.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing
order. End with a short report.
