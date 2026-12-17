# PLAN5 kit P4A_E3_3: five RTTI vftable members declared behind header opt-ins, two forwarders and their private targets, 8 tracker moves

PLAN5 agent A, round 20 (2026-12-17). E3 (rtti_emit_member) rows whose class header lacked the member, plus two tail-jump forwarders.
Header claims granted by the coordinator this round on these conditions: guarded, add-only, off by default; 4b shows only kit rows;
F1-H1 for virtual declarations.
- New opt-ins (declarations only, no layout change):
  - engine/CCreatureAction_RiseUp.h FABLE_RETAIL_CCREATUREACTION_RISEUP_RTTI_DECLS2: IsOverrideableByActionOfSamePriority, PerformAction.
  - engine/CCreatureAction_UndeadIdleUnderground.h FABLE_RETAIL_CCREATUREACTION_UNDEADIDLEUNDERGROUND_RTTI_DECLS2: GetAnimationTransitionInTime.
  - engine/CCombatAction_GenericResponseToDrain.h FABLE_RETAIL_CCOMBATACTION_GENERICRESPONSETODRAIN_RTTI_DECLS: IsAbleToBeAttacked.
  - engine/CCombatAction_WillForcePushInto.h FABLE_RETAIL_CCOMBATACTION_WILLFORCEPUSHINTO_ISTOFACETARGET: IsToFaceTarget.
- F1-H1: each declaration is a virtual override of a slot the base chain already declares in the branch the rows compile
  (engine/CCreatureActionBase.h retail branch: PerformAction, GetAnimationTransitionInTime, IsOverrideableByActionOfSamePriority,
  IsAbleToBeAttacked; engine/CCombatActionBase.h MELEE_OWN_VIRTUALS: IsToFaceTarget). The retail RTTI vftable of each class holds the
  row's address at that slot (E3 records), so there is no new slot. The opt-ins are new and off by default, so no landed vftable emitter
  compiles them (vtgate2 and 4b in the gate log).
- 0x009FF580 CGraphicDataBank::NotifyBankOpened is `jmp InitFrames` on engine/CGraphicDataBank.h (PASS22 branch, which already declares
  both). InitFrames is private in both PDBs, so 0x009FF440's self is respelled QAE -> AAE (C7 record, CGraphicDataBank unit; 0x009FF580
  is its only binder).
- 0x008B76A0 CCreatureAction_RiseUp::PerformAction is `jmp RemoveUndergroundMode` (the existing PASS33 opt-in; table pair already present).

- **Queue subject:** `land: P4A_E3_3, five vftable members and two forwarders take their PDB names, four header opt-ins, 8 tracker moves (PLAN5 kit P4A_E3_3)`
- **Body:** `Rows 0x0074DB90 / 0x008B76A0 (CCreatureAction_RiseUp::IsOverrideableByActionOfSamePriority / PerformAction), 0x0074DD70 (CCreatureAction_UndeadIdleUnderground::GetAnimationTransitionInTime), 0x0066A6D0 (CCombatAction_GenericResponseToDrain::IsAbleToBeAttacked) and 0x008C3910 (CCombatAction_WillForcePushInto::IsToFaceTarget) define their members on the engine headers through new guarded, off-by-default declaration opt-ins (overrides of slots the base chain declares; no new slot). 0x009FF580 (CGraphicDataBank::NotifyBankOpened) tail-jumps to the private CGraphicDataBank::InitFrames, whose row 0x009FF440 takes the PDB spelling ?InitFrames@CGraphicDataBank@@AAEXXZ. The two ForwardTarget stand-in table lines are deleted. Every leaf byte- and relocation-equal under the map (LEAFEQ).`

Gated on a78406c6c9; the last line of `logs/land_check.log` is `KIT_P4A_E3_3_GATES_PASS` (run g4). 4b: 25 includers via 4 headers, 5 differ
(kit rows only). Step 8: moves 8 expected 8.

## Gate history
- g1: 3b census, text hit in 0x009FF440's self-contained host test (keeps its public copy; RESIDUAL_OK).
- g2: 4b, the GenericResponseToDrain opt-in shifted the line of its `FABLE_STATIC_ASSERT` (a __LINE__ typedef name) in three landed
  includers; now `FABLE_STATIC_ASSERT_AT(9, ...)`, pinned to its old line, so their text is unchanged.
- g3: step 8 found an extra move, 0x008B7640 (B3 alias, RiseUp unit, mine), added to EXPECTED_MOVES.
- g4: PASS.

## Tracker moves (EXPECTED_MOVES.tsv)
0x0074DB90, 0x008B76A0, 0x0074DD70, 0x0066A6D0, 0x008C3910, 0x009FF580 rtti_identified -> agree_pdb; 0x009FF440 split_unknown -> agree_pdb; 0x008B7640 split_fixable -> agree_pdb (B3 binder alias, RiseUp unit: its ForwardTarget alias line leaves the table).

## Repo files outside FILES.tsv
None.

## LEFT
- 0x008EC210 CCreatureAction_UndeadIdleUnderground::FinishAction: the forwarder's target is unnamed in the source (bare `ForwardTarget`).
- 0x00900216 (target 0x0094B730 is a stand-in), 0x00A39DC0 (target 0x00A39CC0's self clashes with the member's own name), 0x00A17590
  (needs CNavigatorManager : CClassFactory in the header), 0x008B6520 (ProjectileCrouch: default header branch is not polymorphic).
- 0x009FF8B0 NotifyBankSize: StateBlock (+0x1E0) is opaque in the header.
