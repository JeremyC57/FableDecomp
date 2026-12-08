# BEH65 run uMR (land_scripted): 0x0091E4B0 CAIStateGroup_MinionLeaveRegion::Update onto the class's polymorphic model (unblocks nMR 0x00900D9E)
| row | old self (made-up) | new self (PDB) | sets |
|---|---|---|---|
| 0x0091E4B0 | ?Update@CAIStateGroup_MinionLeaveRegion_Adapter@@QAEXXZ (row-local non-polymorphic base + flat layout, multiple inheritance) | ?Update@CAIStateGroup_MinionLeaveRegion@@MAEXXZ (slot 12 of 0x0128A380) | Ego_r 0x00941DE0 + FableWin 0x02C149D0 |
- Port: FABLE_RETAIL_CAISTATEGROUP_MINIONLEAVEREGION_VIRTUAL_MODEL over the polymorphic CAIStateGroupBase (MEMBERS / MEALACTIONS / GOTOBED_WORLD); the base
  members (AIAction_MoveToPos, AIAction_DoNothing, GetPWorldSeed, Terminate) called directly; a row-local view derived from the real class for Brain() /
  ExitPosition() / GetNodes() (no symbol, no forceinline); engine/CThing.h (SetInLimbo, GetPos, GetPhysicsTC), engine/CTCPhysicsBase.h, engine/CThingAICreature.h
  (the brain's Creature). Byte-EQ 273 (BEH59's port draft kept a one-register DIFF; this one does not, also without any forceinline).
- Name fix inside the body: the last call is the physics component's slot 31 = CTCPhysicsBase::ResetPosition (Ego_r + FableWin; CTCPhysicsStandard vftable
  0x01265F84 slot 30 SetPosition 0x006B0C10, slot 31 ResetPosition 0x006B01D0; retail `call [ebp+7Ch]`). HEAD's stand-in called it SetPosition (virtual: no
  relocation changes).
- Kept from HEAD (same relocation spellings, no table change): the ThingVector / CThingFilter_IsRegionNode / CThingSearchToolsMethods::GetAllRegionNodes views,
  the brain slot-2 view and GFROR13.
- TABLE_CHANGES (1 replace): ?AIAction_DoNothing@CAIStateGroup_MinionLeaveRegion_Adapter@@QAEJXZ -> the PDB ?AIAction_DoNothing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ
  at 0x0097E200 (already bound there by two other witnesses; the made-up spelling had only this witness).
- T3 (R47-2 / R58-2, the BEH59 rS4 precedent for 0x0091E480): nf319 asks for exactly this self port onto a non-flat model: retired by exact content (T3_PULL.tsv).
  nf322 (KEEP_ALIAS body port of the 7-member Adapter alias) and nF325 (its carry-over) are pulled for pre / land and restored unchanged (T3_SETASIDE.tsv).
- No catalog relabel (the catalog already says CAIStateGroup_MinionLeaveRegion::Update); no descriptive_names line; no header edited.
- DEBT.tsv: ExitPosition() reads the header's three ExitPoint floats as a C3DVector (Ego_r: C3DVector ExitPoint +0x14).
## Gates
- vland --recheck-landed strict headers + strict leaf (logs/vland_s1.log): RELOCATION_MATCH + PASS. One WARN: RELOC_NAME
  ?GetAllRegionNodes@CThingSearchToolsMethods@@...@Z -> 0x0091E660, catalog label 'CThingSearchTools::GetAllThings' (HEAD's binding line, unchanged; R522_7.tsv).
  HEAD's source grades LEAF_MISMATCH (strict leaf) and HEADER_POLICY (strict headers: local CAIStateGroupBase / CAIStateGroup_MinionLeaveRegion / CThing), so the
  WARN is not reached at HEAD (logs/vland_head*.log). This run raises no SHARED_HEADER_AVAILABLE.
- pk_all (main HEAD bindings / post tables): EQ 0 / NEQ 0 / NOADDR 7 both sides. No vftable in the object.
- Tracker (trksim2; with nMR and its derived lines): exactly 1 move, 0x0091E4B0 rtti_identified -> agree_pdb.
- Witness (with nMR, work/uMRn): 2 / 2 RELOCATION_MATCH, 0 rows miss a pair; control 2 / 2.
- land_check pre (no-claim copy, T3PORT = the three T3 lines): PASS (logs/REPORT_pre_noclaim.md).
- Test: a standalone behaviour copy (HEAD's test embedded the old Adapter candidate and stubs; replaced). It covers 2 scenarios (failed walk; full
  relocation with 2 idle waits) where HEAD's covered 8 (moveResult / idle-count combinations).
