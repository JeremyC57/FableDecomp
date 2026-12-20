# LF11_CPRESET_5: Two CCountedPointer Resets become explicit instantiations of the shared header under their FableWin names, and two size-TU callers call the Reset home instead of defining a differing copy

LF11 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF11_CPRESET_5.tsv`, `logs/edits.patch`). Built at d4d506aeea. Gated at d4d506aeea: `KIT_LF11_CPRESET_5_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00403E40 `?Reset@?$CCountedPointer@VCDataBank@NGameText@@@@QAEXPAVCDataBank@NGameText@@@Z` (was `?Reset@CCountedPointer_CIPhysicsFacesSegmentBase_const@@QAEXPAX@Z`), 0x008AB230 `?Reset@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXPAVCScriptGameResourceObjectScriptedThingBase@@@Z` (was `?Reset@CCountedPointer_008aa7e0@@QAEXPAX@Z`).

**Headers.** None changed. 0x00403E40 / 0x008AB230 define the existing opt-ins FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY and FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA before engine/CCountedPointer.h. The R4b callers 0x00416832 / 0x0042E98F define the existing FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY before their include.

**Lead** (LF6 hand-back; LF6_CPRESET_4 left both Resets). Each self was a local count-block class view with a made-up name: CCountedPointer_CIPhysicsFacesSegmentBase_const::Reset and CCountedPointer_008aa7e0::Reset. Their callers bind the FableWin spellings, which no row defined (group 2/3).
**What blocked LF6.** An explicit instantiation of the header's Reset emits a pick-any copy of ReleaseData. With the default body that copy is NEQ to the ReleaseData homes 0x00403750 / 0x007E70E0, which are themselves RELOCATION_MATCH: they are built under FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA, the release with Data zeroed before Info. So the debt was in the Reset rows' opt-ins, not in the homes. With the same opt-in the copies read EQ (53 bytes, as the homes), and the Reset leaves stay RELOCATION_MATCH (103 bytes, the HEAD grade).
**Ruling R4b** (EXTRA_RULES, 2026-12-19 night, with the 2026-12-20 amendment): a declaration edit in the caller rows, not rule 3.
**Caller edits** (caller: spelling -> home; caller copy size v retail home size):
  - 0x00416832 CMainGameComponent::InitialiseText: ?Reset@?$CCountedPointer@VCDataBank@NGameText@@@@QAEXPAVCDataBank@NGameText@@@Z -> 0x00403E40; 62 v 103 bytes.
  - 0x0042E98F CNewFrontendGameComponent::Init2: the same spelling -> 0x00403E40; 62 v 103 bytes.
**Cause of 62 v 103.** Both callers are size TUs (`#pragma optimize("s", on)` / `("y", off)`), so their copy of the in-class Reset got the size body, with its ReleaseData called rather than expanded. Retail calls the home 0x00403E40 from both (their census references), so the copies were never retail's.
**R4b checks per caller.** Census reference target = home. The leaf stays RELOCATION_MATCH, the same as HEAD. In the object diff, only the copy and the pick-any helpers that nothing but the copy referenced leave.
**Helpers that leave with the copies** (each selection 2 at HEAD, referenced only by the departed Reset copy):
  - 0x00416832 and 0x0042E98F alike: ?ReleaseData@?$CCountedPointer@VCDataBank@NGameText@@@@QAEXXZ (44 bytes, size body; home 0x00403750); ?DeleteData@?$CCountedPointer@VCDataBank@NGameText@@@@SIXPAX@Z (11 bytes; home 0x00403650); ??0CCPPointerInfo@@QAE@KP6IXPAX@Z0@Z (26 bytes; no retail address).
  Each spelling still resolves to its landed row.
**Copies that stay.** 0x00402510's copy of the CDataBank Reset and 0x008AB960's copy of the CScriptGameResourceObjectScriptedThingBase Reset are comdat_cmp IDENTICAL to the new homes, as is 0x00402510's ReleaseData copy. Both rows already define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA.
**Tests.** The rows keep their HEAD tests.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 2, NOADDR 4); step 6b 4 row objects, 0 clashes, 0 HEAD debt, 2 new selves, 2 objects outside the kit define them, 2 of those copies identical; step 7d LEAFEQ PASS on 0x00403E40, 0x00416832, 0x0042E98F, 0x008AB230; step 7b owner link 0 LNK2005 gained; step 8 moves 2 expected 2.

**Link items cleared (2).** group 2/3: the FableWin Reset spellings that 0x00402510, 0x00416832, 0x0042E98F and 0x008AB960 bind are now defined by their retail rows 0x00403E40 / 0x008AB230, and the two made-up class-view selves leave. The size-TU callers' differing Reset / ReleaseData copies leave the link (R4b).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00403e40 split_fixable -> agree_pdb; 008ab230 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Two CCountedPointer Resets become explicit instantiations of the shared header under their FableWin names, and two size-TU callers call the Reset home instead of defining a differing copy, 2 rows, 2 tracker moves (LF11 kit LF11_CPRESET_5)`
- Body: `Link-first (LF6 hand-back): CCountedPointer<NGameText::CDataBank>::Reset 0x00403E40 and CCountedPointer<CScriptGameResourceObjectScriptedThingBase>::Reset 0x008AB230 were local class views with made-up names while four callers bind their FableWin spellings. They become explicit instantiations of the shared header with the ReleaseData body their homes use, and the two size-TU callers call the home (R4b). Built at d4d506aeea: 2 moves expected (split_fixable -> agree_pdb).`
