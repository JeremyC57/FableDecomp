# Agent DEF24 (2026-12-06): the def lane after DEF23

You replace agent DEF23 (its us / sg / sd / rt landed, `batches/2026-12-06_landing_def23_*`; your worktree HEAD is the later landing commit).
Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF23.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF24`). Workspace
   `$S/w23/agentDEF24` (write only there); worktree `$S/w23/wt_DEF24` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def23_us/README.md`** (the open list) and its AGENT_NOTES.md / HELD.tsv /
   NAME_FIXES.tsv; DEF15 / DEF18's campaign plan for 0x013B8A98 (`..._def18_vp2/AGENT_NOTES.md`).
3. **`$S/w23/agentDEF23/`** (NOTES.md, held/00531ba0, tools), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`
   (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF23 (each run's RESULTS.tsv carries your own ACCEPT verdicts; relabel.tsv for stand-in / wrong-module catalog names; a stale table
line goes in TABLE_CHANGES as a delete; the /Os-owner recipe with its four-part record and DEBT lines). Header set: DEF23's (DEF18's plus the
NUISystem headers and COccupiableDef.h). Before editing a header not in your set, check it is not in BRIEF_BEH29.md's set and say which in
NOTES. Measure EXPECTED_MOVES after your relabel.tsv and with only the derived lines that will really apply. Evidence files hold address +
mnemonic only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. BEH29 runs
at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x013B8A98 `?...@CComponent...@1V...` (the protected static):** respell its two wrong caller spellings (0x0053A0A1 public `2V`,
   0x0053673B made-up `g_ComponentList`), then the campaign runs 3-5 (`PRIORITY def7`) as far as context allows.
2. 0x00531BA0 AddPositionChild (DEF23's held port, 226 v 227: one `fxch`).
3. 0x0043F230 (`_List_base<CIntelligentPointer<const CThing>>::clear`) self + binder; 0x0067CF40's `??4CReactionMatchList` binder.
4. The Ego_d default path in NUISystem_CScrollingViewport.h; 0x0062A180; the CWorld rows 0x0062AE50 / 0x0062D190 / 0x0062B8E0 / 0x0062BB70 /
   0x0062CBB0.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing
order. End with a short report.
