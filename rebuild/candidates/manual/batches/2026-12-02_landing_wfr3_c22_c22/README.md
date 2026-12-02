# wfr3 landing (2026-12-02): closure pool C22, 5 binder rows, 3 naming moves (agree_pdb 33,000)

Hand-back: `pending/2026-12-01_wfr3_handback/C22/` (28 units: 3 ported, 2 header_lane, 23 held; VERDICTS one reason each). Rulings C22-R1 / C22-R2 are in COORDINATOR_RULING.md there.

## Rows

- 0x00899D50 `CGameScriptInterface::ResetPlayerCreatureCombatMultiplier` (u2): the free `__fastcall` stand-in `Sub_ResetExperiencePickUpMultiplier` becomes the PDB member `CTCHeroExperience::ResetExperiencePickUpMultiplier` through engine/CTCHeroExperience.h (target 0x006D8770).
- 0x0089A070 `ChangeHeroMoralityDueToTheft` and 0x0089A0E0 `ChangeHeroMoralityDueToPicklock` (u7, one unit): the row-local CGSI*MoralityStats stand-ins become engine/CTCHeroStats.h (FABLE_RETAIL_CTCHEROSTATS_MORALITY, `SetMorality`, target 0x0057C2E6). Tests edited (mock renamed CTCHeroStats).
- 0x00917AF0 `CAIStateGroup_CleanHouse::InitStateGroup` and 0x00946E10 `CAIStateGroup_WanderAroundShops::InitStateGroup` (u8, one unit): the row-local `CTCIdleScheduler` with a `long` parameter becomes engine/CTCIdleScheduler.h (EIdleStateGroup), binding the PDB `RegisterIdleStateGroup` (target 0x00801920). 0x00946E10 is the second landed emitter the old-spelling census found.

Gates: lander 5 landed; tracker exactly the 3 expected moves; pk 0 NEQ; witness 5 of 5. Purity genuine on all five.

## Moves

split_fixable -> agree_pdb: 0x006D8770, 0x0057C2E6, 0x00801920. agree_pdb is now 33,000. T3 closed: nf302 line 489, nf307 line 960.

## Rulings

- C22-R1: u16 (0x007ED870) stays held: it defines a strong same-TU `GetSubDef` stand-in whose leaf-referenced copy reads NEQ (30 v 182), which R502-2 / RN-W2B-1 bar.
- C22-R2: the laymove sizeof DIFF 44 -> 476 on 0x0089A070 / 0x0089A0E0 is accepted: a truncated row-local view moved onto the full header class, reached through a pointer, every used member SAME_OFFSET (NF531-2).

## Debt and follow-ups

- C22-D1 tests (R-WFB1-TEST); C22-D2 kept row-local models unchanged from HEAD (CThingAICreature, CAIStateGroupBase, the two self classes; 0x00946E10's self class has a retail header branch already).
- 0x00919440 / 0x00919510 still declare the long-form `RegisterIdleStateGroup` in a row-local CTCIdleScheduler (they emit nothing); respell onto engine/CTCIdleScheduler.h.
