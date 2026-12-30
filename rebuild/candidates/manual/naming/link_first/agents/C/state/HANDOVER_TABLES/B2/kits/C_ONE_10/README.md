# C_ONE_10: 204 addresses get one name each

Account C kit. 177 rows (and 21 thin rows whose text does not change), 2 respelled tests, 19 shared headers (17 with new text, two new) behind 22 switches that are off by default. No own function changes a byte. No new row, no flag change, no new `_<address>` name. Texts, objects and tests are measured on 91c1920314.

Built at 91c1920314, gated at 6731e92a0b.

**On top: open work and what needs reading**

- **OPEN WORK, 128 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"). These are not evidence and not counted as passed: a test on the row's own object is still to be written for each.
- **48 rows change in names only** and keep the old test too (reason "names only"). One row has a test that links its object, respelled with the names: 0x009A60D0; the thin row 0x00560BB0 has a respelled test too.
- **Three homes go from strong to pick-any (HOME_CHANGE.tsv; the MAY lines stand in home_change.py at the head):** 0x008CC280 `~CModeSummonerLightningOrb`, 0x00927DD0 `~CCreatureAction_ShopkeeperPutAway` and 0x009F99C0 `~CProfileTreeEntry`. All three destructors are written by the compiler: FableWin.pdb gives them no source line. The units of 0x008CC180, 0x0084C240 and 0x009F9B30 write them out.
- **68 homes in all are pick-any by their kind** (template members and functions, deleting destructors, and the three above): 0x0044F71B 0x00472B63 0x0085E9C0 0x0085ECF0 0x0086CFF0 0x0086DD20 0x0086DE70 0x0086E070 0x00883320 0x00883C80 0x00884BE0 0x0088CE60 0x0088D130 0x008AEE60 0x008B27D0 0x008B2860 0x008B28F0 0x008B2C60 0x008B2CF0 0x008B2D80 0x008CC260 0x008CC280 0x00913690 0x009137C0 0x00927DD0 0x0098D120 0x0098D320 0x0098D910 0x0098DBE0 0x009AB700 0x009AB750 0x009AC200 0x009AC2B0 0x009AC7A0 0x009B6010 0x009B6F80 0x009BE150 0x009BE190 0x009C6EC0 0x009C7020 0x009C7580 0x009C7760 0x009CAEB0 0x009D3750 0x009D3B90 0x009D3E80 0x009D3ED0 0x009D4070 0x009D4330 0x009D4710 0x009D7FA0 0x009D80E0 0x009E3580 0x009E4830 0x009E48F0 0x009EE7B0 0x009EEBB0 0x009EEF20 0x009F0040 0x009F6D50 0x009F99C0 0x009F9A90 0x009F9B30 0x009F9B80 0x009F9C20 0x00A0A8A0 0x00A35580 0x00BBDCB0.
- **Thin rows of a unit that writes them out:** 0x0044F71B 0x0085ECF0 0x00884BE0 0x008CC260 0x008CC280 0x00927DD0 0x009AC7A0 0x009F0040 0x009F99C0 0x00A0A8A0.
- **Two files as in retail (lib_bank_file.cpp in FableWin.pdb), so that the strong homes stay strong and no pick-any copy stands beside them:** 0x009CC640 (lines 2167-2169, the call operator of `CBankFile::CompareDataOffset`) holds the six sort functions that expand it, and 0x009D2ED0 0x009D2FC0 0x009D3040 0x009D3750 0x009D3B90 0x009D4620 include it; 0x009CC350 with `EntryExists` 0x009CC190 (lines 274-284) holds `GetTotalDataSize` too, and 0x009CC450 includes it. 0x009D3040 and 0x009D3750 keep their flag /Gr; their own functions equal Fable.exe with it.
- **Rows that joined (claimed):** 0x009CC350 0x009CC190 0x009F99C0 0x008B27D0 0x008B2860 0x008B28F0 0x009A60D0 0x00560D00 0x009CC640 0x009D2E40 0x009D1F90 0x009D23A0. Each used or carried an old name of an address of this kit, is an instance over the same type, or stands in one file with a row of the kit.
- **21 thin rows** keep their text; they include a row of the kit, and their objects differ with it. They stand on the builder's `--model` list (model.tsv): 0x0055E040 0x0055E180 0x0055E2C0 0x0055ECB0 0x0055F090 0x0055F140 0x0055F710 0x0055FB80 0x00560920 0x00560BB0 0x00561450 0x005615C0 0x00561980 0x00561DC0 0x005621B0 0x00562E70 0x00563480 0x00569C30 include 0x00560D00; 0x009B9270 includes 0x009B02E0; 0x009CC190 includes 0x009CC350; 0x009E3560 includes 0x009E2E30. In 0x0055F710 the function itself changes one name: it calls `LHHttp2::Open(const std::string&, unsigned short)` 0x0083FB20 by its PDB name (HEAD: `SetConnectionDetails`), a pair of its own in logs/HAND.tsv. The test of 0x00560BB0 names a function of LHHttp2 that has its PDB name now (`Open`) and is respelled. The tests of all 21 pass with the kit's sources.
- **0x008B27D0, 0x008B2860 and 0x008B28F0** joined: `~_Rb_tree` of the three combat sequence maps (HEAD: classes named by an address). Their twins `~map` 0x008B2C60, 0x008B2CF0 and 0x008B2D80 stand in the kit.
- **0x0086D0C0** declares `sort_heap` only; HEAD wrote out a copy under another name that differs from the home 0x0086C890.
- **Used copies that differ from their home, 9 in 4 rows (USED_OK.txt), new ones 0:** each is HEAD's copy, bytes and relocations, and was used at HEAD already (logs/usedeq.txt): 0x009ABDB0 0x009B54E0 0x009D4380 0x009E2E30. The thin row 0x009E3560 has the three of 0x009E2E30, as at HEAD. On the built objects: 12 used copies that differ, 15 at HEAD, none new.
- **176 lines of reloc_bindings.tsv go**, because every row that bound the old name has the real one now.
- **0x009CC640, 0x009D2E40 .. 0x009D48C0** are one family: the sort of the block order of a bank with `CBankFile::CompareDataOffset`, the comparator class that all three PDBs name (names with it in the same files: 10, 21 and 21). The class stands in engine/CBankFile.h now.
- **0x009D1F90 .. 0x009D4710** are the map from a file name to entry indices: its value is `CArray<unsigned long>`, not `std::vector<unsigned long>`: names with `pair<const CCharString, CArray<unsigned long> >` stand in Ego_r.pdb (10 names, egor_pdb_names.tsv), FableWin.pdb (101, fablewin_pdb_names.tsv) and Ego_d.pdb (91, egod_carved_functions.tsv); with `CCharString` and `vector<unsigned long>` there is none in the three.
- **0x006B55A0** is the deleting destructor of `CEnvironmentSpellEffectInterpolator` (it stood under an invented owner): Ego_r.pdb has one class with a `CScreenEffectPriorityStack` at +0x90. A function that no retail code has makes the compiler write it, as at HEAD.
- **0x00970760** reads the height of the mesh from the thing's definition: `CThing` +0x70 is `PBaseDef` and `CThingBaseDef` +0x5C is `MeshHeight`; the old text called that member PhysicsTC.
- **Copies without a home: 803 in 114 rows** (logs/COPY_NOHOME.tsv, with the addresses). Same bytes found in Fable.exe: 388 (no proof of the name); not found: 93; too short to search: 322.
- **6 of these copies differ from another variant of the same name in other landed objects** (5 names, none has a home): `bool CCharString::IsEmpty(void) const` in 0x009A6610; `long CIVCountedPointeeBase::Release(void) const` in 0x00BA95D0; `void std::allocator<std::_List_node<CGraphicBankManager::CGraphicDataBankInfo>>::deallocate(std::_List_node<CGraphicBankManager::CGraphicDataBankInfo>...` in 0x009F8920; `void std::allocator<std::_List_node<CMeshBankManager::CMeshDataBankInfo>>::deallocate(std::_List_node<CMeshBankManager::CMeshDataBankInfo> *, unsigned...` in 0x00A0A650 0x00A0A8A0; `void std::allocator<std::_Rb_tree_node<std::pair<CCharString const, CCharString>>>::deallocate(std::_Rb_tree_node<std::pair<CCharString const, CCharSt...` in 0x009F0040.
- **13 of the 93 names of DESCRIPTIVE.tsv rest on one source**, the binding of a landed caller: 0x00834F90 0x00835560 0x0084F280 0x008F8C00 0x00913690 0x009CAEB0 0x009D3E80 0x009D40B0 0x009D4380 0x009E3580 0x009F9B30 0x00A35430 0x00A3EF00. The others are template instances whose types follow from their users.
- **Unnamed namespaces:** 0x008E8A10, 0x0098D120, 0x0098D320, 0x0098D910, 0x0098DBE0 and 0x00560D00 define or use names of an unnamed namespace: bytes and targets are right, only the number behind `?A0x` follows the compile path (logs/names_here.tsv holds the lines of the trial objects; they are made again from the built objects).
- **Classes and casts:** 55 rows still define classes of their own that a shared header has too and that stood there at HEAD (LOCAL_KEPT.tsv, 266 pairs). No row models a class of a shared header anew, full specialisations included. 10 rows have 15 casts that HEAD's text does not have, from a real class to a local view of the same bytes: 0x00663490 0x008631B0 0x0086B6D0 0x008AEE60 0x008F4320 0x009A6610 0x009FE8E0 0x00A69830 0x00A69ED0 0x00AB6240.
- **New local classes that no shared header has (REVIEW lines of local_models.py):** `CCallResetMFInSubComponent` (0x0084F280), `CIsImposterHit` (0x008E8A10), `CHeightMapInit` (0x008F63C0), `CLoadingMemoryFailureHandler` (0x00B3B240). All four are names of the PDBs; no shared header defines one of them (engine/CEngineResourceManager.h only declares the last by name), so there is no shared class to take. The landed rows that use them have local models too.
- **Inline and size control, each with the difference measured without it:**
  - 0x008F63C0 `forceinline` (FABLE_FORCEINLINE, with its Inline-budget line) for `~CHeightMap`: the deleting destructor 0x008F6DE0 of Fable.exe has the body in place (61 bytes); with a plain inline the copy here calls it (30 bytes).
  - 0x00472B63 optimize("y", on) at the end of the unit, between `#ifdef _MSC_VER` and `#endif`: without it the copies at the end of the unit keep a frame that their homes have not.
  - 0x008B2C60 0x008B2CF0 0x008B2D80 0x0098DBE0 0x009AC200 0x009B6F80 0x009D4710, landed switch FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR: without it `~map` calls `~_Rb_tree`, which Fable.exe has in place.
  - 0x009AB2F0 0x009D40B0, landed switch FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS: without it the copy of `less<CCharString>` differs from its home 0x0042AAB3.
  - 0x008EE790, landed switch FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE (noinline): without it the own function differs; the text had `auto_inline(off)` round the same body.
  - 0x0090B8E0, landed switch FABLE_RETAIL_STLP_LIST_REMOVE_NOINLINE (noinline): without it the own function is not written out under its name.
- **0x008D87C0 +0x30 is `CCharString::NullChar` now** (0x0129AAF4, TEXT_SITE.tsv), as in Fable.exe; HEAD had the literal "" there. The literal of `SetGroupInline("")` stays: it is another address, 0x0122D70E.
- **0x00BA95D0 stands on the shared headers now**, as its landed sibling 0x00BA9830: engine/CGraphicDataBank.h with the real `ETextureType`, CGraphicInfo.h, CGraphicInfoFrame.h, C3DMeshMaterial.h, CEnginePrimitiveManagerMeshBase.h and CEnginePrimitiveRenderer.h; no local class and no cast is left.
- **C_NMIX_24, C_ONE_08, C_ONE_09, C_WCURE_13, C_NENGINE_1, C_NIPT2_2 C_NTEXT_1 and C_NHARD_2 are in the head this kit is made on.** No trial object carries a name that one of these kits retired (oldcallee.py, retired names: C_NENGINE_1 94, C_NHARD_2 83, C_NIPT2_2 81, C_NMIX_24 71, C_NTEXT_1 111, C_ONE_08 244, C_ONE_09 252, C_WCURE_13 0; 0 found).
- debtname.py: 19 copies that differ from their home, all with the bytes and the relocation names of HEAD. usednow.py: 0 new.

## 1. What changes

124 functions take another name; the other rows only call by better names. The names are shortened (no `class`, no allocator).

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0044F71B | `void * CTCNoiseDef::ScalarDeletingDestructor(unsigned int)` | `void * CTCNoiseDef::`scalar deleting dtor'(unsigned int)` | PDB |
| 0x006B55A0 | `void * COwner_006b55a0::`scalar deleting dtor'(unsigned int)` | `void * CEnvironmentSpellEffectInterpolator::`scalar deleting dtor'(unsigned int)` | PDB |
| 0x0084D270 | `CBase * CBaseInit::AllocMain(CGameCameraManager *, CDefPointer_CCameraModeDef &)` | `NCameraModes::CBase * NCameraModes::CBaseInit::AllocMain(CGameCameraManager &, CDefPointer<CCameraModeDef const> const &) const` | PDB |
| 0x0084F280 | `NShape::CCallShapeSlot1 std::for_each<CCountedPointer<NShape::CShape> const *, NShape::CCallShapeSlot1>(CCountedPointer<NShape::CShape> const *, CCoun...` | `NCameraModes::CCallResetMFInSubComponent std::for_each<CCountedPointer<NCameraModes::CSubComponentBase> *, NCameraModes::CCallResetMFInSubComponent>(C...` | descriptive: one-source:caller-binding |
| 0x0085E9C0 | `void CRetailVector_0085e9c0::Destroy_CRetailVector_0085e9c0(void)` | `void std::vector<std::vector<NThingMap::CThingMapCell>>::_M_clear(void)` | descriptive: best-evidence:header-template-instance |
| 0x0085ECF0 | `void * CThingMap::ScalarDeletingDestructor(unsigned int)` | `void * NThingMap::CThingMap::`scalar deleting dtor'(unsigned int)` | PDB |
| 0x008631B0 | `void CCreatureInteraction::RemoveCreature(CThingCreatureBase *)` | `void CCreatureInteraction::RemoveParticipant(CThingCreatureBase &)` | PDB |
| 0x00863750 | `CTrackedState_00863750::CTrackedState_00863750(void *)` | `CThingBodyReorienter::CThingBodyReorienter(CThing &)` | PDB |
| 0x0086B210 | `void GFWriteVectorMapMemDump<CRandomAppearanceMorph::CTextureMorph, unsigned long, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTexture...` | `void GFWriteVectorMapMemDump<CRandomAppearanceMorph::CTextureMorph, unsigned long, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTexture...` | PDB |
| 0x0086CFF0 | `void FinalInsertionSort_SElement12_0086cff0(SElement12 *, SElement12 *, SCompare)` | `void std::__final_insertion_sort<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> *, CKeyPairCompareLess<unsigned long, CRandomAppearan...` | descriptive: best-evidence:header-template-instance |
| 0x0086DA30 | `void FableSort_0086da30::__introsort_loop<FableSort_0086da30::pair<unsigned int, FableSort_0086da30::pair<unsigned int, unsigned int>>, FableSort_0086...` | `void std::__introsort_loop<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> *, std::pair<unsigned long, CRandomAppearanceMorph::CTextur...` | descriptive: best-evidence:header-template-instance |
| 0x0086DD20 | `void Sort_SElement12_0086dd20(SElement12 *, SElement12 *, SCompare)` | `void std::sort<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> *, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureM...` | descriptive: best-evidence:header-template-instance |
| 0x0086DE70 | `void CVectorMap_T_12_0086de70::Sort(void)` | `void CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph>>::Sort...` | PDB |
| 0x0086E070 | `void OnInitialActivate(CTCVillage *)` | `void CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph>>::Upda...` | PDB |
| 0x00878B00 | `void CTimedState_00878b00::ResetDuration(void)` | `void NCameraModes::CProjectileWeapon::SetShotFired(void)` | PDB |
| 0x00883320 | `std::list_T_00883320::~list_T_00883320(void)` | `std::_List_base<NScreenEffect::CScreenEffectPriorityStack::CDisplacementMonochromeEffectColourEntry>::~_List_base<NScreenEffect::CScreenEffectPriority...` | descriptive: best-evidence:header-template-instance |
| 0x00883C80 | `std::list_T_00883c80::~list_T_00883c80(void)` | `std::list<NScreenEffect::CScreenEffectPriorityStack::CDisplacementMonochromeEffectColourEntry>::~list<NScreenEffect::CScreenEffectPriorityStack::CDisp...` | PDB |
| 0x00884BE0 | `void * CScreenEffectPriorityStack::ScalarDeletingDestructor(unsigned int)` | `void * NScreenEffect::CScreenEffectPriorityStack::`scalar deleting dtor'(unsigned int)` | PDB |
| 0x0088C780 | `void std::__unguarded_linear_insert<SKeyedPair *, SKeyedPair, SKeyGreater>(SKeyedPair *, SKeyedPair, SKeyGreater)` | `void std::__unguarded_linear_insert<std::pair<long, CAIStateGroupBase *> *, std::pair<long, CAIStateGroupBase *>, CKeyPairCompareGreater<long, CAIStat...` | descriptive: best-evidence:header-template-instance |
| 0x0088C9D0 | `void std::__unguarded_insertion_sort_aux<SKeyedPair *, SKeyedPair, SKeyGreater>(SKeyedPair *, SKeyedPair *, SKeyedPair *, SKeyGreater)` | `void std::__unguarded_insertion_sort_aux<std::pair<long, CAIStateGroupBase *> *, std::pair<long, CAIStateGroupBase *>, CKeyPairCompareGreater<long, CA...` | descriptive: best-evidence:header-template-instance |
| 0x0088CE60 | `void InsertionSort_SElement8_0088ce60(SElement8 *, SElement8 *, SCompare)` | `void std::__insertion_sort<std::pair<long, CAIStateGroupBase *> *, CKeyPairCompareGreater<long, CAIStateGroupBase *>>(std::pair<long, CAIStateGroupBas...` | descriptive: best-evidence:header-template-instance |
| 0x0088D130 | `void Sort_SElement8_0088d130(SElement8 *, SElement8 *, SCompare)` | `void std::sort<std::pair<long, CAIStateGroupBase *> *, CKeyPairCompareGreater<long, CAIStateGroupBase *>>(std::pair<long, CAIStateGroupBase *> *, std:...` | descriptive: best-evidence:header-template-instance |
| 0x008AEE60 | `bool CDefinitionManager::GetDef_008aee60(CCharString const &, CDefPointer<CDefClassBase const> &)` | `bool CDefinitionManager::GetDef<CCombatDialogueDef>(CCharString const &, CDefPointer<CCombatDialogueDef const> *) const` | PDB |
| 0x008B27D0 | `CRetailTree_erase008b1d40::~CRetailTree_erase008b1d40(void)` | `std::_Rb_tree<ECombatSequenceIsValidType, std::pair<ECombatSequenceIsValidType const, bool (__fastcall *)(CThingCreatureBase const &, CThingCreatureBa...` | descriptive: best-evidence:header-template-instance |
| 0x008B2860 | `CRetailTree_erase008b1d80::~CRetailTree_erase008b1d80(void)` | `std::_Rb_tree<ECombatSequenceOnStartModuleType, std::pair<ECombatSequenceOnStartModuleType const, void (__fastcall *)(CThingCreatureBase &, CThingCrea...` | descriptive: best-evidence:header-template-instance |
| 0x008B28F0 | `CRetailTree_erase008b1dc0::~CRetailTree_erase008b1dc0(void)` | `std::_Rb_tree<ECombatSequenceOnStopModuleType, std::pair<ECombatSequenceOnStopModuleType const, void (__fastcall *)(CThingCreatureBase &, CThingCreatu...` | descriptive: best-evidence:header-template-instance |
| 0x008B2C60 | `CRetailTree_erase008b1d40::~CRetailTree_erase008b1d40(void)` | `std::map<ECombatSequenceIsValidType, bool (__fastcall *)(CThingCreatureBase const &, CThingCreatureBase const &), std::less<ECombatSequenceIsValidType...` | PDB |
| 0x008B2CF0 | `CRetailTree_erase008b1d80::~CRetailTree_erase008b1d80(void)` | `std::map<ECombatSequenceOnStartModuleType, void (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &), std::less<ECombatSequenceOnStartModuleType...` | PDB |
| 0x008B2D80 | `CRetailTree_erase008b1dc0::~CRetailTree_erase008b1dc0(void)` | `std::map<ECombatSequenceOnStopModuleType, void (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &), std::less<ECombatSequenceOnStopModuleType>>...` | PDB |
| 0x008CC260 | `void * CModeSummonerLightningOrb_scalar_deleting_destructor(CModeSummonerLightningOrb *, int, unsigned int)` | `void * NCreatureMode::CModeSummonerLightningOrb::`scalar deleting dtor'(unsigned int)` | PDB |
| 0x008CC280 | `CModeStandNamed_008cc280::~CModeStandNamed_008cc280(void)` | `NCreatureMode::CModeSummonerLightningOrb::~CModeSummonerLightningOrb(void)` | PDB |
| 0x008D4F80 | `bool CTCEntityEventsMethods::HasEvent<CFilter_Bind3<NEntityEvents::CIsEventOfType, NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsEventCreated...` | `bool CTCEntityEvents::HasEvent<CFilter_Bind3<NEntityEvents::CIsEventOfType, NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsEventCreatedBeforeO...` | PDB |
| 0x008E89D0 | `bool CTCEntityEventsMethods::HasEvent<NEntityEvents::CIsEventOfType>(NEntityEvents::CIsEventOfType const &) const` | `bool CTCEntityEvents::HasEvent<NEntityEvents::CIsEventOfType>(NEntityEvents::CIsEventOfType const &) const` | PDB |
| 0x008E8A10 | `bool CAIStateGroup_VersusScorpionKing_Methods::FindChargeEvent(CIntelligentPointer<CThing> const &)` | `bool `anonymous namespace'::CIsImposterHit::operator()(CIntelligentPointer<CThing> const &) const` | PDB |
| 0x008EE890 | `std::_Rb_tree_iterator<std::pair<long const, CBlendedParticleEffectSet>, std::_Const_traits<std::pair<long const, CBlendedParticleEffectSet>>> std::_R...` | `std::_Rb_tree_iterator<std::pair<long const, CBlendedParticleEffectSet>, std::_Const_traits<std::pair<long const, CBlendedParticleEffectSet>>> std::_R...` | descriptive: best-evidence:header-template-instance |
| 0x008F63C0 | `CHeightMap::CHeightMap(CWorld *, CMap *, SHeightMapSize const &)` | `CHeightMap::CHeightMap(CWorld &, CMap &, CHeightMapInit const &)` | PDB |
| 0x008F8C00 | `bool LSocket::Attach(unsigned int, sockaddr_in const &, sockaddr_in const &)` | `bool LHNetworkLib::LSocket::Attach(unsigned int, sockaddr_in const &, sockaddr_in const &)` | descriptive: one-source:caller-binding |
| 0x008F8EA0 | `bool LSocket::Accept(LSocket &)` | `bool LHNetworkLib::LSocket::Accept(LHNetworkLib::LSocket &)` | PDB |
| 0x0090AC50 | `LSocket * LSocketServer::GetAcceptedConnectionsOnSocket(void)` | `LHNetworkLib::LSocket * LHNetworkLib::LSocketServer::GetAcceptedConnectionsOnSocket(void)` | PDB |
| 0x0090B450 | `bool LSocketServer::CheckForAcceptedConnectionsOnSocket(void)` | `bool LHNetworkLib::LSocketServer::CheckForAcceptedConnectionsOnSocket(void)` | PDB |
| 0x0090B8E0 | `void std::list<LSocket *>::remove(LSocket *const &)` | `void std::list<LHNetworkLib::LSocket *>::remove(LHNetworkLib::LSocket *const &)` | PDB |
| 0x00913690 | `void FreeBufferArray(void **, void **)` | `void std::_Deque_base<CBezierCurve>::_M_destroy_nodes(CBezierCurve **, CBezierCurve **)` | descriptive: one-source:caller-binding |
| 0x009137C0 | `void T::dtor_009137c0(void)` | `std::_Deque_base<CBezierCurve>::~_Deque_base<CBezierCurve>(void)` | descriptive: best-evidence:header-template-instance |
| 0x00914AA0 | `bool CThingSearchToolsMethods::GetPFirstThing<CFilter_Bind2<CThingFilter_IsNot, CThingFilter_IsChild>, CThingAICreature>(CFilter_Bind2<CThingFilter_Is...` | `bool CThingSearchTools::GetPFirstThing<CFilter_Bind2<CThingFilter_IsNot, CThingFilter_IsChild>, CThingAICreature>(CFilter_Bind2<CThingFilter_IsNot, CT...` | PDB |
| 0x00927DD0 | `void DestVal_A8_D(Obj *, void *)` | `CCreatureAction_ShopkeeperPutAway::~CCreatureAction_ShopkeeperPutAway(void)` | PDB |
| 0x00970760 | `bool CAIStateGroup_CreatureUseCoverBase_Methods::IsLowCover(CThingCalls *)` | `bool CAIStateGroup_CreatureUseCoverBase::IsLowCover(CThing const &) const` | PDB |
| 0x00970930 | `bool CAIStateGroupCreatureUseCoverBaseMethods::GetHiddenCoverPos(C3DVector &, CThing *)` | `bool CAIStateGroup_CreatureUseCoverBase::GetHiddenCoverPos(C3DVector &, CThing const &)` | PDB |
| 0x0098D120 | `void CRetailTree_erase0098d120::Erase(CRetailTree_erase0098d120::node *)` | `void std::_Rb_tree<std::pair<CCharString, CCharString>, std::pair<std::pair<CCharString, CCharString> const, `anonymous namespace'::CInitialisedValue<...` | descriptive: best-evidence:header-template-instance |
| 0x0098D320 | `void clear_0098d320(CTCCarryable *)` | `void std::_Rb_tree<std::pair<CCharString, CCharString>, std::pair<std::pair<CCharString, CCharString> const, `anonymous namespace'::CInitialisedValue<...` | descriptive: best-evidence:header-template-instance |
| 0x0098D910 | `CRetailTree_erase0098d120::~CRetailTree_erase0098d120(void)` | `std::_Rb_tree<std::pair<CCharString, CCharString>, std::pair<std::pair<CCharString, CCharString> const, `anonymous namespace'::CInitialisedValue<unsig...` | descriptive: best-evidence:header-template-instance |
| 0x0098DBE0 | `CRetailTree_erase0098d120::~CRetailTree_erase0098d120(void)` | `std::map<std::pair<CCharString, CCharString>, `anonymous namespace'::CInitialisedValue<unsigned long, 0>, std::less<std::pair<CCharString, CCharString...` | descriptive: best-evidence:header-template-instance |
| 0x009950F0 | `C3DVector CDataInputStreamReader::Read3DVector(void)` | `C3DVector CDataInputStream::Read3DVector(void)` | PDB |
| 0x009964E0 | `void CDataInputStreamReader::ReadWithChunking(CDataOutputStream &, unsigned long)` | `void CDataInputStream::CopyTo(CDataOutputStream &, unsigned long)` | PDB |
| 0x00996970 | `void CCallWithSelf_Retail::CallWithSelf(CCallTarget_009964e0 *, void *)` | `void CDataOutputStream::CopyFrom(CDataInputStream &, unsigned long)` | PDB |
| 0x009A6610 | `long CSystemManager::Initialise(CSystemManagerInit const &)` | `ESystemCode CSystemManager::Initialise(CSystemManagerInit const *)` | PDB |
| 0x009AB2F0 | `std::_Rb_tree_iterator<std::pair<CCharString const, CCharString>> std::_Rb_tree<CCharString, std::pair<CCharString const, CCharString>, std::_Select1s...` | `std::_Rb_tree_iterator<std::pair<CCharString const, CCharString>, std::_Nonconst_traits<std::pair<CCharString const, CCharString>>> std::_Rb_tree<CCha...` | descriptive: best-evidence:header-template-instance |
| 0x009AB700 | `CRetailTree_erase009aa7c0::~CRetailTree_erase009aa7c0(void)` | `std::_Rb_tree<CCharString, std::pair<CCharString const, CBankFileManager::CBankInfo>, std::_Select1st<std::pair<CCharString const, CBankFileManager::C...` | descriptive: best-evidence:header-template-instance |
| 0x009AB750 | `std::list_T_009ab750::~list_T_009ab750(void)` | `std::_List_base<CCountedPointer<NBankFileManager::CRetailBank>>::~_List_base<CCountedPointer<NBankFileManager::CRetailBank>>(void)` | descriptive: best-evidence:header-template-instance |
| 0x009AC200 | `CRetailTree_erase009aa7c0::~CRetailTree_erase009aa7c0(void)` | `std::map<CCharString, CBankFileManager::CBankInfo, std::less<CCharString>>::~map<CCharString, CBankFileManager::CBankInfo, std::less<CCharString>>(void)` | PDB |
| 0x009AC2B0 | `std::list_T_009ac2b0::~list_T_009ac2b0(void)` | `std::list<CCountedPointer<NBankFileManager::CRetailBank>>::~list<CCountedPointer<NBankFileManager::CRetailBank>>(void)` | PDB |
| 0x009AC7A0 | `void * CRetailBank_scalar_deleting_destructor(CRetailBank *, int, unsigned int)` | `void * NBankFileManager::CRetailBank::`scalar deleting dtor'(unsigned int)` | PDB |
| 0x009B6010 | `CRetailTree_erase009b40f0::~CRetailTree_erase009b40f0(void)` | `std::_Rb_tree<unsigned long, std::pair<unsigned long const, CDefPointer<CDefClassBase>>, std::_Select1st<std::pair<unsigned long const, CDefPointer<CD...` | descriptive: best-evidence:header-template-instance |
| 0x009B6F80 | `CRetailTree_erase009b40f0::~CRetailTree_erase009b40f0(void)` | `std::map<unsigned long, CDefPointer<CDefClassBase>, std::less<unsigned long>>::~map<unsigned long, CDefPointer<CDefClassBase>, std::less<unsigned long...` | PDB |
| 0x009BE150 | `std::list_T_009be150::~list_T_009be150(void)` | `std::_List_base<CSubTitle>::~_List_base<CSubTitle>(void)` | descriptive: best-evidence:header-template-instance |
| 0x009BE190 | `std::list_T_009be190::~list_T_009be190(void)` | `std::list<CSubTitle>::~list<CSubTitle>(void)` | PDB |
| 0x009C6EC0 | `std::list_T_009c6ec0::~list_T_009c6ec0(void)` | `std::_List_base<CCountedPointer<CFileInstaller::CFileInfo const>>::~_List_base<CCountedPointer<CFileInstaller::CFileInfo const>>(void)` | descriptive: best-evidence:header-template-instance |
| 0x009C7020 | `std::list_T_009c7020::~list_T_009c7020(void)` | `std::list<CCountedPointer<CFileInstaller::CFileInfo const>>::~list<CCountedPointer<CFileInstaller::CFileInfo const>>(void)` | PDB |
| 0x009C72B0 | `CActiveFile::CActiveFile(CActiveFile const &)` | `CFileInstaller::CActiveFile::CActiveFile(CFileInstaller::CActiveFile const &)` | PDB |
| 0x009C7580 | `std::list_T_009c7580::~list_T_009c7580(void)` | `std::_List_base<CFileInstaller::CActiveFile>::~_List_base<CFileInstaller::CActiveFile>(void)` | descriptive: best-evidence:header-template-instance |
| 0x009C7760 | `std::list_T_009c7760::~list_T_009c7760(void)` | `std::list<CFileInstaller::CActiveFile>::~list<CFileInstaller::CActiveFile>(void)` | PDB |
| 0x009CAEB0 | `void CRetailVector_009caeb0::Resize_CRetailVector_009caeb0(unsigned long, long const &)` | `void std::vector<NGameText::CDataBankEntry *>::resize(unsigned int, NGameText::CDataBankEntry *const &)` | descriptive: one-source:caller-binding |
| 0x009CC450 | `unsigned long CBankFile_Retail::GetTotalDataSize(void) const` | `unsigned long CBankFile::GetTotalDataSize(void) const` | PDB |
| 0x009CC4C0 | `unsigned long CBankFile_Retail::GetUnusedSpace(void)` | `unsigned long CBankFile::GetUnusedSpace(void) const` | PDB |
| 0x009CC640 | `bool CompareDataOffset::operator()(unsigned long, unsigned long)` | `bool CBankFile::CompareDataOffset::operator()(unsigned long, unsigned long)` | PDB |
| 0x009D0630 | `void CPackedBlockAllocator::RebuildFreeList(void)` | `void CBankFile::InitBlockOrder(void)` | PDB |
| 0x009D0EF0 | `unsigned long CBankFile_Retail::FindEmptyBlockOffset(unsigned long)` | `unsigned long CBankFile::FindEmptyBlockOffset(unsigned long)` | PDB |
| 0x009D0FC0 | `unsigned long CBankFile_Retail::GetAllocatedBlockSize(unsigned long)` | `unsigned long CBankFile::GetAllocatedBlockSize(unsigned long)` | PDB |
| 0x009D1F90 | `std::_Rb_tree_iterator<std::pair<CCharString const, std::vector<unsigned long>>, std::_Nonconst_traits<std::pair<CCharString const, std::vector<unsign...` | `std::_Rb_tree_iterator<std::pair<CCharString const, CArray<unsigned long>>, std::_Nonconst_traits<std::pair<CCharString const, CArray<unsigned long>>>...` | descriptive: best-evidence:header-template-instance |
| 0x009D23A0 | `std::_Rb_tree_iterator<std::pair<CCharString const, std::vector<unsigned long>>, std::_Nonconst_traits<std::pair<CCharString const, std::vector<unsign...` | `std::_Rb_tree_iterator<std::pair<CCharString const, CArray<unsigned long>>, std::_Nonconst_traits<std::pair<CCharString const, CArray<unsigned long>>>...` | descriptive: best-evidence:header-template-instance |
| 0x009D2E40 | `unsigned long const & std::__median<unsigned long, CompareDataOffset>(unsigned long const &, unsigned long const &, unsigned long const &, CompareData...` | `unsigned long const & std::__median<unsigned long, CBankFile::CompareDataOffset>(unsigned long const &, unsigned long const &, unsigned long const &, ...` | descriptive: best-evidence:header-template-instance |
| 0x009D2ED0 | `unsigned long * __unguarded_partition<unsigned long *, unsigned long, CompareDataOffset>(unsigned long *, unsigned long *, unsigned long, CompareDataO...` | `unsigned long * std::__unguarded_partition<unsigned long *, unsigned long, CBankFile::CompareDataOffset>(unsigned long *, unsigned long *, unsigned lo...` | descriptive: best-evidence:header-template-instance |
| 0x009D2FC0 | `void __unguarded_linear_insert<unsigned long *, unsigned long, CEntryDataOffsetLess>(unsigned long *, unsigned long, CEntryDataOffsetLess)` | `void std::__unguarded_linear_insert<unsigned long *, unsigned long, CBankFile::CompareDataOffset>(unsigned long *, unsigned long, CBankFile::CompareDa...` | descriptive: best-evidence:header-template-instance |
| 0x009D3040 | `void N009d3040::_Push_heap<unsigned long *, int, unsigned long, N009d3040::CompareDataOffset>(unsigned long *, int, int, unsigned long, N009d3040::Com...` | `void std::__push_heap<unsigned long *, int, unsigned long, CBankFile::CompareDataOffset>(unsigned long *, int, int, unsigned long, CBankFile::CompareD...` | descriptive: best-evidence:header-template-instance |
| 0x009D3750 | `void FableHeap_009d3750::_Adjust_heap(unsigned long *, long, long, unsigned long, FableHeap_009d3750::CompareDataOffset)` | `void std::__adjust_heap<unsigned long *, int, unsigned long, CBankFile::CompareDataOffset>(unsigned long *, int, int, unsigned long, CBankFile::Compar...` | descriptive: best-evidence:header-template-instance |
| 0x009D3B90 | `void __insertion_sort(unsigned long *, unsigned long *, CompareDataOffset)` | `void std::__insertion_sort<unsigned long *, CBankFile::CompareDataOffset>(unsigned long *, unsigned long *, CBankFile::CompareDataOffset)` | descriptive: best-evidence:header-template-instance |
| 0x009D3E80 | `void CRetailTree_erase009d3e80::Erase(CRetailTree_erase009d3e80::node *)` | `void std::_Rb_tree<CCharString, std::pair<CCharString const, CArray<unsigned long>>, std::_Select1st<std::pair<CCharString const, CArray<unsigned long...` | descriptive: one-source:caller-binding |
| 0x009D3ED0 | `void __final_insertion_sort(unsigned long *, unsigned long *, CompareDataOffset)` | `void std::__final_insertion_sort<unsigned long *, CBankFile::CompareDataOffset>(unsigned long *, unsigned long *, CBankFile::CompareDataOffset)` | descriptive: best-evidence:header-template-instance |
| 0x009D4070 | `void clear_009d4070(CTCCarryable *)` | `void std::_Rb_tree<CCharString, std::pair<CCharString const, CArray<unsigned long>>, std::_Select1st<std::pair<CCharString const, CArray<unsigned long...` | descriptive: best-evidence:header-template-instance |
| 0x009D40B0 | `std::_Rb_tree_iterator<std::pair<CCharString const, std::vector<unsigned long>>> std::_Rb_tree<CCharString, std::pair<CCharString const, std::vector<u...` | `std::_Rb_tree_iterator<std::pair<CCharString const, CArray<unsigned long>>, std::_Nonconst_traits<std::pair<CCharString const, CArray<unsigned long>>>...` | descriptive: one-source:caller-binding |
| 0x009D41B0 | `std::pair<std::_Rb_tree_iterator<std::pair<CCharString const, std::vector<unsigned long>>, std::_Nonconst_traits<std::pair<CCharString const, std::vec...` | `std::pair<std::_Rb_tree_iterator<std::pair<CCharString const, CArray<unsigned long>>, std::_Nonconst_traits<std::pair<CCharString const, CArray<unsign...` | descriptive: best-evidence:header-template-instance |
| 0x009D42B0 | `void std::sort_heap<unsigned long *, CompareDataOffset>(unsigned long *, unsigned long *, CompareDataOffset)` | `void std::sort_heap<unsigned long *, CBankFile::CompareDataOffset>(unsigned long *, unsigned long *, CBankFile::CompareDataOffset)` | PDB |
| 0x009D4330 | `CRetailTree_erase009d3e80::~CRetailTree_erase009d3e80(void)` | `std::_Rb_tree<CCharString, std::pair<CCharString const, CArray<unsigned long>>, std::_Select1st<std::pair<CCharString const, CArray<unsigned long>>>, ...` | descriptive: best-evidence:header-template-instance |
| 0x009D4380 | `std::_Rb_tree_iterator<std::pair<CCharString const, std::vector<unsigned long>>, std::_Nonconst_traits<std::pair<CCharString const, std::vector<unsign...` | `std::_Rb_tree_iterator<std::pair<CCharString const, CArray<unsigned long>>, std::_Nonconst_traits<std::pair<CCharString const, CArray<unsigned long>>>...` | descriptive: one-source:caller-binding |
| 0x009D4620 | `void std::__partial_sort<unsigned long *, unsigned long, CompareDataOffset>(unsigned long *, unsigned long *, unsigned long *, unsigned long *, Compar...` | `void std::__partial_sort<unsigned long *, unsigned long, CBankFile::CompareDataOffset>(unsigned long *, unsigned long *, unsigned long *, unsigned lon...` | descriptive: best-evidence:header-template-instance |
| 0x009D4710 | `CRetailTree_erase009d3e80::~CRetailTree_erase009d3e80(void)` | `std::map<CCharString, CArray<unsigned long>, std::less<CCharString>>::~map<CCharString, CArray<unsigned long>, std::less<CCharString>>(void)` | PDB |
| 0x009D48C0 | `void std::__introsort_loop<unsigned long *, unsigned long, int, CompareDataOffset>(unsigned long *, unsigned long *, unsigned long *, int, CompareData...` | `void std::__introsort_loop<unsigned long *, unsigned long, int, CBankFile::CompareDataOffset>(unsigned long *, unsigned long *, unsigned long *, int, ...` | descriptive: best-evidence:header-template-instance |
| 0x009D7FA0 | `std::list_T_009d7fa0::~list_T_009d7fa0(void)` | `std::_List_base<CCountedPointer<CBankFileAsyncData>>::~_List_base<CCountedPointer<CBankFileAsyncData>>(void)` | descriptive: best-evidence:header-template-instance |
| 0x009D80E0 | `std::list_T_009d80e0::~list_T_009d80e0(void)` | `std::list<CCountedPointer<CBankFileAsyncData>>::~list<CCountedPointer<CBankFileAsyncData>>(void)` | PDB |
| 0x009E3580 | `void CRetailVector_009e3580::Resize_CRetailVector_009e3580(unsigned long, long const &)` | `void std::vector<CVertexBufferWin32 *>::resize(unsigned int, CVertexBufferWin32 *const &)` | descriptive: one-source:caller-binding |
| 0x009E4470 | `void JoystickNative::ProcessMaintainedEvents(CInputEvent const *)` | `void CJoystick::ProcessMaintainedEvents(CInputEvent const *)` | PDB |
| 0x009E4830 | `std::list_T_009e4830::~list_T_009e4830(void)` | `std::_List_base<CMaintainedEvent>::~_List_base<CMaintainedEvent>(void)` | descriptive: best-evidence:header-template-instance |
| 0x009E48F0 | `std::list_T_009e48f0::~list_T_009e48f0(void)` | `std::list<CMaintainedEvent>::~list<CMaintainedEvent>(void)` | PDB |
| 0x009EE7B0 | `void CRetailList_009ee7b0::clear_CRetailList_009ee7b0(void)` | `void std::_List_base<CConsoleCommandLine>::clear(void)` | descriptive: best-evidence:header-template-instance |
| 0x009EEBB0 | `std::list_T_009eebb0::~list_T_009eebb0(void)` | `std::_List_base<CConsoleCommandLine>::~_List_base<CConsoleCommandLine>(void)` | descriptive: best-evidence:header-template-instance |
| 0x009EEF20 | `std::list_T_009eef20::~list_T_009eef20(void)` | `std::list<CConsoleCommandLine>::~list<CConsoleCommandLine>(void)` | PDB |
| 0x009F0040 | `void * CConsole_scalar_deleting_destructor(CConsole *, int, unsigned int)` | `void * CConsole::`scalar deleting dtor'(unsigned int)` | PDB |
| 0x009F1870 | `long CGameEventReader::InitFromCompressedBuffer(unsigned char const *)` | `long CGameEvent::InitFromCompressedBuffer(unsigned char const *)` | PDB |
| 0x009F3220 | `C2DVector CopyC2DVector(C2DVector const &, long)` | `C2DExtentsI CSurface::GetNextValidDimensions(C2DExtentsI const &, CPixelFormat const &)` | PDB |
| 0x009F6D50 | `void CRetailVector_CInputEvent::PushBack_CInputEvent_009f6d50(CInputEvent const &)` | `void std::vector<CInputEvent>::push_back(CInputEvent const &)` | PDB |
| 0x009F8920 | `std::_List_iterator<CGraphicBankManager::CGraphicDataBankInfo> std::list<CGraphicBankManager::CGraphicDataBankInfo>::erase(std::_List_iterator<CGraphi...` | `std::_List_iterator<CGraphicBankManager::CGraphicDataBankInfo, std::_Nonconst_traits<CGraphicBankManager::CGraphicDataBankInfo>> std::list<CGraphicBan...` | descriptive: best-evidence:header-template-instance |
| 0x009F9A90 | `void N009f9a90::_Construct(N009f9a90::CProfileTreeEntry *, N009f9a90::CProfileTreeEntry const &)` | `void std::_Construct<CProfileManager::CProfileTreeEntry, CProfileManager::CProfileTreeEntry>(CProfileManager::CProfileTreeEntry *, CProfileManager::CP...` | descriptive: best-evidence:header-template-instance |
| 0x009F9B30 | `void CRetailList_009f9b30::Clear(void)` | `void std::_List_base<CProfileManager::CProfileTreeEntry>::clear(void)` | descriptive: one-source:caller-binding |
| 0x009F9B80 | `std::list_T_009f9b80::~list_T_009f9b80(void)` | `std::_List_base<CProfileManager::CProfileTreeEntry>::~_List_base<CProfileManager::CProfileTreeEntry>(void)` | descriptive: best-evidence:header-template-instance |
| 0x009F9C20 | `std::list_T_009f9c20::~list_T_009f9c20(void)` | `std::list<CProfileManager::CProfileTreeEntry>::~list<CProfileManager::CProfileTreeEntry>(void)` | PDB |
| 0x009FC450 | `void CResource_Methods::SetAsLRU(void)` | `void CResource::SetAsLRU(void)` | PDB |
| 0x009FC4A0 | `void CResource_Methods::SetAsMRU(void)` | `void CResource::SetAsMRU(void)` | PDB |
| 0x00A0A650 | `std::_List_iterator<CMeshBankManager::CMeshDataBankInfo> std::list<CMeshBankManager::CMeshDataBankInfo>::erase(std::_List_iterator<CMeshBankManager::C...` | `std::_List_iterator<CMeshBankManager::CMeshDataBankInfo, std::_Nonconst_traits<CMeshBankManager::CMeshDataBankInfo>> std::list<CMeshBankManager::CMesh...` | descriptive: best-evidence:header-template-instance |
| 0x00A0A8A0 | `void * CMeshBankManager::ScalarDeletingDestructor(unsigned int)` | `void * CMeshBankManager::`scalar deleting dtor'(unsigned int)` | PDB |
| 0x00A34DF0 | `void std::vector<C3DGeneratorObject>::resize(unsigned int)` | `void std::vector<C3DGeneratorObject>::resize(unsigned int)` | PDB |
| 0x00A35580 | `void CMeshVolumeVector::resize(unsigned int)` | `void std::vector<std::pair<unsigned long, C3DMeshVolume>>::resize(unsigned int)` | PDB |
| 0x00A66760 | `void C00a66760::M(void)` | `void CKeyboard::EmptyEventStore(void)` | PDB |
| 0x00A669E0 | `void CKeyboard::ProcessMaintainedEventsFromEvent(CInputEvent const &)` | `void CKeyboard::ProcessMaintainedEventsFromEvent(CInputEvent const *)` | PDB |
| 0x00B3B240 | `void CEngineResourceManager::AllocatePools(bool, CEngineResourcePoolSizes const &)` | `void CEngineResourceManager::AllocatePools(bool, CEngineMemoryInit const &)` | PDB |
| 0x00BBDCB0 | `void CEnginePrimitiveHandleList::resize(unsigned long)` | `void std::list<CEnginePrimitiveHandle>::resize(unsigned int)` | PDB |

- Catalog names: 81 lines and 92 lines of the oracle table are respelt with their homes; 91 manifest lines.

## 2. Headers (switches `FABLE_RETAIL_.._ONE`, off by default)

| Header | Rows that read it, on any way, by source or test |
|---|---|
| engine/CResource.h | 16,616 |
| engine/CDataOutputStream.h | 6,427 |
| engine/CThingBodyReorienter.h | 3,941 |
| engine/CGameEvent.h | 3,208 |
| engine/CBankFile.h | 1,570 |
| engine/CDataInputStream.h | 1,305 |
| engine/CRandomAppearanceMorph.h | 1,077 |
| engine/CSurface.h | 695 |
| engine/CGPUScratchBufferTextureManager.h | 252 |
| engine/CTCEntityEvents.h | 231 |
| engine/NCameraModes_CBase.h | 193 |
| engine/CSystemManager.h | 192 |
| engine/LHHttp2.h | 124 |
| engine/CMeshBankManager.h | 13 |
| engine/CCreatureInteraction.h | 10 |
| engine/NCameraModes_CProjectileWeapon.h | 8 |
| engine/CProfileManager.h | 3 |
| engine/CInitialisedValue.h | new header, 0 landed readers; rows 0x0098D120 0x0098D320 0x0098D910 0x0098DBE0 |
| stlport/fable_list_resize_decl.h | new header, 0 landed readers; rows 0x00BBD200 0x00BBDCB0 |

Every block stands in the class that owns the member (hdrclass.py). Declarations only, but these: the body of the member template `CTCEntityEvents::HasEvent` for the two rows that write an instance out (0x008D4F80, 0x008E89D0), the constructor of the comparator `CBankFile::CompareDataOffset` (lib_bank_file.hpp 277), and the two records `CProfile` and `CProfileManager::CProfileTreeEntry` (Ego_r.pdb layout) in engine/CProfileManager.h. The two new headers: `CInitialisedValue` (Ego_r.pdb layout: one member, Value) in an unnamed namespace, and a declared `std::list` in the manner of stlport/fable_list_base_decl.h for a unit that calls `clear` of one list and has `clear` of another in place. With the blocks taken out each changed header is HEAD's file byte for byte (hdrmin.py); no line of a landed header is taken away.

## 3. Evidence

On the built objects (stage of this kit, the objects of the LAND_BUILDER run):

- Against Fable.exe alone, every byte and the target of every relocation: exe.py 198 of 198 equal, retail.sh 198 EQUAL. The names with a number of an unnamed namespace are read from logs/names_here.tsv; logs/names_open.tsv has them whole with the number left open.
- LAND_PRE=1: KIT_C_ONE_10_PRECHECK_PASS; LAND_BUILDER=1: KIT_C_ONE_10_BUILDER_PASS (logs/land_check.log), 203 moves, 0 addresses gain a spelling outside; tests 198 rows, 0 not PASS (logs/kit_tests.log).
- Step 6b: 198 row objects, 0 clashes, 126 new own names looked up in 23,935 landed objects, 134 identical copies outside, one old copy outside that differs (logs/OUTSIDE_COPIES.txt): the scalar deleting destructor of `CTCNoiseDef` in 0x00749810, as at HEAD; the class table in that object reaches it.
- Steps 7c and 7d on the objects of HEAD and of the build: 197 pass plain; 0x008D87C0 passes with its TEXT_SITE.tsv line (proof of the build, same function and options as the gate). Call targets: 1,576 references, 0 BAD, 0 stand-in, 0 without a home or binding (logs/call_targets.txt).
- home_change.py --report: 198 measured, 68 changed (the ones named above), 130 unchanged.

On the trial objects, before the build:

- Against Fable.exe alone: `exe.py` 177 rows: 173 equal, 0 other bytes, 4 with another target only by the number behind `?A0x` (0x00560D00 0x0098D320 0x0098D910 0x0098DBE0); `retail.sh` 177 rows: 177 equal.
- Tests: the 177 rows pass, 176 of them alone and 1 with the row's object.
- Gate steps 7c and 7d, run dry (eqdry.py): 177 rows, leafeq.py passes for all: 176 plain and 0x008D87C0 with its TEXT_SITE line (+0x30, Fable.exe 0x0129AAF4); objeq_rename.py passes for all rows of RENAME.tsv
- local_models.py: OK, 4 new local classes, no exception. pin_asserts: 0 left to pin.
- Gate step 5 on the trial objects (pk5.py): 198 rows, 0 findings. Class tables (vtgate2.py, with the self names of the kit): 22 objects, all OK; 0x008F63C0 was BAD at HEAD and is OK now.
- Pre-check (LAND_PRE=1) at 91c1920314: KIT_C_ONE_10_PRECHECK_PASS; 202 measured moves, all expected, 96 of them by a line of EXPECTED_ADD.tsv (203 on the built kit: 0x0083FB20 split_unknown to agree_std, its second name goes with the pair of 0x0055F710); 0 addresses gain a spelling outside. Five go from agree_std to agree_descriptive because they are instances over types that all three PDBs have, but not under their own full name: 0x009D1F90 0x009D23A0 0x009D2E40 0x009D41B0 0x009D4620.
- Gate step 3d (orphan_check.py, unchanged): rc 0; 263 names leave the tables, no landed row outside the kit defines or uses one of them. Seven more old names stood only as own names of rows of the kit (logs/old_names.txt); searched in the symbol lists of all landed objects: six have no user outside, and `OnInitialActivate(CTCVillage*)` is the own name of other landed functions too (0x00AF3C10, 0x00CBE030 and others), which keep it.
- Gate step 6b, in a tree of real files. The official reader (strongdef_check.py, unchanged) on the trial objects at 91c1920314: rc 0, 198 row objects, 0 clashes, 2 pairs that stand at HEAD already, 134 identical pick-any copies outside, 0 debt. One landed copy outside differs from its home as at HEAD (OUTSIDE_COPIES): `CTCNoiseDef` scalar deleting destructor in 0x00749810 beside 0x0044F71B.
- Header proof at 91c1920314: equiv_check.py compared the preprocessed text of source and test of 18,296 rows that read one of the changed headers, HEAD's headers against the kit's: 0 lines differ (a planted line was found in 3 of 3 readers).

## Not checked

- The build, the links, the gate itself, and errors put into the objects.

## Landing

- Queue subject: `land: 204 functions with several names or a stand-in name have one name each now (C_ONE_10)`
- No line of DIFFCOPY_OK.txt, so no pair for order_link.py.
