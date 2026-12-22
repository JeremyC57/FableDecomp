# GETSUBDEF_CCHESTDEF (both SR8 groups of home 0074f7d0: one kit)

## Names
- 0074f7d0 CDefClassBase::GetSubDef<CChestDef>, name already right, home pick-any: Ego_r.pdb and FableWin.pdb, literal "CChestDef" in the body (read). No edit.

## Rows to edit
- 00750050 CTCChest::GetNumberOfKeysToUnlock: its own GetSubDef copy goes, shared template instead.
- 00750540 CTCChest::Open: same.
- 0074ee90, 00750110: right name, IDENTICAL pick-any copies. 00750240: right name, no copy. Nothing.

## Settled, do not decide again
- Both recipes RELOCATION_MATCH in the wave 2 screen, selves unchanged, all opt-ins at HEAD.
- 00750540 keeps binding 007504e0 as ?SetPushableByHero@CTCChest@@QAEX_N@Z, as at HEAD. The home's self is the invented ?SetInterface9Flag@CThingOwner_007504e0@@QAEX_N@Z. Leave it: separate follow-up (port 007504e0 to engine/CTCChest.h under CTCCHEST_MEMBERS, whose address comment 0x007502A0 is wrong; the name needs a descriptive_names line).

## To check before the build
- 00750050 newly emits an unreferenced pick-any ??BCDefString. Its home 00415dd0 is a thin row over 00415d90 and takes the body from the same class header (read), so it should be pick-any and equal: comdat_cmp once.
- ??1 and Release of CDefPointer<CChestDef const> (0074f480, 0074f250) and the other new copies in compare.tsv: homes are pick-any in the source; comdat_cmp.

STATUS: READY
