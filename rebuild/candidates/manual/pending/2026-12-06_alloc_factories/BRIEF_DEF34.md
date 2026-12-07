# Agent DEF34 (2026-12-07): the def lane after DEF33

You replace agent DEF33 (its he / hs landed, `batches/2026-12-07_landing_def33_*`; hs2 held; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF33.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF34`). Workspace
   `$S/w23/agentDEF34` (write only there); worktree `$S/w23/wt_DEF34` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def33_he/README.md`** (R32-2 settled, R33-1 to R33-3, the hs2 grant, the open list)
   and its AGENT_NOTES.md / DEBT.tsv / NAME_FIXES.tsv / `held_hs2/`.
3. **`$S/w23/agentDEF33/`** (NOTES.md, runs/hs2, gen/ incl. linkord.sh / kept.py), read-only: copy what you use. Shared coordinator tools:
   `$S/w23/tools/`.

## Rules you inherit
As BRIEF_DEF33. Header set: DEF33's plus **stlport/fable_containers.h for one change only: a list `resize` declaration inside a new
`#ifdef` opt-in macro that no landed source defines** (show the diff is wholly inside that `#ifdef`). CWorld.h stays with the BEH lane.
Before editing any other header, check it is not in BRIEF_BEH40.md's set and say which in NOTES. The /Os-owner recipe (R-LINKORDER-1) with a
real retail-order link, as DEF33 did, settles a gained NEQ copy no landed object carries. A TABLE_CHANGES line witnessed by a row outside
your run goes in HAND_TABLE_CHANGES.tsv. Derived `??_E` slot lines are never applied. Never leave a background job running when you hand
back. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS`
exists. Keep the workspace small. BEH40 runs at the same time. land_check runs without the git shim on PATH.

## Scope, in order (stop when your context runs low; keep tool output short)
1. hs2: 0x006D8B00 CTCHeroExperience::OnInitialActivate with the `resize` opt-in; close T3 nf378's 0x006D8B00 line with it.
2. The selves 0x005D85DE / 0x005D82F3 (`vector<CComponent*>` / `_Vector_base<CComponent*>`, fixing the mis-bound `_Vector_base<long>` name),
   0x00512630 (`vector<long>`), 0x00D38F30; then 0x0056FC5D and 0x006D8AD0 onto the CTCHeroExperience member and STLport spellings (drops the
   `??1CPickupList@@QAE@XZ` line).
3. Campaign run 4 (0x0047E07F on a full retail-layout CTCInGameMenu.h variant) and run 5 (0x0056BE00 / 0x00625ED0).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
HELD.tsv, FLAGS.tsv if any, and the landing order. End with a short report.
