# Agent DEF15 (2026-12-06): the def lane after DEF14

You replace agent DEF14 (its tvb / feG / ormG runs and b1 / b2 new rows landed, `batches/2026-12-06_landing_def14_*`; your worktree HEAD is
the later BEH18 landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF14.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF15`). Workspace
   `$S/w23/agentDEF15` (write only there); worktree `$S/w23/wt_DEF15` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def14_tvb/README.md`** (rulings 1-5) and its AGENT_NOTES.md.
3. **`$S/w23/agentDEF14/`** (NOTES.md, HELD.tsv, gen/) and DEF13's census tools, read-only: copy what you use. Shared coordinator tools:
   `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF14 (R522-7 with rename / port per row; ruling 9; NF532-4 identity by symeq.py with a census of every landed emitter; RN564-2;
R-WFB1-AMBIG; R524-1; one PDB set = proven; R1 = the PDBs' compiler-generated flags; T3-named rows held unless your run is that port, and say
so in NOTES; no made-up name where a PDB name exists; line-based asserts pinned when a header line moves). RESULTS.tsv old / new columns hold
bare symbols only; hand back relabel.tsv when a row's name or class changes. Runs in land_scripted format with EXPECTED_MOVES.tsv; new rows
in batches/ with rows.tsv + payload.json; land_check pre run by you (claim-only FAIL is fine). **Every** grade, compile and land_check call
waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set: DEF14's plus CCreatureAction_StopSneaking.h /
_StartSneaking.h (CSmallVector.h / CThingComponentSet.h now also carry BEH18's `_CONST_ACCESS` / `_GETCOMPONENT` opt-ins, granted with
`landing_beh18_rs15`; keep them). Before editing a header not in this set, check it is not in BRIEF_BEH19.md's set and say which in NOTES. BEH19 runs at the
same time (it holds the CThing-family headers, CClass.h, CClassFactory.h, CThingManager.h, CEnginePrimitivePrepareInfo.h, CTCBattleCharge.h,
CTCAssassinRush.h, CTCPerceiveThing.h).

## Scope, in order (stop when your context runs low; keep tool output short)
1. **`PRIORITY def16`:** 0x00679740 COpinionReactionManagerDef::Transfer as the T3 nf311 binder port (lines 1114-1120 name it), so 0x0067D6B0
   binds one spelling.
2. 0x0062CBB0 (673 B, CCharString temporaries, no EH frame) and 0x0062A180 (1,492 B), new rows.
3. 0x013B8A98 / 0x013B8AAC (`PRIORITY def7` / `def8`): plan the campaign first and hand back the plan if it is more than one run.
4. The rest of the R1 follow-up (def side): every landed def row whose ctor form disagrees with the PDBs' compiler-generated flag.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7`; hdrcheck2 `=same`
plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own PIDs. Hand back per
run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short
report.
