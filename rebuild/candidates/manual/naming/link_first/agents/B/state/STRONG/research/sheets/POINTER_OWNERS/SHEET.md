# POINTER_OWNERS: AddTrigger and AddRelative: the two CRetailVector<CListItem*> rows

## Names
- 007f7810 ?AddTrigger@CTCActivationReceptorBase@@QAEXAAVCTCActivationTrigger@@@Z. Ego_r.pdb and FableWin.pdb. Retail stores [arg+4] (CTCBase::ParentThing of the trigger) in the vector at +10h (Ego_r: Triggers, vector<CThing*>), next to RemoveTrigger 007f7750; caller 0077b1c0 passes `this`, a CTCActivationTrigger.
- 00778b30 ?AddRelative@CTCFamilyMember@@QAEXABVCThing@@@Z. Ego_r.pdb and FableWin.pdb; vector at +0Ch (Ego_r: FamilyMembers, vector<const CThing*>); caller 00832260 binds it.

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 007f7810 (draft, NOT compiled: /opt/fable_lane/sr/sheets/POINTER_OWNERS/src/007f7810.cpp): real class and vector; the invented InsertGrow body goes and 00436ac0 is called by its own name.
- 0077b1c0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/POINTER_OWNERS/src/0077b1c0.cpp): tokens: RegisterTrigger(pointer) -> AddTrigger(reference).
- 00778b30 (draft, NOT compiled: /opt/fable_lane/sr/sheets/POINTER_OWNERS/src/00778b30.cpp): SR10 recipe (matched) moved to the real class of engine/CTCFamilyMember.h; 0049c370 is called by its own name.

## Settled: do not decide again
- Decided (coordinator, 2026-12-22): 007f7810 rejoins as CTCActivationReceptorBase::AddTrigger with vector<CThing*> (both PDBs and the member type). The older THINGVEC line of BUILD_NOTES no longer applies to this row.
- The two rows call different overflows (00436ac0, 0049c370) under one made-up name; the pick-any body of 00778b30 is what the link takes for 007f7810.

## Read or inferred
- SR10 compiled the push_back form of 00778b30 on a stand-in class: match, no debt. All drafts here are NOT compiled.
- CTCBase must be complete in engine/CTCBase.h with GetParentThing; if that accessor needs another opt-in, use trigger.ParentThing.

STATUS: READY TO TRY (three drafts, one new declaration-only opt-in). Claimed: 00778b30; claim 007f7810 and 0077b1c0.
