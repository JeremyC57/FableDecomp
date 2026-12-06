# Agent DEF14 (2026-12-06): the def lane after DEF13

You replace agent DEF13 (its seven runs landed, `batches/2026-12-06_landing_def13_*`; your worktree HEAD is that commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF13.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF14`). Workspace
   `$S/w23/agentDEF14` (write only there); worktree `$S/w23/wt_DEF14` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def13_ctl/README.md`** (rulings 1-5, follow-ups) and its AGENT_NOTES.md.
3. **`$S/w23/agentDEF13/`** (NOTES.md, HELD.tsv, gen/ with the emitter census and s_unit_check sandbox), read-only: copy what you use. Shared
   coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF13 (R522-7 with rename / port per row; ruling 9; NF532-4 identity by symeq.py with a census of every landed emitter; RN564-2;
R-WFB1-AMBIG; R524-1; one PDB set = proven; R1 = the PDBs' compiler-generated flags; T3-named rows held unless your run is that port, and say
so in NOTES; no made-up name where a PDB name exists). RESULTS.tsv old / new columns hold bare symbols only; hand back relabel.tsv when a
row's name or class changes. A header edit that removes or moves a line pins any line-based assert (`FABLE_STATIC_ASSERT_AT`). Runs in
land_scripted format with EXPECTED_MOVES.tsv; land_check pre run by you (claim-only FAIL is fine). **Every** grade, compile and land_check call
waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set: DEF13's (incl. CReactionFrequencyTraitsArray.h,
COpinionReactionManagerDef.h, CBlurredAttitudesDef.h, CFrontEndDef.h). BEH17 runs at the same time (it holds CThing.h, CClass.h,
CClassFactory.h, CThingObject.h, CThingManager.h, CEnginePrimitivePrepareInfo.h, CTCBattleCharge.h).

## Scope, in order (stop when your context runs low; keep tool output short)
1. **`PRIORITY def15`:** 0x0067D6B0 port (binds the Ego_r resize spelling at 0x0067D610); 0x00431E40's `??0CFrontEndDef` copy (Option S of
   0x00433080); 0x0067C3B0 / 0x0067C570 respells (COpinionReactionManagerDef GetSizeofClass and `??_G`); the CBlurredAttitudesDef R1 opt-in;
   the unused CFrontEndDef.h macro removal.
2. 0x0062AA70 / 0x0062AB00 (bind `?IsAbleToSneak@CTCStealth@@QBE_NXZ`); 0x0062CBB0; 0x0062A180.
3. 0x00404C70 with the DXUT ImeUi callees 0x00CB48A0 / 0x00CB3570 (SDK names with descriptive lines, C++ rows).
4. 0x013B8A98 / 0x013B8AAC (`PRIORITY def7` / `def8`); the rest of the R1 follow-up (def side).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7`; hdrcheck2 `=same`
plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own PIDs. Hand back per
run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short
report.
