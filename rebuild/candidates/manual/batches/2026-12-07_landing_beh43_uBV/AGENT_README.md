# runs/uBV (agent BEH43, 2026-12-07): Balverine pointer-form ctors 0x008CCB80 / 0x008CCD30 and their AI-state callers 0x0094F640 / 0x0094F730 -- READY

Scope 2 of BRIEF_BEH43. Retires all three pointer-form binder lines of the Balverine ctors (incl. landing beh42 uBL ruling 6's split state of 0x008CCC70).

| address | change | grade |
|---|---|---|
| 0x008CCB80 | ctor port + respell `??0CCreatureAction_BalverineCorneredJumpIntoSky@@QAE@PAVCThingCreatureBase@@PAVCThing@@PAVC3DVector@@@Z` -> `??0CCreatureAction_BalverineCorneredJumpIntoSky@@QAE@AAVCThingCreatureBase@@0ABVC3DVector@@@Z` (Ego_r 0x00904100 + FableWin 0x029F6370) on the header's `_VIRTUAL_MODEL` + NEW add-only `_CTOR`; `EndPos((C3DVector*)&end_pos)` (EndPos is `C3DVector*` in Ego_r) | RELOCATION_MATCH PASS strict, first attempt |
| 0x008CCD30 | ctor port + respell `??0CCreatureAction_BalverineBreakOffFromCombatLong@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` -> `..@@QAE@AAVCThingCreatureBase@@0@Z` (Ego_r 0x009042B0 + FableWin 0x029F7D30) on `_VIRTUAL_MODEL` + NEW `_CTOR` | RELOCATION_MATCH PASS strict, first attempt |
| 0x0094F730 | port + respell `?Update@CJumpAtFleeingMethods@@QAEXXZ` (made-up wrapper) -> `?Update@CAIStateGroup_BalverineJumpAtFleeingEnemy@@MAEXXZ` (Ego_r + FableWin; slot 12) on the class header (`FABLE_RETAIL_CAISTATEGROUP_BALVERINEJUMPATFLEEINGENEMY`), the landed BanditKingCharge Update 0x00961790 prelude: `AIAction_CombatPerformActionAndWait(CCreatureAction_X(GetCreature(), *PTarget), false)`, CMainGameComponent::GetConstantFPS / CWorld::GetFrame | RELOCATION_MATCH PASS strict (third attempt: the frame + fps*5 operand order, then HEAD's nested `if / Terminate(); return;` control flow fixes the ebx save) |
| 0x0094F640 | port + respell `?Update@CCorneredMethods@@QAEXXZ` -> `?Update@CAIStateGroup_BalverineCornered@@MAEXXZ` (Ego_r + FableWin; slot 12) on `FABLE_RETAIL_CAISTATEGROUP_BALVERINECORNERED` + CTCVolumeContainmentTracker.h `_UPDATE` (inline `GetCreature().GetTC(&ptc_tracker)`, unchecked as retail; `GetPThingInside()`), LandPos to the JumpIntoSky ctor | RELOCATION_MATCH PASS strict, first attempt |

- Headers (overlay HEADERS/; neither in BRIEF_DEF36.md's set; generated class headers carrying earlier add-only opt-ins): engine/
  CCreatureAction_BalverineCorneredJumpIntoSky.h and engine/CCreatureAction_BalverineBreakOffFromCombatLong.h, a declaration-only `_CTOR` opt-in
  inside the `_VIRTUAL_MODEL` class (the uBL LungeAttack form); the `_VIRTUAL_MODEL` static asserts after it pinned at their old lines
  (`FABLE_STATIC_ASSERT_AT(39/40)`, `(41)`). hdrcheck2 (logs/hdrcheck2.txt): both CHANGED, default and every macro `=same`. Includer proof: 10
  includers, 10 SAME / 0 DIFF / 0 ERR (logs/incproof_*).
- TABLE_CHANGES: 6 deletes, each witnessed by a run row and emitted by no other row (grep of rebuild/src): the three pointer-form ctor lines
  (0x008CCB80, 0x008CCC70, 0x008CCD30) and the made-up wrapper members `PerformActionAndWait@CCorneredMethods`,
  `PerformActionAndWait@CJumpAtFleeingMethods` (0x0097DA40; the callers now use the bound AIAction_CombatPerformActionAndWait) and
  `Terminate@CJumpAtFleeingMethods` (0x008FCF40; now the bound ?Terminate@CAIStateGroupBase@@QAEXXZ). No add.
- Tests: 0x008CCB80's HEAD test modelled header classes under their own names; renamed to model types (nf425), same pass line. 0x008CCD30 /
  0x0094F730 / 0x0094F640: HEAD's registered tests unchanged (0x0094F730's and 0x0094F640's are standalone models that still carry header class
  names, as landed; not touched by this run).
- Gates: strict headers + strict leaf 4/4 RELOCATION_MATCH PASS (logs/vland_s1 ctors, s4 0x0094F730, s5 0x0094F640); pk_all NEQ=0 on all 4;
  vtgate2 GATE2 OK 4/4 (the two 81-slot ctor vtables read every slot OK); relocation symbols (logs/relocs.txt): the two new ctor spellings are
  0x008CCB80 / 0x008CCD30's selves (NOBIND until landed), all others existing lines; wsweep nothing missing; trksim2 (EXPECTED_MOVES.tsv):
  0x008CCB80 / 0x008CCD30 agree_unverified -> agree_pdb, 0x008CCC70 split_fixable -> agree_pdb, 0x0094F640 / 0x0094F730 rtti_identified ->
  agree_pdb; land_check pre (no-claim) PASS; no T3 line names a row; ppcheck n/a.
- HELD.tsv: 0x008CCD70 (BalverineCorneredJumpIntoSky::FinishAction, 685 bytes) not started. It does not call 0x008CCC70: its binder
  `??0CCreatureAction_BalverineLungeAttack@N_008ccc10@@...` is a made-up second spelling for the DropInFromSky (creature, target) ctor 0x008CCC10
  (vftable 0x0128390C), so the LungeAttack pointer line could be deleted here.
- No HAND_TABLE_CHANGES, no DESCRIPTIVE_NAMES, no R522-7 rename (ports), no T3_PULL.
