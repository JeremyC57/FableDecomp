# C_ANIMTAB_1: the animation filters and animation components write whole class tables, 57 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

57 rows. 21 functions take another name; the others keep theirs and only call by better names. Shared headers: 4 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ANIMTAB_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x005DB1D0 | `CAnimComponentFlags * CAnimComponentFlags_Clone(CAnimComponentFlags *)` | `CAnimComponentBase * CAnimComponentFlags::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DB200 | `CAnimComponentTransitionInTime * CAnimComponentTransitionInTime_Clone(CAnimComponentTra...` | `CAnimComponentBase * CAnimComponentTransitionInTime::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DB230 | `CAnimComponentDelayTime * CAnimComponentDelayTime_Clone(CAnimComponentDelayTime *)` | `CAnimComponentBase * CAnimComponentDelayTime::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DB260 | `CAnimComponentCombatHandedness * CAnimComponentCombatHandedness_Clone(CAnimComponentCom...` | `CAnimComponentBase * CAnimComponentCombatHandedness::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DB2C0 | `CAnimComponentCombatComboChain * CAnimComponentCombatComboChain_Clone(CAnimComponentCom...` | `CAnimComponentBase * CAnimComponentCombatComboChain::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DB320 | `CAnimComponentCombatRecoil * CAnimComponentCombatRecoil_Clone(CAnimComponentCombatRecoi...` | `CAnimComponentBase * CAnimComponentCombatRecoil::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DB350 | `void * CAnimComponentCombatMisc_Clone(CAnimComponentCombatMisc *)` | `CAnimComponentBase * CAnimComponentCombatMisc::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DB400 | `CAnimComponentFollowingOnAnim * CAnimComponentFollowingOnAnim_Clone(CAnimComponentFollo...` | `CAnimComponentBase * CAnimComponentFollowingOnAnim::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DB430 | `CAnimComponentSetCreatureMode * CAnimComponentSetCreatureMode_Clone(CAnimComponentSetCr...` | `CAnimComponentBase * CAnimComponentSetCreatureMode::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DB460 | `CAnimComponentFollowingOnAnimFilter * CAnimComponentFollowingOnAnimFilter_Clone(CAnimCo...` | `CAnimComponentBase * CAnimComponentFollowingOnAnimFilter::Clone(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DBDA0 | `void CAnimComponentCombatFlourishTargetOffset_Methods::TransferBinaryIn(CMemoryDataInpu...` | `void CAnimComponentCombatFlourishTargetOffset::TransferBinaryIn(CMemoryDataInputStream &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DBE30 | `void OuterAlloc::Cons_val(Pair *, Pair const *)` | `void CAnimComponentFollowingOnAnim::TransferBinaryIn(CMemoryDataInputStream &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DF610 | `CAnimComponentTransitionInTime * Alloc_CAnimComponentTransitionInTime(void)` | `CAnimComponentBase * CAnimComponentTransitionInTime::Alloc(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DF650 | `CAnimComponentDelayTime * Alloc_CAnimComponentDelayTime(void)` | `CAnimComponentBase * CAnimComponentDelayTime::Alloc(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DF6D0 | `CAnimComponentCombatComboChain * Alloc_CAnimComponentCombatComboChain(void)` | `CAnimComponentBase * CAnimComponentCombatComboChain::Alloc(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DF710 | `CAnimComponentCombatRecoil * Alloc_CAnimComponentCombatRecoil(void)` | `CAnimComponentBase * CAnimComponentCombatRecoil::Alloc(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DF840 | `CAnimComponentSetCreatureMode * Alloc_CAnimComponentSetCreatureMode(void)` | `CAnimComponentBase * CAnimComponentSetCreatureMode::Alloc(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005E3040 | `std::vector<std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase>>>::~vector<...` | `CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase>, CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase>>>::~CVectorMap<EAnimCompone...` | FableWin.pdb, Ego_d.pdb |
| 0x005E35F0 | `void * CIVCountedPointeeBase_Derived_005e35f0::`scalar deleting dtor'(unsigned int)` | `void * CAnimComponentMap::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073E190 | `void * CNamedAnimFilter_0073e190::`scalar deleting dtor'(unsigned int)` | `void * CAnimFilterOf3Groups::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0073E1D0 | `long CAnimFilterOf3Groups::Accepts(CAnimationEntry const *)` | `bool CAnimFilterOf3Groups::operator()(CAnimationEntry const &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0044FC00 | `void CDefString::TransferBinaryIn(CDataInputStream &)` | 0x005DBE30 |
| 0x00662EF0 | `CAnimationEntry const & CThingCreatureBase::GetRandomAnimFromNameWithFilter(CCharString const &, CAnimFilterBase cons...` | 0x0090F830 |
| 0x008AB9D0 | `CCreatureAction_SitDown::CCreatureAction_SitDown(CThingCreatureBase &, CAnimationEntry const &, CCountedPointer<NCrea...` | 0x0090F830 |
| 0x008D7CA0 | `NCreatureMode::CModeSitBase::CModeSitBase(CThing &)` | 0x0090F830 |
| 0x01267BBC | `const NCreatureMode::CModeSitFloor::`vftable'` | 0x0090F830 |
| 0x0127261C | `const CAnimFilterAnyGroup::`vftable'` | 0x0090F830 |
| 0x0129AAF4 | `char const CCharString::NullChar` | 0x0073E0D0, 0x0073E8F0, 0x0090F830 |

**Not a plain rename.** The rows had local copies of the filter and component classes with one or two virtual functions. Their objects therefore wrote class tables that were too short or held other functions than the tables in Fable.exe. The `Clone` and `Alloc` functions of the components had free function names, so no table could name them. A call through a missing slot would read the bytes behind the table. The kit has 57 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122F84C | `CSurface` | 1 | 1 | 1 | 1 | 0 | 0x0041E6D3 |
| 0x0122FFCC | `CAnimFilterBase` | 3 | 1, 2, 3 | 1, 2, 3 | 3 | 0 | 21 rows |
| 0x0122FFDC | `CAnimFilterNoGroup` | 3 | 2, 3 | 1, 2, 3 | 3 | 0 | 0x0041E6D3 0x00429A2F 0x00752640 0x008E7040 |
| 0x012354D0 | `CIVCountedPointeeBase` | 2 | 1, 2 | 0, 1, 2 | 2 | 0 | 18 rows |
| 0x01255648 | `CAnimComponentBase` | 9 | 1 to 9 | 0 to 9 | 9 | 0 | 16 rows |
| 0x01255670 | `CAnimComponentTransitionInTime` | 9 | 1, 2 | 1, 2 | 9 | 0 | 0x005DEC70 0x005DED00 0x005DF610 |
| 0x01255698 | `CAnimComponentDelayTime` | 9 | 1, 2 | 1, 2 | 9 | 0 | 0x005DED00 0x005DF650 |
| 0x012556C0 | `CAnimComponentCombatHandedness` | 9 | 9 | 8 | 9 | 0 | 0x005DF690 |
| 0x012556E8 | `CAnimComponentCombatComboChain` | 9 | 1 | 1 | 9 | 0 | 0x005DF6B0 0x005DF6D0 |
| 0x01255710 | `CAnimComponentCombatRecoil` | 9 | 1 | 1 | 9 | 0 | 0x005DF710 |
| 0x01255738 | `CAnimComponentCombatMisc` | 9 | 5 | 2 | 9 | 0 | 0x005DF750 |
| 0x01255788 | `CAnimComponentFollowingOnAnim` | 9 | 9 | 8 | 9 | 0 | 0x005DF7F0 |
| 0x012557B0 | `CAnimComponentSetCreatureMode` | 9 | 1 | 1 | 9 | 0 | 0x005DF840 |
| 0x012557D8 | `CAnimComponentFollowingOnAnimFilter` | 9 | 9 | 8 | 9 | 0 | 0x005DF890 |
| 0x01255828 | `CAnimComponentStrikeResponseAnim` | 9 | 1, 9 | 0, 1, 8 | 9 | 0 | 0x005DF900 0x005DF930 0x005E0030 |
| 0x01255850 | `CAnimComponentFlags` | 9 | 2, 9 | 2, 8 | 9 | 0 | 0x005DED00 0x005DFE90 |
| 0x01255878 | `CAnimComponentMap` | 2 | - | - | 2 | 0 | 0x005E3040 0x005E35F0 |
| 0x01267480 | `CAnimFilterOf3Groups` | 3 | 3 | 1 | 3 | 0 | 0x0073E0D0 0x0073E190 |
| 0x01267568 | `CAnimFilterOfGroup` | 3 | 1 | 1 | 3 | 0 | 0x0073E8F0 0x008AC3C0 0x0090F830 |
| 0x01267578 | `CAnimFilterOf2Groups` | 3 | 2 | 1 | 3 | 0 | 0x0073EA70 |
| 0x01267BBC | `NCreatureMode::CModeSitFloor` | 12 | 12 | 0 | 12 | 0 | 0x008AC3C0 0x0090F830 |
| 0x0127261C | `CAnimFilterAnyGroup` | 3 | 3 | 1, 3 | 3 | 0 | 0x00830DD0 0x008350D0 0x008619C0 0x008AC3C0 0x0090F830 0x00970610 |
| 0x012944D4 | `CCreatureAction_ThrowShotObject` | 81 | 70 | 30, 31 | 81 | 0 | 0x009551A0 0x009566C0 0x009568E0 0x00956960 |

**Renamed homes.** 23 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x005DBE30 | `?Cons_val@InnerAlloc@@QAEXPAUPair@@PBU2@@Z` | `?TransferBinaryIn@CDefString@@QAEXAAVCDataInputStream@@@Z` |
| 0x005E35F0 | `??1CListMember_005e3040@@QAE@XZ` | `??1?$CVectorMap@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@@QAE@XZ` |
| 0x005DB1D0 | `?CAnimComponentFlags_Clone@@YIPAVCAnimComponentFlags@@PAV1@@Z` | `?Clone@CAnimComponentFlags@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005DB200 | `?CAnimComponentTransitionInTime_Clone@@YIPAVCAnimComponentTransitionInTime@@PAV1@@Z` | `?Clone@CAnimComponentTransitionInTime@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005DB230 | `?CAnimComponentDelayTime_Clone@@YIPAVCAnimComponentDelayTime@@PAV1@@Z` | `?Clone@CAnimComponentDelayTime@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005DB260 | `?CAnimComponentCombatHandedness_Clone@@YIPAVCAnimComponentCombatHandedness@@PAV1@@Z` | `?Clone@CAnimComponentCombatHandedness@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005DB2C0 | `?CAnimComponentCombatComboChain_Clone@@YIPAVCAnimComponentCombatComboChain@@PAV1@@Z` | `?Clone@CAnimComponentCombatComboChain@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005DB320 | `?CAnimComponentCombatRecoil_Clone@@YIPAVCAnimComponentCombatRecoil@@PAV1@@Z` | `?Clone@CAnimComponentCombatRecoil@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005DB350 | `?CAnimComponentCombatMisc_Clone@@YIPAXPAVCAnimComponentCombatMisc@@@Z` | `?Clone@CAnimComponentCombatMisc@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005DB400 | `?CAnimComponentFollowingOnAnim_Clone@@YIPAVCAnimComponentFollowingOnAnim@@PAV1@@Z` | `?Clone@CAnimComponentFollowingOnAnim@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005DB430 | `?CAnimComponentSetCreatureMode_Clone@@YIPAVCAnimComponentSetCreatureMode@@PAV1@@Z` | `?Clone@CAnimComponentSetCreatureMode@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005DB460 | `?CAnimComponentFollowingOnAnimFilter_Clone@@YIPAVCAnimComponentFollowingOnAnimFilter@@PAV1@@Z` | `?Clone@CAnimComponentFollowingOnAnimFilter@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005DBDA0 | `?TransferBinaryIn@CAnimComponentCombatFlourishTargetOffset_Methods@@QAEXAAVCMemoryDataInputStream@@@Z` | `?TransferBinaryIn@CAnimComponentCombatFlourishTargetOffset@@UAEXAAVCMemoryDataInputStream@@@Z` |
| 0x005DBE30 | `?Cons_val@OuterAlloc@@QAEXPAUPair@@PBU2@@Z` | `?TransferBinaryIn@CAnimComponentFollowingOnAnim@@UAEXAAVCMemoryDataInputStream@@@Z` |
| 0x005DF610 | `?Alloc_CAnimComponentTransitionInTime@@YAPAVCAnimComponentTransitionInTime@@XZ` | `?Alloc@CAnimComponentTransitionInTime@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005DF650 | `?Alloc_CAnimComponentDelayTime@@YAPAVCAnimComponentDelayTime@@XZ` | `?Alloc@CAnimComponentDelayTime@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005DF6D0 | `?Alloc_CAnimComponentCombatComboChain@@YAPAVCAnimComponentCombatComboChain@@XZ` | `?Alloc@CAnimComponentCombatComboChain@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005DF710 | `?Alloc_CAnimComponentCombatRecoil@@YAPAVCAnimComponentCombatRecoil@@XZ` | `?Alloc@CAnimComponentCombatRecoil@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005DF840 | `?Alloc_CAnimComponentSetCreatureMode@@YAPAVCAnimComponentSetCreatureMode@@XZ` | `?Alloc@CAnimComponentSetCreatureMode@@UBEPAVCAnimComponentBase@@XZ` |
| 0x005E3040 | `??1?$vector@U?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@V?$allocator@U?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@@2@@std@@QAE@XZ` | `??1?$CVectorMap@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@@QAE@XZ` |
| 0x005E35F0 | `??_GCIVCountedPointeeBase_Derived_005e35f0@@UAEPAXI@Z` | `??_GCAnimComponentMap@@UAEPAXI@Z` |
| 0x0073E190 | `??_GCNamedAnimFilter_0073e190@@QAEPAXI@Z` | `??_GCAnimFilterOf3Groups@@UAEPAXI@Z` |
| 0x0073E1D0 | `?Accepts@CAnimFilterOf3Groups@@UAEJPBVCAnimationEntry@@@Z` | `??RCAnimFilterOf3Groups@@UBE_NABVCAnimationEntry@@@Z` |

**Deleting destructors.** 1 home of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x0073E190. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0041CCE4 | CAnimFilterBase | none |
| 0x0041E6D3 | CAnimFilterBase CAnimFilterNoGroup | CActionParam2DVector CActionParamCCountedPointer CAnimationEntry CEngineGraphic CFrontEndManager CHeroAbilityDef CObjectAugmentationsDef CPlayerGui CPlayerGuiDef CQuestManager CRedefinerList CTBaseSingletonNoDefaultAlloc CTCBoastUI CTCGamePlayer CTCHeroOnlineScoreboard CTCHeroStats CTCInGameMenu CTCInventory CTCInventoryAbilities CTCInventoryClothing CTCInventoryExperience CTCInventoryItem CTCInventoryMap CTCInventoryQuests CTCInventoryStats CTCInventoryTrade CTCInventoryWeapons CTCPhotojournalCapture CTCQuestCompletionUI CTCQuickAccessMenu CTCTavernGame CTCWeapon CThingBaseDef CThingObjectDef CThingPlayerCreature CWeaponDef CWorld |
| 0x00429A2F | CAnimFilterBase CAnimFilterNoGroup | none |
| 0x005DB2C0 | CAnimComponentCombatComboChain VT | none |
| 0x005DBDA0 | C2DVector CAnimComponentCombatFlourishTargetOffset_Methods | CDataInputStream CMemoryDataInputStream |
| 0x005DBE30 | CEntry InnerAlloc OuterAlloc Pair | none |
| 0x005DEC70 | CAnimComponentBase CAnimComponentMap CAnimComponentTransitionInTime CAnimationEntry CDefString CIVCountedPointeeBase CIVCountedPointer | none |
| 0x005DED00 | CAnimComponentBase CAnimComponentDelayTime CAnimComponentFlags CAnimComponentMap CAnimComponentTransitionInTime CAnimationEntry CDefString CIVCountedPointeeBase CIVCountedPointer | none |
| 0x005DF610 | CAnimComponentTransitionInTime CAnimComponentTransitionInTime_Base | none |
| 0x005DF650 | CAnimComponentDelayTime CAnimComponentDelayTime_Base | none |
| 0x005DF690 | CAnimComponentBase CAnimComponentCombatHandedness CIVCountedPointeeBase | none |
| 0x005DF6B0 | CAnimComponentBase CAnimComponentCombatComboChain CIVCountedPointeeBase | none |
| 0x005DF6D0 | CAnimComponentCombatComboChain CAnimComponentCombatComboChain_Base | none |
| 0x005DF710 | CAnimComponentCombatRecoil CAnimComponentCombatRecoil_Base | none |
| 0x005DF750 | CAnimComponentBase CAnimComponentCombatMisc CIVCountedPointeeBase | none |
| 0x005DF7F0 | CAnimComponentBase CAnimComponentFollowingOnAnim CDefString CIVCountedPointeeBase | none |
| 0x005DF840 | CAnimComponentSetCreatureMode CAnimComponentSetCreatureMode_Base | none |
| 0x005DF890 | CAnimComponentBase CAnimComponentFollowingOnAnimFilter CDefString CIVCountedPointeeBase | none |
| 0x005DF900 | CAnimComponentBase CAnimComponentStrikeResponseAnim CCharString | none |
| 0x005DF930 | CAnimComponentBase CAnimComponentStrikeResponseAnim CCharString CIVCountedPointeeBase | none |
| 0x005DFE90 | CAnimComponentBase CAnimComponentFlags CIVCountedPointeeBase | none |
| 0x005E0030 | CAnimComponentBase CAnimComponentStrikeResponseAnim CCharString CIVCountedPointeeBase | none |
| 0x005E35F0 | CIVCountedPointeeBase CIVCountedPointeeBase_Derived_005e35f0 CListMember_005e3040 | none |
| 0x00739DF0 | CAnimFilterBase CAnimFilterOf3Groups CCharString | none |
| 0x0073E0D0 | CAnimFilterBase CAnimFilterOf3Groups CCRC CCharString CCharStringData | none |
| 0x0073E190 | CAnimFilterBase CCharString CNamedAnimFilter_0073e190 | none |
| 0x0073E1D0 | CAnimFilterOf3Groups CAnimationEntry CCharString CCharStringData CDefString CDefStringTable | none |
| 0x0073E2F0 | CAnimFilterOf3Groups CCharString | none |
| 0x0073E8F0 | CAnimFilterOfGroup CCRC CCharString CCharStringData | none |
| 0x0073EA70 | CAnimFilterOf2Groups CCharString | none |
| 0x00740540 | CAnimFilterBase CAnimFilterOfGroup CCharString | CModeJackOfBladesScream CModeStandBase CRightHandedSet |
| 0x00742930 | CAnimFilterBase CAnimFilterOfGroup CCharString | CDefPointeeBase CDefPointer CModeStandBase CModeThunderLightningStorm CSpecialAbilitiesThunderLightningStormDef vector |
| 0x00743120 | CAnimFilterBase CAnimFilterOfGroup CCharString | CBaseClassNonCopyable CDefPointeeBase CDefPointer CIVCountedPointeeBase CModeBase CModeBriarRoseConcentrate CModeStandBase CResource CTCCreatureModeManager CThing _STLP_alloc_proxy _Vector_base allocator vector |
| 0x00752640 | CAnimFilterBase CAnimFilterNoGroup | CAnimationSet CAppearanceDef CCharString CDefPointer CTCLook CThingCreatureBase |
| 0x00830DD0 | CAnimFilterAnyGroup CAnimFilterBase | CCharString CCreatureSpeedSource CThingAICreature CThingCreatureBase |
| 0x008350D0 | CAnimFilterAnyGroup CAnimFilterBase | none |
| 0x008619C0 | CAnimFilterAnyGroup CAnimFilterBase | CAnimFrameInfo CAnimInit CAnimateThing CAnimationEntry CThingCreatureBase |
| 0x008C36D0 | CAnimFilterBase CAnimFilterOfGroup CCharString | CModeBriarRoseTeleportInvulnerable CModeStandBase |
| 0x008CC280 | CAnimFilterBase CAnimFilterOfGroup CCharString | CBaseIntelligentPointer CIntelligentPointer CModeStandBase CModeStandNamed_008cc280 |
| 0x008E7040 | CAnimFilterBase CAnimFilterNoGroup | CAnimationSet CAttackerIterator CAttackerMap CCombatManager CCombatantInfo CHeroAbilityStatPackage CMeleeCombatAbilityDef CTCCarrying CTCCombat CTCHeroStats CTCWeapon CThing CThingCreatureBase SAttackerNode |
| 0x0090F830 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionListenToStory CAnimFilterBase CAnimFilterOfGroup CAnimFilterSit CAnimationEntry CCRC CCharString CCharStringData CCountBlock CCountedPointer CCreatureActionBase CCreatureAction_SitDown CDefString CDefStringTable CModeSitBase CModeSitListen CThing | none |
| 0x00970610 | CAnimFilterAnyGroup CAnimFilterBase | CAIBrain CCombatDialogueDef CCombatManager CDefPointer CThingCreatureBase CUseCoverView CWorld CombatDialogueManager |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CAnimComponentCombatComboChain.h | FABLE_RETAIL_CANIMCOMPONENTCOMBATCOMBOCHAIN_CTOR_BODY | the default constructor 0x005DF6B0 with its empty body in the class | 0x005DF6D0 |
| engine/CAnimComponentStrikeResponseAnim.h | FABLE_RETAIL_CANIMCOMPONENTSTRIKERESPONSEANIM_CTOR_BODY | the default constructor 0x005DF900 with its empty body in the class | 0x005DF930 |
| engine/CAnimationEntry.h | FABLE_RETAIL_CANIMATIONENTRY_VALUES_CTOR | the declaration of the constructor 0x005DED00 | 0x005DED00 |
| engine/NCreatureMode_CModeSitFloor.h | FABLE_RETAIL_NCREATUREMODE_CMODESITFLOOR_GROUP_CTOR_INLINE | the constructor 0x008AC3C0 with its body in the class | 0x0090F830 |

**The filters.** `CAnimFilterBase` (0x0122FFCC), `CAnimFilterNoGroup` (0x0122FFDC), `CAnimFilterOfGroup` (0x01267568), `CAnimFilterOf3Groups` (0x01267480) and `CAnimFilterAnyGroup` (0x0127261C) have three slots each: `operator()`, `Clone` and the deleting destructor. 0x0073E1D0 is `??RCAnimFilterOf3Groups@@UBE_NABVCAnimationEntry@@@Z` in the three PDBs; the row called it `Accepts`.

**The components.** The ten `Clone` and five `Alloc` functions with free function names take the names of the PDBs (`?Clone@...@@UBEPAVCAnimComponentBase@@XZ`, `?Alloc@...`), and the rows use the shared header of each class (not a plain rename).

**0x005DBE30 is `CAnimComponentFollowingOnAnim::TransferBinaryIn`.** Its eight bytes are `add ecx,8 ; jmp 0x0044FC00`, it is slot 6 of the table 0x01255788, and both PDBs have the name. The row had the name of an allocator function from equal bytes elsewhere.

**0x005E35F0 and 0x005E3040.** 0x005E35F0 is slot 0 of the table 0x01255878, whose RTTI names `CAnimComponentMap`; the row had a made-up class. The destructor of the map in it, 0x005E3040, is that of `CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase>, ...>` in Ego_d.pdb and FableWin.pdb; the row had the name of the destructor of `std::vector`, which has the same bytes. It is now a thin row of the file of 0x005E35F0.

**`~CVectorMap` and `~vector` of the animation components.** Ego_d.pdb and FableWin.pdb have both destructors, Ego_r.pdb has neither. Fable.exe has one function, 0x005E3040, and calls it once, at 0x005E35F6 in the deleting destructor of `CAnimComponentMap`, whose member is the `CVectorMap`. `~vector` has no function of its own in Fable.exe: all ten calls of its loop 0x005E0F00 were read, and the two exit functions of the static maps, 0x01229090 and 0x01229120, have it expanded. Ten landed rows outside the kit hold a copy of `~vector` that nothing in their objects refers to; the compiler leaves it behind when it expands it in `~CVectorMap`: 0x005DD090, 0x005DEB40, 0x005E0C60, 0x005E0CA0, 0x005E0F00, 0x005E29D0, 0x0121AE80, 0x0121AE90, 0x01229090 and 0x01229120. Their files do not change; where one of them destroys the map it calls `~CVectorMap` already. The old name had 0x005E3040 as its only address, so NOHOME_BOOK.tsv has one line for it with that address, and the gate compares each of the ten copies with Fable.exe.

**0x0073E190, the deleting destructor of `CAnimFilterOf3Groups`,** had a made-up class name and is a thin row of the constructor 0x0073E0D0. The file has a small helper of ours that calls the destructor once more, so that the compiler expands it in the deleting destructor as Fable.exe does.

**0x0090F830 `SitDown`** stood on local copies of 18 classes and wrote the made-up classes `CAnimFilterSit` and `CModeSitListen`. They are `CAnimFilterAnyGroup` and `NCreatureMode::CModeSitFloor`: the function stores their tables 0x0127261C and 0x01267BBC. It uses the shared headers now. It expands the constructor `CModeSitFloor(CThing&, const CCharString&)` at 0x0090F897, so engine/NCreatureMode_CModeSitFloor.h has the body of that constructor in the class behind a switch, and its row 0x008AC3C0 is a thin row of this file.

**0x0041E6D3 `NUISystem::CManager::Action`** also wrote the table of `CSurface` (0x0122F84C) with a deleting destructor compiled for size. engine/CSurface.h is now read in speed mode there, and the copy is equal to its home 0x0041C9C0 (36 bytes). Its two used copies of `CDefClassBase::GetSubDef`, for `CObjectAugmentationsDef` (0x0042AF9E) and `CWeaponDef` (0x0042B1A6), differed at HEAD (159 bytes against 162). They take the class name from the inline `StatGetTypeName` of the class now, as their homes do, and are equal to them. `StatGetTypeName` of both classes stands in FableWin.pdb and Ego_d.pdb, not in Ego_r.pdb.

**The throw-shot action.** 0x009551A0, 0x009566C0, 0x009568E0 and 0x00956960 write the 81 slots of the table 0x012944D4 of `CCreatureAction_ThrowShotObject`.

**Shared header.** C_COPYHOMES_1, which is not in the queue, also changes engine/CAnimationEntry.h; the later kit takes the text of the head.

**0x005DF6B0, the default constructor of `CAnimComponentCombatComboChain`, has its body in the class.** Both PDBs mark it as written. Fable.exe has it expanded in `CAnimationEntry::StatRegisterClass` 0x005DD670 and in `Alloc` 0x005DF6D0. In FableWin.pdb it stands behind its first user `StatRegisterClass`, in the group of the class that the compiler makes on demand (constructor, `GetType`, `Alloc`, `StatGetTokenName`, `StatGetType`, deleting destructor, destructor); in Fable.exe the group has the same order (0x005DF690 `Alloc` of `CAnimComponentCombatHandedness`, 0x005DF6B0 the constructor, 0x005DF6C0 `GetType`, 0x005DF6D0 `Alloc`), behind the last ordinary functions of the file. Both expansions are in the source file of the constructor itself, animation_set.obj. So it goes from strong to pick-any, a thin row of `Alloc`. Twelve landed objects held a pick-any copy beside the strong home at HEAD.

**0x005DF900, the default constructor of `CAnimComponentStrikeResponseAnim`, likewise.** Both PDBs mark it as written; Fable.exe has it expanded in `StatRegisterClass` 0x005DD670 and in `Alloc` 0x005DF930, both in the same source file; FableWin.pdb and Fable.exe have it in the group of its class behind `StatRegisterClass` (0x005DF8E0 `Alloc` of `CAnimComponentStrikeSpeedMultiplier`, 0x005DF900 the constructor, 0x005DF920 `GetType`, 0x005DF930 `Alloc`). The object of 0x005DF930 held a pick-any copy beside the strong home at HEAD.

**Why these two constructors are written in the class.** In FableWin.pdb the functions written out in the source file of animation_set.obj stand first, in source order (`Initialise`, `SetDefaultValue`, `Clone`, `TransferBinaryIn` and `TransferBinaryOut` of `CAnimComponentCombatComboChain` are 30 to 34). Functions of class bodies stand behind the first function that uses them. The two constructors stand with `GetType`, `Alloc` and `StatGetType` behind `StatRegisterClass`, function 80.

**Rows outside the kit that call a home of it by another name, as at HEAD.** 0x00742910 calls 0x00742930, 0x008CC260 calls 0x008CC280 and 0x00862EC0 calls 0x008619C0 (the digits of the unnamed namespace) by older names; 0x0070B4D0 has the compiler's second name `??_E` for 0x0041CCE4. The kit does not change what these rows bind. They are noted for a name kit.

**Tests.** No test changes. Every row's test was run with the new text and passes.

**Comments.** Notes on the local model of a row went together with the model.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0041CCE4, 0x0041E6D3, 0x00429A2F, 0x005DEC70, 0x005DED00, 0x005DF610, 0x005DF650, 0x005DF690, 0x005DF6B0, 0x005DF6D0, 0x005DF710, 0x005DF750, 0x005DF7F0, 0x005DF840, 0x005DF890, 0x005DF900, 0x005DF930, 0x005DFE90, 0x005E0030, 0x005E35F0, 0x00739DF0, 0x0073E0D0, 0x0073E190, 0x0073E8F0, 0x0073EA70, 0x00740540, 0x00742930, 0x00743120, 0x00752640, 0x00830DD0, 0x008350D0, 0x008619C0, 0x008C36D0, 0x008CC280, 0x008E7040, 0x0090F830, 0x009551A0, 0x009566C0, 0x009568E0, 0x00956960, 0x00970610.
- Slot names against the homes: all 806 slots of the 23 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x0041E6D3: `??9_List_iterator_base@std@@QBE_NABU01@@Z` (home 0x0041C7C0, 18 bytes)
  - 0x0041E6D3: `??0CPixelFormat@@QAE@JJJJ@Z` (home 0x0041C850, 32 bytes)
  - 0x0041E6D3: `?ReleaseData@?$CCountedPointer@VCTexture@@@@QAEXXZ` (home 0x0041BB30, 44 bytes)
  - 0x0041E6D3: `?DeleteData@?$CCountedPointer@VCTexture@@@@SIXPAX@Z` (home 0x0041BD80, 21 bytes)
  - 0x0041E6D3: `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterf` (home 0x0040F020, 61 bytes)
  - 0x0041E6D3: `?size@?$list@JV?$allocator@J@std@@@std@@QBEIXZ` (home 0x0042B677, 46 bytes)
  - 0x0041E6D3: `?size@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QBEIXZ` (home 0x0042B636, 46 bytes)
  - 0x0041E6D3: `??0?$CCountedPointer@VCTexture@@@@QAE@PAVCTexture@@@Z` (home 0x0041C030, 62 bytes)
  - 0x0041E6D3: `?size@?$list@PAVCList@NUISystem@@V?$allocator@PAVCList@NUISystem@@@std@@@std@@QBEIXZ` (home 0x0042B707, 46 bytes)
  - 0x0041E6D3: `??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$les` (home 0x0042B467, 73 bytes)
  - 0x0041E6D3: `??$_M_insert_dispatch@U?$_List_iterator@PAVCComponent@NUISystem@@U?$_Const_traits@PAVCComponent@NUISystem@@@std@@@std@@@?$list@PAVCComponent` (home 0x0042B4C3, 76 bytes)
  - 0x0041E6D3: `??A?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAEAAVCUIState@NUISystem@@ABK@Z` (home 0x0042D5B1, 87 bytes)
  - 0x0041E6D3: `??1CAction@NUISystem@@QAE@XZ` (home 0x0053FD00, 20 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?_M_incr@_List_iterator_base@std@@QAEXXZ` (home 0x0041C7A0) in 0x0041E6D3
  - `?_M_decr@_List_iterator_base@std@@QAEXXZ` (home 0x0041C7B0) in 0x0041E6D3
  - `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` (home 0x004118C0) in 0x0041E6D3
  - `??_GCTexture@@QAEPAXI@Z` (home 0x0041BB00) in 0x0041E6D3
  - `??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z` (home 0x0042AAB3) in 0x0041E6D3
  - `??1?$CCountedPointer@VCTexture@@@@QAE@XZ` (home 0x0041BC90) in 0x0041E6D3

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0044FC00: 0x0045228F, 0x00465852, 0x007B5740; 0x0129AAF4: 0x00404720, 0x00501D30, 0x005DCF70, 0x00995F50, 0x009EB2C0, 0x009EB590, 0x00A63DB0, 0x00A64230.
0x008CC280 keeps its made-up class name `CModeStandNamed_008cc280`; only the table of its filter member is corrected here.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 57.
- Behaviour tests (`logs/kit_tests.log`): 57 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 57 rows pass, 0 stop.
- Call targets (step 4c): C_ANIMTAB_1: 1996 references, 0 BAD, 0 BAD VALUE, 14 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ANIMTAB_1: 57 rows read, 389 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 57 row objects, 0 clashes; 37 new self names, 65 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 1.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ANIMTAB_1 renamed homes 36 call sites 18 groups to look at 6
- Local classes (`local_models.py`): 57 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 1083 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- Orphan check (step 3d): the old name of 0x005E3040 is defined, and referenced by nothing, in the ten rows named above; each copy was compared with 0x005E3040 and is equal. No other line needed NOHOME_BOOK.tsv.
- Header text (`hdreq.py`): 270 landed rows can reach the changed headers, 0 outside the kit change.
- The rows built are the rows claimed: 57.
- **Selection change (step 7d).** 3 homes, 0x005DF6B0, 0x005DF900, 0x008AC3C0, go from strong to pick-any: 3 with the reason in HOME_CHANGE.tsv (0x005DF6B0, 0x005DF900, 0x008AC3C0).
- Full gate, all steps, on this stage: GATES_PASS on f4901724dc (`logs/land_check.log`).

## Landing

- Queue subject: land: the animation filters and animation components write whole class tables, 57 rows
- Body: The rows of the CAnimFilter classes, of the CAnimComponent classes and of CCreatureAction_ThrowShotObject use the shared headers of their classes, and every class table that they write has the slots and the length of Fable.exe.
