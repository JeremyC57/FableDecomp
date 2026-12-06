# Agent BEH2 (2026-12-06): continue agent BEH's queue

You replace agent BEH, which ran out of context after six rounds (313 of its rows landed). Read, in order:
1. `BRIEF_COMMON.md` and `BRIEF_BEH.md` (this folder). `<YOU>` = `BEH2`; your workspace is `$S/w23/agentBEH2` (write only there),
   your worktree `$S/w23/wt_BEH2` (FABLE_ROOT, read-only; HEAD 27633fdab9, its manifest carries the unlanded pool + tier-1 + tier-1b rows).
2. BEH's notes and tools, read-only: `$S/w23/agentBEH/NOTES.md` (all six round sections: recipe, the RELOCSYM / ppcheck checks,
   header debt, the respell-unit and run method, SCRIPT_ALLOC_FORM) and `$S/w23/agentBEH/tools/` (copy what you use into your
   workspace; do not edit BEH's files). BEH's draft for the CModeBase owner port is `$S/w23/agentBEH/port/src/0073eac0.cpp`.
3. The landed records of BEH's work: `rebuild/candidates/manual/batches/2026-12-06_landing_beh*` (READMEs: coordinator rulings, the
   land_check gate results and the two known gate artefacts: rename-gate `?A0x` hash, pk equal-length EQ_AMBIG).
4. `rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (hand-back shape for land_scripted runs).

## Standing rulings
- Per-class `_ALLOC_DECLS` opt-in at the class end after an explicit `public:` is the house form; forward declarations inside an opt-in
  are fine; every header edit add-only, hdrcheck2 `=same` for every pre-existing macro.
- Every new row: strict headers + strict leaf, the relocation-symbol check (each external symbol is a PDB spelling AND equals the
  `// Leaf:` / defined symbol of the landed row at that address: RELOCATION_MATCH does not check this), ppcheck (ctor declared once).
- Respells of landed rows go in land_scripted run dirs; run `land_check.py pre <run> --claim BEH --work $A/lc/<run>` from the repo
  root yourself (read-only; wait while `$S/LANDING_IN_PROGRESS` exists). T3_PORT_QUEUE lines are closed by doing what they ask.
- R1 (declared vs compiler-generated default ctors) is open with the owner: hold the `inline` CAIStateGroup Allocs and the 7 CThing
  Allocs; mark any opt-in that declares a compiler-generated ctor with `// R1: compiler-generated in Ego_r + FableWin`.
- Held, do not touch: u3 0x00848730 + 0x0073FCE0 + 0x00742710 (RN-W2B-1); 0x00740340 + 0x00742850 (T3 nf455 b2h).
- Never run git (not even read-only); never write under the repo or a worktree; kill only your own PIDs.

## Scope, in order (stop after items 1-3; item 4 if budget remains)
1. The 6 tier-1 rows BEH did not reach: 0x004118C0 CThing::HasTC, 0x005FA7F0 CThingCreatureBase::IsDemonDoor, 0x00982DD0
   HeroImitationPlayIsRunnable, 0x00982DF0 HideUpdate, 0x00984B00 CommentAtHeroIsRunnable, 0x00EEF510
   NScript::CTestQuestCard1Script::WaitForBoasts (FableWin-only name: one PDB, used as proven). BEH's NOTES round six describes each body.
2. The 15 no-header `tailjmp` CAIStateGroup Allocs (POOL_BEH.tsv: shape tailjmp, no header): class declared in the row on the shared
   base header (DEF's no-header form), size asserted against the retail push.
3. The 8 hold-out ctor units (JackOfBladesFlash, SitFloor, Drained, DragonFlying, IceTrollGroundSmashIcicleAssault, CarryingPlateStand,
   Intangible, HoverNormal): one land_scripted run (ctor respell to `??0CModeX@NCreatureMode@@QAE@AAVCThing@@@Z` + their binders),
   their Alloc rows in a batch payload; land_check pre run by you.
4. The CModeBase port (0x0073EAC0 + its 15 binders onto engine/CTCCreatureModeManager.h, T3 nf298) as its own run.

Hand back per batch (`$A/batches/bN/`: rows.tsv, payload.json, vland.log, VERDICTS.tsv, HEADERS_TOUCHED.txt) and per run
(`$A/runs/<name>/`), with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv. End with a short report.
