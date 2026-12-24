# C_TABFN_1: 30 functions of class tables get their PDB names, and one caller

Account C kit (builder CB3), from account A's list `name_risk/research/editors/ROWS_TABLES_B.tsv` (ED3), and A's drafts in `name_risk/research/RS2`. 31 rows. No shared header and no compiler flag changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`) at 3971325bed, gated at 803927ed01.

## 1. What changes, and why

**Problem.** Each of these functions is landed and stands in a slot of a class table of Fable.exe, but under a name that no PDB has: a class named after an address, a placeholder such as `vfunc_92`, a method that is not virtual, a wrong parameter, or
the name of a derived class. The class tables that other rows emit already use the PDB names (or will, once their kits land). A link then finds no function for the slot.

**Change.** Each function takes the name that the PDBs give to the slot. Bytes and called functions stay.

**Rows on the class's shared header (19)**

| Row | Name at HEAD | Name now | PDB | Header |
|---|---|---|---|---|
| 0x0052E830 | `?ProcessEvent@C0052e830@@QAEXH@Z` | `?ProcessEvent@CComponent@NUISystem@@UAEXW4EEvent@2@@Z` | Ego_r, FableWin | `NUISystem_CComponent.h` |
| 0x0055A5B0 | `?OnHovered@CScrollBar@NUISystem@@UAEXXZ` | `?OnHovered@CDraggable@NUISystem@@MAEXXZ` | Ego_r, FableWin | `NUISystem_CScrollBar.h` |
| 0x00543A80 | `?vfunc_92@CClass_00543a80@@UAEXXZ` | `?MakeUnavailable@CIconText@NUISystem@@UAEXXZ` | Ego_r, FableWin | `NUISystem_CIconText.h` |
| 0x004DDA7F | `?GetInterfaceType@CTCTargetingAI@@UBE?AW4ETCInterfaceType@@XZ` | `?GetInterfaceType@CTCTargetingBase@@UBE?AW4ETCInterfaceType@@XZ` | Ego_r, FableWin | `CTCTargetingBase.h` |
| 0x00550BE0 | `?SetOrientation@CMesh@NUISystem@@QAEXAAVCRightHandedSet@@@Z` | `?SetOrientation@CMesh@NUISystem@@UAEXAAVCRightHandedSet@@@Z` | Ego_r, FableWin | `NUISystem_CMesh.h` |
| 0x00641480 | `?ApplyDefActiveState@CTCLight@@QAEXXZ` | `?OnInitialActivate@CTCLight@@UAEXXZ` | Ego_r, FableWin | `CTCLight.h` |
| 0x004D5472 | `?GetInterfaceType@CTCShotDefinitionThrow@NThingShot@@UBE?AW4ETCInterfaceType@@XZ` | `?GetInterfaceType@CTCShotDefinitionBase@NThingShot@@UBE?AW4ETCInterfaceType@@XZ` | Ego_r, FableWin | `NThingShot_CTCShotDefinitionBase.h` |
| 0x004D5476 | `?GetStatToModifyOnHit@CTCShotDefinitionThrow@NThingShot@@UAE_NAAW4EHeroExperienceStatCategory@@@Z` | `?GetStatToModifyOnHit@CTCShotDefinitionBase@NThingShot@@UAE_NAAW4EHeroExperienceStatCategory@@@Z` | Ego_r, FableWin | `NThingShot_CTCShotDefinitionBase.h` |
| 0x004D5482 | `?UpdateMovement@CTCShotDefinitionBase@@QAEXXZ` | `?UpdateMovement@CTCShotDefinitionBase@NThingShot@@MAEXXZ` | FableWin | `NThingShot_CTCShotDefinitionBase.h` |
| 0x004D5518 | `?OnSubShotTrigger@CTCShotDefinitionBase@@QAEXXZ` | `?OnSubShotTrigger@CTCShotDefinitionBase@NThingShot@@MAEXXZ` | FableWin | `NThingShot_CTCShotDefinitionBase.h` |
| 0x004DEBFF | `?GetPBestCreatureForInteractionTypeWithinRangeLimit@CTCTargetingSpirit_Calls@@QAEJJJJ@Z` | `?GetPBestCreatureForInteractionTypeWithinRangeLimit@CTCTargetingBase@@UBEPAVCThingCreatureBase@@W4ECreatureInteractionType@@MM@Z` | Ego_r, FableWin | `CTCTargetingBase.h` |
| 0x005E9AA0 | `?EndRound@C005e9aa0@@QAEXXZ` | `?EndRound@CTCTavernGame@@UAEXXZ` | Ego_r, FableWin | `CTCTavernGame.h` |
| 0x006AF740 | `?UpdateOldPosition@CTCPhysicsBase@@UAEXXZ` | `?UpdateOldPos@CTCPhysicsBase@@MAEXXZ` | Ego_r, FableWin | `CTCPhysicsBase.h` |
| 0x006B1070 | `?ResetRHSet@CTCPhysicsBase@@QAEXH@Z` | `?ResetRHSet@CTCPhysicsBase@@UAEXABVCRightHandedSet@@@Z` | FableWin | `CTCPhysicsBase.h` |
| 0x006B1080 | `?SetPositionToNavigateTo@CTCPhysicsBase@@QAEXH@Z` | `?SetPositionToNavigateTo@CTCPhysicsBase@@UAEXABVC3DVector@@@Z` | FableWin | `CTCPhysicsBase.h` |
| 0x006B13C0 | `?UpdateOldRHSet@CTCPhysicsBase@@QAEXXZ` | `?UpdateOldRHSet@CTCPhysicsBase@@MAEXXZ` | FableWin | `CTCPhysicsBase.h` |
| 0x007720C0 | `?Clear@CTCShop@@QAEXXZ` | `?OnCreate@CTCShop@@UAEXXZ` | Ego_r, FableWin | `CTCShop.h` |
| 0x007BEE10 | `?GetShotDamage@CTCShotDefinitionThrow@NThingShot@@QAEMXZ` | `?GetShotDamage@CTCShotDefinitionBase@NThingShot@@UBEMXZ` | Ego_r, FableWin | `NThingShot_CTCShotDefinitionBase.h` |
| 0x007C2CE0 | `?InitMovement@CTCShotDefinitionBase@@QAEXXZ` | `?InitMovement@CTCShotDefinitionBase@NThingShot@@MAEXXZ` | FableWin | `NThingShot_CTCShotDefinitionBase.h` |

**Rows that keep a class in the row (11)**

These cannot take their header, for the reason in the last column. Their class is the one of A's draft: the base class from its header and the virtual functions with the names of the PDB record. No header is changed here; the table kits that follow add the declarations behind switches.

| Row | Name at HEAD | Name now | PDB | Why not the header |
|---|---|---|---|---|
| 0x0053D170 | `?AddChildDynamically@CMenuEntry@NUISystem@@UAEXAAUCComponentPointer@2@@Z` | `?AddChildDynamically@CMenuEntry@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z` | Ego_r, FableWin | `NUISystem_CMenuEntry.h` does not declare this function |
| 0x0053D150 | `?AddChild@CMenuEntry@NUISystem@@UAEXAAUCComponentPointer@2@@Z` | `?AddChild@CMenuEntry@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z` | Ego_r, FableWin | `NUISystem_CMenuEntry.h` does not declare this function |
| 0x00540E10 | `?ProcessEvent@CDynamicList@@QAEXH@Z` | `?ProcessEvent@CDynamicList@NUISystem@@UAEXW4EEvent@2@@Z` | Ego_r, FableWin | `NUISystem_CDynamicList.h` does not declare this function |
| 0x0054E4F0 | `?AddActionOnLeftClicked@CFrontEndScreen@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@2@@Z` | `?AddActionOnLeftClicked@CFrontEndScreen@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z` | Ego_r, FableWin | `NUISystem_CFrontEndScreen.h` does not declare this function |
| 0x006E2CB0 | `?Persist@CTCTalk@@UAEXPAVCPersistContext@@_N@Z` | `?OnSerialise@CTCTalk@@UAEXAAVCPersistContext@@_N@Z` | Ego_r, FableWin | `CTCTalk.h` does not declare this function |
| 0x0077C480 | `?OnCreate@CTCGraphicAppearanceSprite@@QAEXXZ` | `?OnCreate@CTCGraphicAppearanceSprite@NGraphicAppearance@@UAEXXZ` | Ego_r, FableWin | `NGraphicAppearance_CTCGraphicAppearanceSprite.h` does not declare this function |
| 0x007B6A80 | `?vfunc_6@CTCCrateStack@@QAEXXZ` | `?OnInitialActivate@CTCCrateStack@@UAEXXZ` | Ego_r, FableWin | `CTCCrateStack.h` does not declare this function |
| 0x0077B2D0 | `?OnCreate@CTCGraphicAppearanceAnimatedMesh@@QAEXXZ` | `?OnCreate@CTCGraphicAppearanceAnimatedMesh@NGraphicAppearance@@UAEXXZ` | Ego_r, FableWin | `NGraphicAppearance_CTCGraphicAppearanceAnimatedMesh.h` does not declare this function |
| 0x004DCE6F | `?GetInterfaceType@CTCSoundAtmosphereVillage@@UBE?AW4ETCInterfaceType@@XZ` | `?GetInterfaceType@CTCSoundAtmosphere@@UBE?AW4ETCInterfaceType@@XZ` | Ego_r, FableWin | no header has CTCSoundAtmosphere, so the class stands in the row for now (the row had a class of its own before, under the name of the derived class) |
| 0x006A0EF0 | `?Clone@CCreatureAction_UnsheatheItemFromInventoryWithHasteAction@@QAEPAVCCreatureAction_UnsheatheItemFromInventory@@XZ` | `?Clone@CCreatureAction_UnsheatheItemFromInventoryWithHasteAction@@EBEPAVCCreatureActionBase@@XZ` | Ego_r, FableWin | `CCreatureAction_UnsheatheItemFromInventoryWithHasteAction.h` does not declare this function |
| 0x0084C4E0 | `?Clone@CCreatureAction_PlayAnimationWithLookTurning@@QAEPAVCCreatureAction_PlayAnimation@@XZ` | `?Clone@CCreatureAction_PlayAnimationWithLookTurning@@UBEPAVCCreatureActionBase@@XZ` | Ego_r, FableWin | the header declares the copy constructor, so Clone would call it; retail expands the implicit one |

In 0x007B6A80 the row had a component base `CTCBase` of its own; it takes `engine/CTCBase.h` now (switch `FABLE_RETAIL_CTCBASE_COMPONENT` for `PeekComponent`, 0x00686D60). The function keeps its 137 bytes.

**The caller, 0x007BDCFC.** `CTCShotDefinitionMultiArrow::GetShotDamage` calls 0x007BEE10 under the old name `?GetShotDamage@CTCShotDefinitionBase@@QBEMXZ`; it now calls the new one. Its own name lacked the namespace and the word virtual:
`?GetShotDamage@CTCShotDefinitionMultiArrow@@QBEMXZ` becomes `?GetShotDamage@CTCShotDefinitionMultiArrow@NThingShot@@UBEMXZ` (Ego_r.pdb and FableWin.pdb). The `#pragma optimize("", on)` at its end sets nothing new for the row's own function; it gives the
copy of the map's `LowerBound`, an inline template that VC7.1 compiles at the end of the file, the project's setting, and with it the form of 0x004365B0. Before, that copy differed.

**Other callers.** 0x00549440 and 0x008EF190 use the new names already. 0x008F1720 calls 0x005E9AA0 as `?EndRound@CTCTavernGame@@QAEXXZ` (not virtual); account A holds that row, and the coordinator passed it on. It stays open here.

**0x0054E4F0** sets `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA` and ends with `#pragma optimize("s", on)`. The argument type is now the project's `CCountedPointer` itself, so the object holds copies of its `ReleaseData` and `ShareData`; with the switch and the setting they equal
Fable.exe at 0x00429160 and 0x0053CEAE.

**Records.** `CATALOG_EDITS.tsv`: the class of the rows whose class changes. `ORACLE_EDITS.tsv`: the candidate list's name, where it was a stand-in. `DESCRIPTIVE.tsv`: the lines of the 9 names that are gone. `NOHOME_BOOK.tsv`: the address of two deleting destructors that the compiler now puts into the objects of 0x006A0EF0 and 0x0084C4E0, because their class tables have the right functions: slot 0 of the tables 0x0125CDDC and 0x012740F4, that is 0x006A08D0 and 0x0084AC70. Both copies equal Fable.exe. The landed rows there still have made-up names.

**Tests.** Eleven tests that named the old class or function use the new names; what they check is the same. Two tests only printed their pass line and tested nothing: 0x005E9AA0 and 0x007720C0. Each now links the row's object and calls the row's function on a block of bytes that are all 1, with the class from the shared header: the flag (+0x29, +0x24) is cleared and every other byte stays.

**Comments.** Every row has a `// Leaf:` comment with the full new name. 21 rows had none; 0x00550BE0, 0x0055A5B0, 0x00641480, 0x006AF740 and 0x007BDCFC had a short name; five had the full old name. The heading comments name the function, its class table slot and the PDBs.

## 2. Evidence

- **Slots**: read from Fable.exe by account A (`RS2/SLOTS.tsv`), and checked again here (`logs/slotrtti.py`): all 31 addresses stand in the class table slot that `rebuild/manifest/rtti-vtables.tsv` gives for them.
- **Names**: 24 of the 30 stand in Ego_r.pdb and FableWin.pdb. For the other 6, FableWin.pdb has the symbol; Ego_r.pdb has class and function too, but its body is folded with an equal one and the symbol there is that one's. `pdb_sig_check.py` on `HAND.tsv`: 0 names with another PDB signature.
- **Gate steps run before the gate**, with the kit applied at 64158201b5: pre-check PASS; step 4: 31 of 31 rows; step 4c: 29 references, 0 BAD; step 4d: 31 rows, 0 differ; step 6b: exit code 0, 0 clashes.
- **Class tables**: gate step 6: 31 OK
- **Behaviour tests**: `logs/kit_tests.log`: 31 rows, 0 not PASS.

## 3. Counts by list entry

- `ROWS_TABLES_B.tsv`: **30** of the 57 rows of kind "function". It has 1,132 rows.
- Not in any list: 0x007BDCFC.

## 4. Not checked, and left out

- **Five more functions of the list keep their old name for now.** The build refuses a row that keeps a class of its own while `engine/` has a header of that name, and those headers do not declare the function. They come with the table kit of their header: 0x004E48C3 `CTCContainer::GetInterfaceType` (`CTCContainer.h`), 0x00543A90 `NUISystem::CIconText::MakeUnavailableDynamically` (`NUISystem_CIconText.h`), 0x0054FF70 and 0x0054FF80 `NUISystem::CText::MakeUnavailable` and `MakeUnavailableDynamically` (`NUISystem_CText.h`), 0x00578797 `CTCInventoryExperience::OnSerialise` (`CTCInventoryExperience.h`).
- **22 rows of the same kind need a large header with new declarations and come with that header's kit:**

| Row | Name to come | Headers |
|---|---|---|
| 0x0074DF80 | `?Clone@CCreatureAction_UndeadRiseUp@@UBEPAVCCreatureActionBase@@XZ` | CCombatActionBase.h, CCreatureAction_RiseUp.h, CTCDriverBase.h |
| 0x0055C600 | `?GetSize@CMouseCursor@NUISystem@@UBE?AVC2DVector@@XZ` | NUISystem_CSprite.h |
| 0x008C3D60 | `?Clone@CCreatureAction_BriarRoseConcentrateOutof@@UBEPAVCCreatureActionBase@@XZ` | CCombatActionBase.h, CCreatureAction_CastWillDrainLifeSpell.h |
| 0x006DFCB0 | `?Clone@CCreatureAction_ShowToSheatheTrophy@@UBEPAVCCreatureActionBase@@XZ` | CCreatureActionBase model |
| 0x006F88E0 | `?Clone@CCreatureAction_HobbeSpellcasterFire@@UBEPAVCCreatureActionBase@@XZ` | CCombatActionBase.h, CCreatureAction_GenericFireProjectileWeapon.h |
| 0x008B88A0 | `?Clone@CCreatureAction_PlayCombatAnimationWithLooking@@UBEPAVCCreatureActionBase@@XZ` | CCombatActionBase.h |
| 0x008CEE70 | `?Clone@CCreatureAction_CastTimeSpell@@UBEPAVCCreatureActionBase@@XZ` | CCombatActionBase.h |
| 0x00953EB0 | `?Clone@CCreatureAction_DragonFireBlastForward@@UBEPAVCCreatureActionBase@@XZ` | CCombatActionBase.h |
| 0x009680D0 | `?Clone@CCreatureAction_PickUpJug@@UBEPAVCCreatureActionBase@@XZ` | CCreatureAction_Tankard.h, CTCDriverBase.h |
| 0x004D3F4D | `?DrawPreparePrimitivesForRendering@CTCDNone@@UAEXABVCEnginePrimitivePrepareInfo@@@Z` | CTCDriverBase.h |
| 0x006F8390 | `?Clone@CCombatAction_StrikeResponseMazeDoForcePush@@EBEPAVCCreatureActionBase@@XZ` | CCombatActionBase.h, CCombatAction_GenericStrikeResponseBase.h |
| 0x006F8500 | `?Clone@CCombatAction_StrikeResponseScorpionKing@@EBEPAVCCreatureActionBase@@XZ` | CCombatActionBase.h, CCombatAction_GenericStrikeResponseBase.h |
| 0x006F8830 | `?Clone@CCreatureAction_BanditKingGetHit@@UBEPAVCCreatureActionBase@@XZ` | CCombatActionBase.h, CCombatAction_GenericStrikeResponseBase.h |
| 0x006F8980 | `?Clone@CCreatureAction_NymphGetHitDie@@UBEPAVCCreatureActionBase@@XZ` | CCombatActionBase.h, CCombatAction_GenericStrikeResponseBase.h |
| 0x008C98E0 | `?Clone@CCreatureAction_BanditKingUnstuck@@UBEPAVCCreatureActionBase@@XZ` | CCombatActionBase.h |
| 0x0075D8F0 | `?IsLeafCriteriaMet@CTCCameraPointShapeActivationBase@@UAE_NXZ` | CTCCameraPointGeneralCase.h, CTCDriverBase.h |
| 0x007BBB35 | `?UpdateMovement@CTCShotDefinitionNymphFun@NThingShot@@UAEXXZ` | CTCDriverBase.h, NThingShot_CTCShotDefinitionBase.h, NThingShot_CTCShotDefinitionProjectilePredictive.h |
| 0x008B6520 | `?Initialise@CCreatureAction_ProjectileCrouch@@UAEXXZ` | CCombatActionBase.h |
| 0x008CAB70 | `?Clone@CCreatureAction_NymphTeleportIntoLimbo@@UBEPAVCCreatureActionBase@@XZ` | CCombatActionBase.h, CCreatureAction_NymphTeleportLimboBase.h |
| 0x008EC210 | `?FinishAction@CCreatureAction_UndeadIdleUnderground@@UAEXXZ` | CCombatActionBase.h |
| 0x00953D30 | `?Clone@CCreatureAction_DragonFireBlastLeft@@UBEPAVCCreatureActionBase@@XZ` | CCombatActionBase.h |
| 0x0095EDE0 | `?GetDebugText@CAIStateGroup_OpinionReactionRoot@@UBEPBVCCharString@@XZ` | CAIStateGroupBase.h |

- 0x008F1720, the caller held by account A (above).
- The order of functions in a linked image was not looked at.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: 30 functions of class tables get their PDB names (C_TABFN_1)`
- Body: `These functions stand in class tables of Fable.exe but were landed under names that no PDB has, so no table could find them. They take the names of Ego_r.pdb and FableWin.pdb; 19 of them now use their class's shared header. One caller, NThingShot::CTCShotDefinitionMultiArrow::GetShotDamage, gets its own PDB name too. No function changes a byte.`
