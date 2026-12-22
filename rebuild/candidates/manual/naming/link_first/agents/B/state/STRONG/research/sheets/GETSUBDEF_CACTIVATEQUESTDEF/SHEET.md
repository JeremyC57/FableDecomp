# GETSUBDEF_CACTIVATEQUESTDEF (home 007b5680)

## Names
- 007b5680 CDefClassBase::GetSubDef<CActivateQuestDef>, already right, pick-any: Ego_r.pdb and FableWin.pdb, literal "CActivateQuestDef" (read). No edit.

## Rows to edit
- 007ef600 CTCActionUseActivateQuest::OnActionUse: recipe; its own GetSubDef copy goes. Self unchanged.
- 007b57c0: right name, IDENTICAL pick-any copy. Nothing. It is held by A (A_INFLIGHT): do not touch.

## Settled, do not decide again
- Recipe RELOCATION_MATCH in the wave 2 screen, all opt-ins at HEAD. No other landed row binds or defines the name.

## Follow-up, not needed here
- 00629060 has the invented self ??1CAggregate_00629060@@QAE@XZ; it is ??1CCreatureAction_ActivateQuest@@UAE@XZ (FableWin.pdb; 007b57c0 binds that name). The recipe of 007ef600 emits a pick-any copy of that destructor: run comdat_cmp against the landed 00629060 with --sym-b; because the self differs, step 6b cannot see the pair.

STATUS: READY
