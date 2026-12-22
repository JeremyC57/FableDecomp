# summoner (home 008cbff0)

## Names
- 008cbff0 CDefClassBase::GetSubDef<CSummonerDef>, already right, pick-any: Ego_r.pdb and FableWin.pdb, literal "CSummonerDef" (read). No edit.

## Rows to edit
- 008cb940 CCreatureAction_SummonerDead::Initialise: recipe; its own GetSubDef copy goes. Self unchanged. Also gets right names for 00669580 GetSubDef<CSpecialEffectsDef>, 00692950 CCreatureActionBase::PeekWorld, 0080c460 CTCDExplosion::Create.
- 008cb250: right name, IDENTICAL copy. 0096f6f0, 0096f730: right name, no copy. Nothing.

## Settled, do not decide again
- Recipe RELOCATION_MATCH in the wave 2 screen, all opt-ins at HEAD.
- The stand-in spellings of 00669580 (15 other rows) and 0080c460 (008cb500) stay in reloc_bindings.tsv: other rows still use them. Only the 008cbff0 and 00692950 lines go.
- 008e5190 references 008cb940 by its present name: nothing.

## To check before the build
- ??1 and Release of CDefPointer<CSummonerDef const> (008cbf90, 008cbf60), HasTC 004118c0: new unreferenced pick-any copies; the homes are pick-any in the source (inferred equal). comdat_cmp.

STATUS: READY
