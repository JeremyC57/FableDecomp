# C_TABFN_4: 34 functions of class tables get their PDB names, with the callers of CSprite::Initialise

Account C kit (builder CB3), the fourth of its kind (C_TABFN_1, _2, _3). 36 rows. Seven shared headers get add-only switches, off by default. No compiler flag changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at BASESHA, gated at GATEDSHA.

**Exceptions first.** The plain pattern is: the row's own function takes the name that the PDBs give to its class table slot, on the class of the shared header, with the same statements. These rows do something else or more:
- **0x004B8680**: the type changes. The row called it `ENumAcceptedBoasts`, a made-up enum. The type descriptor of its table 0x01239378 says `int` (`?$CPersistContext_TransferableComponent@H@@`), FableWin.pdb has the function for `int`, and the landed `CPersistContext::Transfer<int>` 0x004B8D70 stores that table. The descriptive line of the old name goes.
- **0x0055C560**: the function keeps its name. It called 0x0041A8D0 by the old name, and read the mouse position as two globals `g_mousePositionX` and `g_mousePositionY`; it copies the one static `?GPosition@CMouseCursor@NUISystem@@1VC2DVector@@A` now (Ego_d, one PDB, protected), so the second word is the symbol plus 4. ADDENDLINE
- **0x0054A5D0**: the function keeps its name; it called 0x0041A8D0 by the old name. The whole local copy of `CComponent`, `CSprite` and `CSlider` goes and the shared `NUISystem_CSlider.h` stands there.
- **0x00545F00**: besides its own name, the callee 0x00535B10 is `std::vector<CCountedPointer<CComponent>>::insert` now, the spelling that 0x00533BA0 uses for it already. No PDB name set has this instantiation. The local model of the class, 33 lines of placeholder virtuals, goes.
- **0x005DBE30**: it was an allocator's `_Cons_val`, a label carried over from equal bytes elsewhere. It is `CAnimComponentFollowingOnAnim::TransferBinaryIn` and calls `CDefString::TransferBinaryIn` 0x0044FC00, as the landed 0x005DBED0 does.
- **0x0054C250**: it was a free function named `ChangeCameraAngle` with a callee `sub`; 0x005540F0 had a callee `FableStreamBaseClear_5540f0`. Both call `CSprite::Initialise` 0x0041A8D0.
- **0x00546690, 0x00547360**: the dword at +0x30 that they copy is `CComponent::Time`, a float of the shared header; it was modelled as an integer. The statement is a plain member copy now.
- **0x004B8680, 0x0057F95E, 0x006BACE0, 0x006BAD20, 0x006C7C30, 0x006C9B30, 0x007AD7D0, 0x00800400** keep the template model that stands in the row: no shared header has this template. 0x0057F95E had a plain struct and a free function; it takes the model of 0x007AD7D0.

## 1. What changes, and why

**Problem.** Each of these functions is landed and stands in a slot of a class table of Fable.exe, but under a name that no PDB has: a free function, a helper class, a public function where the PDBs have a private one, or a wrong class. The tables that the next kit (UI, persistence and AI state tables) will emit use the PDB names, so a link would find no function for the slot.

**NUISystem (7)**

| Row | Name at HEAD | Name now | PDB | Slot |
|---|---|---|---|---|
| 0x0041A8D0 | `?Initialise@CSpriteInitialiseView@NUISystem@@QAEXXZ` | `?Initialise@CSprite@NUISystem@@UAEXXZ` | Ego_r, FableWin | 43 of 0x0122F5D4 |
| 0x00545F00 | `?AddChildDynamically@CSpellContainer@NUISystem@@UAEXAAUCCountedComponentPointer@2@K@Z` | `?AddChildDynamically@CSpellContainer@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@K@Z` | Ego_r, FableWin | 142 of 0x0124786C |
| 0x00546690 | `?Initialise@CZoomingComponent@@QAEXXZ` | `?Initialise@CZoomingComponent@NUISystem@@UAEXXZ` | Ego_r, FableWin | 43 of 0x01247DC4 |
| 0x00547160 | `?Initialise@CScrollingComponentInitialiseView@NUISystem@@QAEXXZ` | `?Initialise@CScrollingComponent@NUISystem@@UAEXXZ` | Ego_r, FableWin | 43 of 0x012482CC |
| 0x00547360 | `?Initialise@CSwappingStateComponent@@QAEXXZ` | `?Initialise@CSwappingStateComponent@NUISystem@@UAEXXZ` | Ego_r, FableWin | 43 of 0x012485AC |
| 0x0054C250 | `?ChangeCameraAngle@@YIXPAUCListArrow@@@Z` | `?Initialise@CListArrow@NUISystem@@UAEXXZ` | Ego_r, FableWin | 43 of 0x01248F94 |
| 0x005540F0 | `?Initialise@CMorphingSprite@@QAEXXZ` | `?Initialise@CMorphingSprite@NUISystem@@UAEXXZ` | Ego_r, FableWin | 43 of 0x0124A49C |

**Animation components (16)**

| Row | Name at HEAD | Name now | PDB | Slot |
|---|---|---|---|---|
| 0x005DB1D0 | `?CAnimComponentFlags_Clone@@YIPAVCAnimComponentFlags@@PAV1@@Z` | `?Clone@CAnimComponentFlags@@UBEPAVCAnimComponentBase@@XZ` | Ego_r, FableWin | 5 of 0x01255850 |
| 0x005DB200 | `?CAnimComponentTransitionInTime_Clone@@YIPAVCAnimComponentTransitionInTime@@PAV1@@Z` | `?Clone@CAnimComponentTransitionInTime@@UBEPAVCAnimComponentBase@@XZ` | Ego_r, FableWin | 5 of 0x01255670 |
| 0x005DB260 | `?CAnimComponentCombatHandedness_Clone@@YIPAVCAnimComponentCombatHandedness@@PAV1@@Z` | `?Clone@CAnimComponentCombatHandedness@@UBEPAVCAnimComponentBase@@XZ` | Ego_r, FableWin | 5 of 0x012556C0 |
| 0x005DB2C0 | `?CAnimComponentCombatComboChain_Clone@@YIPAVCAnimComponentCombatComboChain@@PAV1@@Z` | `?Clone@CAnimComponentCombatComboChain@@UBEPAVCAnimComponentBase@@XZ` | Ego_r, FableWin | 5 of 0x012556E8 |
| 0x005DB320 | `?CAnimComponentCombatRecoil_Clone@@YIPAVCAnimComponentCombatRecoil@@PAV1@@Z` | `?Clone@CAnimComponentCombatRecoil@@UBEPAVCAnimComponentBase@@XZ` | Ego_r, FableWin | 5 of 0x01255710 |
| 0x005DB350 | `?CAnimComponentCombatMisc_Clone@@YIPAXPAVCAnimComponentCombatMisc@@@Z` | `?Clone@CAnimComponentCombatMisc@@UBEPAVCAnimComponentBase@@XZ` | Ego_r, FableWin | 5 of 0x01255738 |
| 0x005DB400 | `?CAnimComponentFollowingOnAnim_Clone@@YIPAVCAnimComponentFollowingOnAnim@@PAV1@@Z` | `?Clone@CAnimComponentFollowingOnAnim@@UBEPAVCAnimComponentBase@@XZ` | Ego_r, FableWin | 5 of 0x01255788 |
| 0x005DB430 | `?CAnimComponentSetCreatureMode_Clone@@YIPAVCAnimComponentSetCreatureMode@@PAV1@@Z` | `?Clone@CAnimComponentSetCreatureMode@@UBEPAVCAnimComponentBase@@XZ` | Ego_r, FableWin | 5 of 0x012557B0 |
| 0x005DB460 | `?CAnimComponentFollowingOnAnimFilter_Clone@@YIPAVCAnimComponentFollowingOnAnimFilter@@PAV1@@Z` | `?Clone@CAnimComponentFollowingOnAnimFilter@@UBEPAVCAnimComponentBase@@XZ` | Ego_r, FableWin | 5 of 0x012557D8 |
| 0x005DBDA0 | `?TransferBinaryIn@CAnimComponentCombatFlourishTargetOffset_Methods@@QAEXAAVCMemoryDataInputStream@@@Z` | `?TransferBinaryIn@CAnimComponentCombatFlourishTargetOffset@@UAEXAAVCMemoryDataInputStream@@@Z` | Ego_r, FableWin | 6 of 0x01255760 |
| 0x005DBE30 | `?Cons_val@OuterAlloc@@QAEXPAUPair@@PBU2@@Z` | `?TransferBinaryIn@CAnimComponentFollowingOnAnim@@UAEXAAVCMemoryDataInputStream@@@Z` | Ego_r, FableWin | 6 of 0x01255788 |
| 0x005DF610 | `?Alloc_CAnimComponentTransitionInTime@@YAPAVCAnimComponentTransitionInTime@@XZ` | `?Alloc@CAnimComponentTransitionInTime@@UBEPAVCAnimComponentBase@@XZ` | Ego_r, FableWin | 4 of 0x01255670 |
| 0x005DF650 | `?Alloc_CAnimComponentDelayTime@@YAPAVCAnimComponentDelayTime@@XZ` | `?Alloc@CAnimComponentDelayTime@@UBEPAVCAnimComponentBase@@XZ` | Ego_r, FableWin | 4 of 0x01255698 |
| 0x005DF6D0 | `?Alloc_CAnimComponentCombatComboChain@@YAPAVCAnimComponentCombatComboChain@@XZ` | `?Alloc@CAnimComponentCombatComboChain@@UBEPAVCAnimComponentBase@@XZ` | Ego_r, FableWin | 4 of 0x012556E8 |
| 0x005DF710 | `?Alloc_CAnimComponentCombatRecoil@@YAPAVCAnimComponentCombatRecoil@@XZ` | `?Alloc@CAnimComponentCombatRecoil@@UBEPAVCAnimComponentBase@@XZ` | Ego_r, FableWin | 4 of 0x01255710 |
| 0x005DF840 | `?Alloc_CAnimComponentSetCreatureMode@@YAPAVCAnimComponentSetCreatureMode@@XZ` | `?Alloc@CAnimComponentSetCreatureMode@@UBEPAVCAnimComponentBase@@XZ` | Ego_r, FableWin | 4 of 0x012557B0 |

**Persistence (8)**: in the PDBs both virtual functions of the template are private (`EAE`); five rows had them public.

| Row | Name at HEAD | Name now | PDB | Slot |
|---|---|---|---|---|
| 0x004B8680 | `?TransferOut@?$CPersistContext_TransferableComponent@W4ENumAcceptedBoasts@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | `?TransferOut@?$CPersistContext_TransferableComponent@H@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | FableWin, one PDB | 0 of 0x01239378 |
| 0x0057F95E | `?CPersistContext_TransferableComponent_TransferOut@@YIXPAUCPersistContext_TransferableComponent@@HPAVCPersistContext@@PAVCCharString@@@Z` | `?TransferOut@?$CPersistContext_TransferableComponent@W4EHeroTrainingStatus@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | FableWin, one PDB | 0 of 0x0124F2F4 |
| 0x006BACE0 | `?TransferIn@?$CPersistContext_TransferableComponent@VCFaction@@@@UAEXAAVCPersistContext@@AAVCStringParser@@@Z` | `?TransferIn@?$CPersistContext_TransferableComponent@VCFaction@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z` | Ego_r, FableWin | 1 of 0x0125D560 |
| 0x006BAD20 | `?TransferOut@?$CPersistContext_TransferableComponent@VCFaction@@@@UAEXAAVCPersistContext@@AAVCCharString@@@Z` | `?TransferOut@?$CPersistContext_TransferableComponent@VCFaction@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | Ego_r, FableWin | 0 of 0x0125D560 |
| 0x006C7C30 | `?TransferOut@?$CPersistContext_TransferableComponent@V?$CIntelligentPointer@VCThing@@@@@@UAEXAAVCPersistContext@@AAVCCharString@@@Z` | `?TransferOut@?$CPersistContext_TransferableComponent@V?$CIntelligentPointer@VCThing@@@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | Ego_r, FableWin | 0 of 0x0125E9D0 |
| 0x006C9B30 | `?TransferIn@?$CPersistContext_TransferableComponent@V?$CIntelligentPointer@VCThing@@@@@@UAEXAAVCPersistContext@@AAVCStringParser@@@Z` | `?TransferIn@?$CPersistContext_TransferableComponent@V?$CIntelligentPointer@VCThing@@@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z` | Ego_r, FableWin | 1 of 0x0125E9D0 |
| 0x007AD7D0 | `?TransferOut@?$CPersistContext_TransferableComponent@W4EScriptingStateGroups@@@@UAEXAAVCPersistContext@@AAVCCharString@@@Z` | `?TransferOut@?$CPersistContext_TransferableComponent@W4EScriptingStateGroups@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z` | FableWin, one PDB | 0 of 0x0126D3AC |
| 0x00800400 | `?TransferIn@?$CPersistContext_TransferableComponent@VC2DVector@@@@UAEXAAVCPersistContext@@AAVCStringParser@@@Z` | `?TransferIn@?$CPersistContext_TransferableComponent@VC2DVector@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z` | Ego_r, FableWin | 1 of 0x01272208 |

**Others (3)**

| Row | Name at HEAD | Name now | PDB | Slot |
|---|---|---|---|---|
| 0x004D538E | `?CFireballSpellLevelDef_GetSizeofClass@@YIHXZ` | `?GetSizeofClass@CFireballSpellLevelDef@@UAEKXZ` | FableWin, one PDB | 20 of 0x0123CC3C |
| 0x00903134 | `?CAIStateGroup_HoverHornetQueen_IsCombatStateGroup@@YI_NXZ` | `?IsCombatStateGroup@CAIStateGroup_HoverHornetQueen@@UBE_NXZ` | FableWin, one PDB | 20 of 0x0128D484 |
| 0x00903137 | `?GetStateGroupType@CAIStateGroup_HoverHornetQueen_Methods@@QAEHXZ` | `?GetStateGroupType@CAIStateGroup_HoverHornetQueen@@UBE?AW4EAIStateGroupType@@XZ` | FableWin, one PDB | 8 of 0x0128D484 |

**Equal bodies.** Several of these functions have the same bytes, so the bytes alone do not say which address is which; the class table does (columns above). The groups: the six `Clone` functions that copy one dword at +8, 0x005DB1D0, 0x005DB200, 0x005DB320, 0x005DB400, 0x005DB430, 0x005DB460, with 0x005DB230 and 0x005DB470 outside the kit; the four `Alloc` functions of 12 bytes, 0x005DF610, 0x005DF650, 0x005DF710, 0x005DF840, with 0x005DF8E0 and 0x005DFE90 outside; 0x005DF6D0 with 0x005DF690 outside; 0x005DBE30, 0x004B8680, 0x007AD7D0, 0x004D538E, 0x00903134 and 0x00903137, whose short bodies occur many times in Fable.exe. The other rows' bytes occur once.

**Headers.** Landed rows that see them: 15 `CZoomingComponent`, 4 `CSwappingStateComponent`, 3 `CScrollingComponent`, 13 `CSpellContainer`, 12 `CListArrow`, 8 `CMouseCursor`, 12 `CAIStateGroup_HoverHornetQueen`. With the switches off none of them gets another preprocessed text. For that, the size check in four headers keeps the line number of the old text (`FABLE_STATIC_ASSERT_AT`), as other shared headers do.
- `engine/NUISystem_CZoomingComponent.h`, `FABLE_RETAIL_CZOOMINGCOMPONENT_VTABLE`: nine virtual functions, table 0x01247DC4. The older switches `_VSLOTS` and `_ZOOM`, which declare parts of the same list, give way or are left to declare their part.
- `engine/NUISystem_CSwappingStateComponent.h`, `FABLE_RETAIL_CSWAPPINGSTATECOMPONENT_VTABLE`: three, table 0x012485AC; `_VSLOTS` gives way.
- `engine/NUISystem_CScrollingComponent.h`, `FABLE_RETAIL_CSCROLLINGCOMPONENT_VTABLE`: four, table 0x012482CC.
- `engine/NUISystem_CSpellContainer.h`, `FABLE_RETAIL_CSPELLCONTAINER_VTABLE`: `Initialise` and `RemoveChild`, table 0x0124786C; the seven new virtual functions of slots 142 to 148 stay behind the existing `_VIRTUALS`. 0x00545F00 needs `_VIRTUALS` only; the new switch is for the table row.
- `engine/NUISystem_CListArrow.h`, `FABLE_RETAIL_CLISTARROW_VTABLE`: five, table 0x01248F94; `_VSLOTS` gives way.
- `engine/NUISystem_CMouseCursor.h`, `FABLE_RETAIL_CMOUSECURSOR_VTABLE`: eight, table 0x0124C22C; the four older switches for parts of the list give way. `FABLE_RETAIL_CMOUSECURSOR_GPOSITION`: the static member of 0x0055C560.
- `engine/CAIStateGroup_HoverHornetQueen.h`, `FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_VTABLE`: seven, table 0x0128D484; `_ISTIMINGCRITICAL` gives way.
Each list is the whole virtual list of the class in both PDBs, all public. `ProcessEvent` stands in the table of the `CObserver` part. A destructor that the headers do not declare is the compiler's in both PDBs and stays undeclared.
The other headers have what the rows need already: the animation components behind `FABLE_RETAIL_ANIMCOMPONENT`, `CSprite`, `CMorphingSprite` and `CSlider` as they are, `CFireballSpellLevelDef.h` behind `_DEF_VIRTUALS`.

**Callers.** Fable.exe calls 0x0041A8D0 four times, from 0x0054A5D0, 0x0054C250, 0x005540F0 and 0x0055C560, all in the kit. The other 35 have no direct call: only their table slot points to them.

**Tests.** Five tests that named an old function or type use the new name (0x0041A8D0, 0x00547160, 0x0054C250, 0x005540F0, 0x004B8680); what they check is the same.

**Comments.** Every row has a `// Leaf:` comment with the full name; 0x0054A5D0 had none.

## 2. Evidence

- **Slots**: every address stands in the slot that `rebuild/manifest/rtti-vtables-full.tsv` gives for it (tables above).
- **Names**: 28 of the 34 stand in two or three PDB name sets, 6 in one (0x004B8680, 0x004D538E, 0x0057F95E, 0x007AD7D0, 0x00903134, 0x00903137). Direction check: no old name stands in a PDB. Signature check: the one new name that no PDB has is the callee of 0x00545F00; no PDB name of the same function and class exists.
- **Bytes**: every row's own function equals Fable.exe.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- None of the 36 is in `ROWS_TABLES_B.tsv`; they are the functions that its table rows need. No entry is closed by this kit alone.

## 4. Not checked, and left out

- The other functions that the UI and AI state tables wait for stand in kits of CB2 and CB4 (C_R3PLAIN_1, C_R3PLAIN_4, C_R4NAMES_07, C_R4NAMES_08) or with account A (0x00800430).
- 0x005E0030 needs no new name and is not in the kit.
OLDLINE
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: 34 functions of class tables get their PDB names (C_TABFN_4)`
- Body: `These functions of the UI components, the animation components and the persistence template stand in class tables of Fable.exe but were landed under names that no PDB has. They take their PDB names, and the UI and animation rows use the shared class headers. CSprite::Initialise gets its real name together with its callers. No function changes a byte.`
