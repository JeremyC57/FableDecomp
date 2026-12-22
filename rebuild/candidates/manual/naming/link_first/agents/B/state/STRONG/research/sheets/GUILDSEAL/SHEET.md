# GUILDSEAL

## Name
- 0049c9b0 CWorld::SetGuildSealRecallPos(const C3DVector&): Ego_r 004a6700 + FableWin 01b4ef90; the landed owner 004a3740 calls it by this name. The landed self ?CTCCoopSpirit_ApplyMovementVector@@... is wrong (no self_symbols line exists).

## Rows to edit: two kits, in this order
1. FIRST KIT (a declaration kit): 004a3740 CWorld::UpdateRegionLoad, drafts/004a3740.edit.txt. It removes the row's strong copy of CWorld::GetFrame (home 0049d870, landed, strong). Without this, 0049c9b0 as a thin row would add a third strong GetFrame ("Parents first").
2. SECOND KIT, after the first has LANDED: 0049c9b0 becomes a thin row: drafts/0049c9b0.cpp (Option S). 004a3740 is not edited then; regrade it.

## Settled: do not decide again
- Do not make SetGuildSealRecallPos declaration-only in 004a3740: SR12 tried it (DECL_REST_DIFF), because retail expands one call and makes the other. Both setters stay in the unit.
- 0049c9d0 SetGuildSealRecallAngleXY has no landed row. A thin row of the same unit would be a new row; it is optional and not part of these kits.
- No binding line changes: no landed row binds the old self.
- Alternative for kit 1 if the draft changes the leaf: give engine/CWorld.h an opt-in GetFrame body and make 0049d870 pick-any. That is a header kit; ask main first.

## Read or inferred
- Read: both sources, engine/CWorld.h lines 215, 572, 680, SR12's trial results, PDB lists. Inferred: that writing `FrameStarted3DRendering = Frame;` gives the same code as the expanded GetFrame.

STATUS: READY TO TRY (compile the 004a3740 edit; then the thin row WAITS for that kit to land)
