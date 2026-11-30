# NF545 landing (2026-11-30): fifteen P5a class moves at CF and above, and CTCTavernGame::SetStateAfterTime

The hand-back is in `pending/2026-11-30_nf545_handback/`, including its screen in `screen/`. The rulings are NF545-1, NF545-2 and
NF546-1 in BRIEF_NF_BATCH.md. Batches: `_c1/` (this one) and `../2026-11-30_landing_nf545_c3/`. 16 rows; agree_pdb 32,362 -> 32,378
(16 moves); landed with `land_all.sh`.

## Runs
- **C1 (15 rows): class moves from NF542's screen.** Each row moves its row-local `_Methods` stand-in model onto the class's engine
  header and takes the PDB self:
  - 7 CPlayer mode handlers (0x00633420 .. 0x00633B40), on the `EPlayerMode` enum;
  - CTCPhysicsBase SetAsMoving / ApplyAcceleration;
  - CTCHeroExperience::ForceSpendableExperienceTo;
  - CTCPerceiveThing IsPlayerIgnoreFOVLineOfSight / GetExtendedSightRadius;
  - CTCHeroRangedAttacks SetButtonPressure / ResetProjectileTargetingZoomParameter / IncrementProjectileWeaponMode.
- **0x00744950 lands under NF545-2 (RHP29-1).** Its EQ pick-any GetTimeBasedVisibilityMultiplier copy adds 0 duplicates by symbol: HEAD's
  twin 0x007448F0 already carries that symbol's line. The extra line is DEBT.
- **C3 (1 row): 0x005E9B70 `?SetStateAfterTime@CTCTavernGame@@...`**, under NF531-1 / NF531-2:
  - the 0xD0 row-local view becomes the header's asserted 0xF0 class;
  - it gains the compiler's `/alternatename` line for the GetSubDef<CTavernGameDef> member template. The coordinator checked that line's
    right-hand side from the objects: no table line, self line or `rebuild/src` file has it, and no "drectve unit" T3 line names it.

## Not landed
- **0x00581DDB (F543-4), held:** its respell makes a NEQ pick-any copy and a new link duplicate. See HOLDS.
- **0x009BA170 (F543-5), held this round (NF545-1):** the elimination test passes, so the row goes to NF547 as a full-gate self change.

## Before landing
- **Marker:** written by hand first.
- **orig/ names:** the hand-back named its `orig/` files by source basename. The landing copy renamed them to `<addr>.cpp`, the name
  land_check's stale stage reads; content is unchanged. The first `land_all.sh` run stopped at pre C3 on this and landed nothing.
- **T3:** none.
- **pk evidence:** no `leaf=y` NEQ.

## Checks
- **land_all.sh:** pre OK on both runs (stale: orig equal to HEAD, payload fresh); land 1 + 15, 0 held; multi-target 21 -> 21.
- **Tracker:** against NF544's post rec dump; exactly the 16 expected moves, giving agree_pdb 32,378.
- **pk:** 0 leaf-referenced NEQ and 0 reach-only NEQ.
- **Re-witness:** 0 missing pairs; controls 1 of 1 for each run.
