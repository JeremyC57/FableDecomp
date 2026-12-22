# targeting (home 007ea960)

## Names
- 007ea960 CDefClassBase::GetSubDef<CTargetingDef>, already right, pick-any: Ego_r.pdb 007E4880 and FableWin.pdb 024D7190, literal "CTargetingDef" (read). No edit.
- 008039a0 new self CTCTargetingPlayer::IsTargetedThingInRange(unsigned long) const, virtual: both PDBs, slot 38 and engine/CTCTargetingBase.h (read). Catalog, manifest and label "IsTargetedThingOfTypeInRange" go.
- 007f59c0 new self CTCTargetingBase::OnInitialActivate, virtual: both PDBs, and it is the base call of 007f98e0 and 008026a0 (read).

## Rows to edit
- 007f98e0: recipe. Own GetSubDef copy goes; it now calls the base function as UAE, so 007f59c0 must be in the same kit.
- 008039a0: recipe. New self; own copy goes; 008028d0 as engine/NPlayerTargeting.h spells it (as landed 00802d10).
- 007f59c0: recipes_draft/007f59c0.cpp (NEVER COMPILED). Row-local model replaced by the shared headers with the opt-ins of 007f98e0. Retail is 44 bytes: copies the def pointer at CThing+0x70 into a local (AddRef / Release), calls GetSubDef with &PTargetingDef (+0x30).
- 008026a0: recipes_draft/008026a0.cpp (NEVER COMPILED). Only the local base class name changes (CTCTargetingAI -> CTCTargetingBase, function virtual) so that the call has the right name; no layout change.
- 007ea510 right, no copy. 00802b60, 00802d10 right, IDENTICAL copies. Nothing.

## Settled, do not decide again
- 007f59c0 and 008026a0 have no open claim: claim them with the kit.
- 008028d0 is file-static in an anonymous namespace in both PDBs. Its callers can only link when they share its unit: a later Option S kit (008028d0 00802b60 00802d10 008039a0). Do not try it here.
- If 007f59c0 does not match from the shared headers in a few tries: keep its present body and only respell class and callee (CTCTargetingBase, virtual; bodiless `template <class T1> bool GetSubDef(CDefPointer<T1 const>*) const`, as landed 007ea510 does). The bytes cannot change then.
- 007f59c0, 007f98e0 and 008026a0 only land together.

STATUS: READY TO TRY (007f59c0 and 008026a0 must be compiled; 007f98e0 and 008039a0 are RELOCATION_MATCH in the wave 2 screen)
