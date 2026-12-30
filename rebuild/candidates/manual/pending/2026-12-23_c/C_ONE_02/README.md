# C_ONE_02: 187 addresses get one name each

Account C kit. 184 rows (and one thin row whose text does not change: 0x0081BBD0 includes 0x0081D580), 4 respelled tests, 19 shared headers with new text behind 21 switches that are off by default. No own function changes a byte. No new row, no new header, no flag change, no new `_<address>` name. Built with VC7.1 RTM (cl 13.10.3077) at 9be94d1dff, gated at 0e2f320750.

**On top: open work and what needs reading**

- **OPEN WORK, 99 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"). These are not evidence and not counted as passed: a test on the row's own object is still to be written for each. The conditions were measured by script for every one (logs/COPY_ROWS.tsv): own function equal to Fable.exe, bytes and every target, at HEAD and now; no flag change; every new or changed copy with a home equal to Fable.exe there; no copy without a home reached from the own function. The rows: 0x006B8390 0x006B84E0 0x006BD870 0x006BD8A0 0x006BEBF0 0x006BF0E0 0x006CA8B0 0x006E8790 0x006F1360 0x006F2110 0x006F9430 0x006F9560 0x006FCB30 0x006FCE50 0x006FD380 0x00708A30 0x0073ABA0 0x007588A0 0x00762010 0x00765D40 0x007713C0 0x007719C0 0x007770C0 0x00786E40 0x00787120 0x0078AB20 0x0078BE70 0x0078BEC0 0x0078E4A0 0x0078F6E0 0x00793A80 0x00794C10 0x0079D020 0x007A0D90 0x007A16F0 0x007ADB50 0x007B2DB0 0x007C4E80 0x007C7720 0x007CCA80 0x007E0700 0x007EA2F0 0x007EA490 0x007EA580 0x007FA290 0x007FA980 0x0080A480 0x0080B9F0 0x0080C3C0 0x00810F30 0x00810F50 0x00810F90 0x00819DB0 0x0081AE50 0x0081C4F0 0x0081D580 0x0081E4F0 0x00828160 0x00828DC0 0x0082B750 0x0082DD90 0x0082DE20 0x00836260 0x0083B120 0x00863030 0x0086B070 0x0086BDE0 0x0086C950 0x00870980 0x008709C0 0x008709F0 0x00877160 0x00881820 0x00881860 0x008A80F0 0x008AC5A0 0x008ACA50 0x008D15B0 0x008E7E10 0x00916EF0 0x009267A0 0x00927B60 0x00939D00 0x00939D70 0x00968230 0x00984B40 0x0098B280 0x0098B2C0 0x0098D870 0x00995770 0x009AE150 0x009B1FF0 0x009B5160 0x009B8CA0 0x009CC190 0x009CC350 0x00B3B5D0 0x00B3B6D0 0x00DFDE30.
- **81 rows change in names only** and keep the old test too (reason "names only"). Four rows have a test that links their object, respelled with the names: 0x007EA2D0 0x008023A0 0x0098B230 0x009BD910. The test of 0x007EA2D0 now links the unit of 0x007EA580 and supplies what its neighbours need; a call that reaches one of them fails it.
- **Two homes go from strong to pick-any and need account A's list** (HOME_CHANGE.tsv): 0x00708A30 `~CEnginePrimitiveAnimatingMesh` and 0x0078AB20 `~CCreatureAction_HeroLoadRangedWeapon`. The type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb mark both destructors compiler-generated, FableWin.pdb has no source line for them, and neither stores a class table of its own. Fable.exe expands the first in 0x00709B10.
- **34 template instances go from strong to pick-any by their kind** and need no line: 0x006BEAA0 0x006BF0E0 0x006FCB30 0x006FCE50 0x006FD380 0x007588A0 0x00758B70 0x0075F4E0 0x007719C0 0x007770C0 0x00786E40 0x00787120 0x007ADB50 0x007C4E80 0x007C7720 0x007FA290 0x007FA980 0x0080A480 0x00812840 0x00819DB0 0x0081B800 0x0086B070 0x0086C950 0x00885ED0 0x0088C7C0 0x008AC180 0x008AC5A0 0x008ACA50 0x00916EF0 0x009267A0 0x00927B60 0x0098D870 0x00991E10 0x00DFDE30.
- **Three source files stand together now, their other rows are thin rows** (`#include` of one row's file, no code of their own). At HEAD each text wrote out a neighbour of the same .cpp file (lines from FableWin.pdb), and under the right names two strong definitions would clash: 0x009CC190 `CBankFile::EntryExists` includes 0x009CC350 (lib_bank_file.cpp 274-284 and 367-381); 0x007A0D90 `CTCWillLightning::GetTargets` includes 0x007A16F0 (tc_will_lightning.cpp 1081-1268 and 1457-1490); 0x007EA2D0, 0x007EA2F0 and 0x007EA490 include 0x007EA580 (tc_targeted.cpp).
- **Five rows respell nothing** and are on the builder's `--model` list: 0x009CC190, 0x007A0D90, 0x007EA2F0, 0x007EA490 (thin rows now) and 0x007EA580 (one landed switch, `FABLE_STLP_OUTOFLINE_UNINIT_FILL_N`, so that its copy of `_M_insert_overflow` equals its home 0x007EAA40). leafeq.py proves their own functions unchanged.
- **Inline control, 0x007A16F0:** inline_depth(0) round three places, taken over word for word from the text of 0x007A0D90, whose function stands in this file now: Fable.exe calls GFRandom and `push_back` there.
- **Inline control, 0x009AE150:** optimize("s") round the destructor of `CDefPointer<CDefClassBase>` only, guarded by `_MSC_VER`. It is the device of engine/CDefPointer.h (`.._CDEFCLASSBASE_RELEASE_SIZE_BODY`): the own function expands the destructor and does not change, and the pick-any copy beside it gets the 24 bytes of its home 0x0048550C (35 without it).
- **Inline control through landed switches:** 0x00787120 forceinline (`FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL`, as the landed 0x0047BCA0) and 0x0080B9F0 forceinline (`FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE`).
- **Copies without a home: 702 in 88 rows** (logs/COPY_NOHOME.tsv, with the addresses). Same bytes found in Fable.exe: 318 (no proof of the name); not found: 71; too short to search: 313.
- **6 copies differ from another variant of the same name in other landed objects**: `C3DVector::C3DVector()` in 0x006B84E0, `CDefPointer<const CDefClassBase>::~CDefPointer()` in 0x007713C0, `CDefPointer<const CDefClassBase>::~CDefPointer()` in 0x007719C0, `CDefPointer<const CDefClassBase>::~CDefPointer()` in 0x007C7720, `C3DVector::C3DVector()` in 0x007EA2D0, `CDefPointer<const CDefClassBase>::~CDefPointer()` in 0x00870980. The variant of the destructor is found in Fable.exe; the constructor is too short to search.
- **27 of the 81 names of DESCRIPTIVE.tsv rest on one source**, the binding of a landed caller: 0x006FBD10 0x00777080 0x007770C0 0x00786E40 0x00787120 0x007C4E80 0x007D78A0 0x007FA0E0 0x007FA290 0x007FA7B0 0x0080A480 0x0080B430 0x00812840 0x00819DB0 0x00819F70 0x00819FD0 0x0081A940 0x0081B800 0x0081C4F0 0x0086A7F0 0x009267A0 0x00927B60 0x00991E10 0x009B1FF0 0x009B5160 0x009B77B0 0x009B8770. All are template instances whose types follow from their users. None of the 81 names stands in one of the three PDBs (raw search).
- **0x008AC180 keeps HEAD's class-table verdict** (GATE2 BAD, line for line the same); the 15 other objects with a class table are GATE2 OK.
- **0x008E7E10 calls `CIsImposterHit::operator()` 0x008E8A10**, a class of an unnamed namespace: bytes and target are right, only the number behind `?A0x` follows the compile path (names_here.tsv at the build).
- **Classes and casts:** 67 rows still define classes of their own that a shared header has too; all 276 stood there at HEAD under the same name (LOCAL_KEPT.tsv). 10 rows have 18 casts that HEAD's text does not have: 0x006F1360 0x006F2110 0x006F9560 0x0072D510 0x0072D910 0x00881820 0x00881860 0x00991E10 0x009942D0 0x00995EB0.
- **New local classes (kit/local_models.py, 30 Dec): no STOP, 4 REVIEW lines, none of them a class that a shared header has:** `COldFileFormatBrush` (0x0081E4F0), `CIsMarkerAutoMarker` (0x0082B750), `CPred_EntryIsDriver` (0x00870980), `CMessageEventFilter_MessageIDGreaterThan` (0x00939D70). 19 texts were rewritten for it on the shared headers: 0x006F9560 0x00810F90 0x00877160 0x008D15B0 0x008E7E10, then 0x0082B750 0x0086A9D0 0x007C4E80 0x00DFDE30 (stlport/fable_containers.h), 0x007B2DB0 (stlport/fable_deque.h, CCrimeWaitingForBribe.h), 0x00819320 (CTCHeroMorph.h; the real CTextureMorphEntry, five four-byte members as Fable.exe copies them), 0x00939D00 (whole text, as its landed sibling 0x00910DF0), and seven whose own specialisations of `pair` and other templates went: 0x006BF0E0 0x00762010 0x0088C7C0 0x009B8CA0 0x00881820 0x00881860 0x00B3B5D0.
- **Gate steps 7c and 7d, run dry on the trial objects** (logs/eqdry.txt, swarm/eqdry.py with the gate's objeq_rename.py and leafeq.py): 81 rows equal HEAD's whole object under a map of names (RENAME.tsv); the other 103 are for LEAFEQ.tsv, and the own function of all 184 passes leafeq.py. 15 of them change names only in the code but gain or lose a linker directive, `__fltused` or an unused copy, so they must not stand in RENAME.tsv.
- **Bodies that stand in two or more rows** (they stood at HEAD under other names, no body is new): `__push_heap` in 0x0080A480 (206 bytes) 0x0081D580 0x00828160 (246) 0x0088C7C0 (79) 0x009B77B0 (189); `sort_heap` in 0x006BF0E0 (162) 0x007FA980 (157) 0x00828160 0x009B8CA0 (233); `__insertion_sort` in 0x006FCB30 (81) 0x0081D580; `find_if` in 0x00870980 (62) 0x008709C0.
- **0x00963810 is `FindChargeEvent`** (PDB, called by 0x00963880); 0x008E8A10, which has that name in another class at HEAD, stays as it is and is a row of C_ONE_10.
- **Joint headers with landed kits:** engine/CTCSpecialAbilities.h and engine/CThingBodyReorienter.h stand on the text of C_NCURE_6, engine/CDataOutputStream.h and the others on the head; the kit adds its own switches only. engine/CSmallVector.h has left the kit (its switch landed with C_ONE_07).

## 1. What changes

124 functions take another name; the other rows only call by better names. The names are shortened (no `class`, no allocator).

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x006B8390 | `void _Cons_val_pair_ulong_CAnimationEntry(void *, int, void *, void *)` | `void CEnvironmentSpellEffectInterpolator::DisplacementMonochromeEffectColourFadeOut(float, void *)` | PDB |
| 0x006B84E0 | `void CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float, ScreenEffectPriority, CRadialBlurParams const &)` | `void * CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float, NScreenEffect::ScreenEffectPriority, CEnvironmentSpellEffectInterface::CRadialBlur...` | PDB |
| 0x006B8730 | `void CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(long, long, float, long, float, long, long, long)` | `void * CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float, NScreenEffect::ScreenEffectPriority, float, float, float, float, float, float)` | PDB |
| 0x006BD870 | `void CMusicManager_006bd870::ResetMusicEntriesOffsets(void)` | `void CMusicManager::ResetMusicEntriesOffsets(void)` | PDB |
| 0x006BE9D0 | `void N006be9d0::_Push_heap<N006be9d0::pair<long, N006be9d0::CMusicManager::CRegisteredMusicEntry> *, int, N006be9d0::pair<long, N006be9d0::CMusicManag...` | `void std::__push_heap<std::pair<long, CMusicManager::CRegisteredMusicEntry> *, int, std::pair<long, CMusicManager::CRegisteredMusicEntry>, CKeyPairCom...` | descriptive: best-evidence:header-template-instance |
| 0x006BEAA0 | `PairLongMusicEntry * CopyBackward_PairLongMusicEntry_006beaa0(PairLongMusicEntry *, PairLongMusicEntry *, PairLongMusicEntry *, random_access_iterator...` | `std::pair<long, CMusicManager::CRegisteredMusicEntry> * std::__copy_backward<std::pair<long, CMusicManager::CRegisteredMusicEntry> *, std::pair<long, ...` | descriptive: best-evidence:header-template-instance |
| 0x006BEBF0 | `void N006bebf0::__adjust_heap<N006bebf0::Element, N006bebf0::CKeyPairCompareLess>(N006bebf0::Element *, int, int, N006bebf0::Element, N006bebf0::CKeyP...` | `void std::__adjust_heap<std::pair<long, CMusicManager::CRegisteredMusicEntry> *, int, std::pair<long, CMusicManager::CRegisteredMusicEntry>, CKeyPairC...` | descriptive: best-evidence:header-template-instance |
| 0x006BF0E0 | `void sort_heap(SMusicEntryPair *, SMusicEntryPair *, CKeyPairCompareLess)` | `void std::sort_heap<std::pair<long, CMusicManager::CRegisteredMusicEntry> *, CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry>>(std::pai...` | PDB |
| 0x006CA8B0 | `void * CPair_Retail::CallWithPair_006cb2d0(void)` | `void CEngineTextureMorphSet::ClearAll(void)` | PDB |
| 0x006E8790 | `CProng * CCombatRing::GetAttackerProng(CThing const *)` | `CDefendingCombatantInfo::CProng * CDefendingCombatantInfo::CCombatRing::GetAttackerProng(CThingCreatureBase const &)` | PDB |
| 0x006F1360 | `std::_Rb_tree_node<std::pair<CCharString const, CCombatSequenceBase * (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &)>> * std::_Rb_tree<CCh...` | `std::_Rb_tree_node<std::pair<CCharString const, CCombatSequenceBase * (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &)>> * std::_Rb_tree<CCh...` | descriptive: best-evidence:header-template-instance |
| 0x006F2110 | `std::_Rb_tree_iterator<std::pair<CCharString const, CUnprovenMapped_006f2110>, std::_Nonconst_traits<std::pair<CCharString const, CUnprovenMapped_006f...` | `std::_Rb_tree_iterator<std::pair<CCharString const, CCombatSequenceBase * (__fastcall *)(CThingCreatureBase &, CThingCreatureBase &)>, std::_Nonconst_...` | descriptive: best-evidence:header-template-instance |
| 0x006FCB30 | `void __insertion_sort(pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>> *, pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32...` | `void std::__insertion_sort<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>> *, CKeyPairCompareLess<unsigned long, CSmallVector<NAn...` | descriptive: best-evidence:header-template-instance |
| 0x006FCE50 | `void FinalInsertionSort_SElement12_006fce50(SElement12 *, SElement12 *, SCompare)` | `void std::__final_insertion_sort<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>> *, CKeyPairCompareLess<unsigned long, CSmallVect...` | descriptive: best-evidence:header-template-instance |
| 0x006FD380 | `void Sort_SElement12_006fd380(SElement12 *, SElement12 *, SCompare)` | `void std::sort<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>> *, CKeyPairCompareLess<unsigned long, CSmallVector<NAnimationEvent...` | descriptive: best-evidence:header-template-instance |
| 0x00708A30 | `CAnimationInterpolatorOwner_00708a30::~CAnimationInterpolatorOwner_00708a30(void)` | `CEnginePrimitiveAnimatingMesh::~CEnginePrimitiveAnimatingMesh(void)` | PDB |
| 0x00756540 | `void GFSerialiseMapBinaryOut<std::pair<long, long>, CCharString, std::less<CCharString>>(CDataOutputStream &, std::map<CCharString, std::pair<long, lo...` | `void GFSerialiseMapBinaryOut<std::pair<long, long>, CCharString, std::less<CCharString>>(CDataOutputStream &, std::map<CCharString, std::pair<long, lo...` | PDB |
| 0x007588A0 | `void std::__unguarded_insertion_sort_aux(std::pair<EBodyLocation, CWoundMorphsEntry> *, std::pair<EBodyLocation, CWoundMorphsEntry> *, std::pair<EBody...` | `void std::__unguarded_insertion_sort_aux<std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry>, CKeyPairCom...` | descriptive: best-evidence:header-template-instance |
| 0x00758B70 | `std::pair<EBodyLocation, CWoundMorphsEntry> * std::__unguarded_partition(std::pair<EBodyLocation, CWoundMorphsEntry> *, std::pair<EBodyLocation, CWoun...` | `std::pair<EBodyLocation, CWoundMorphs::CEntry> * std::__unguarded_partition<std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation,...` | descriptive: best-evidence:header-template-instance |
| 0x0075F4E0 | `C3DVector * std::vector<C3DVector>::erase(C3DVector *)` | `C3DVector * std::vector<C3DVector>::erase(C3DVector *)` | descriptive: best-evidence:header-template-instance |
| 0x00765D40 | `void C00765d40::M(void)` | `void CTCObjectAugmentations::StopCombatAugEffect(void)` | PDB |
| 0x00769E20 | `void N00769e20::_Push_heap<N00769e20::pair<unsigned long, N00769e20::NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>> *, int, ...` | `void std::__push_heap<std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long>> *, int, std::pair<unsigned lon...` | descriptive: best-evidence:header-template-instance |
| 0x007719C0 | `bool CDefinitionManager::GetDef_007719c0(long, CDefPointer<CDefClassBase const> &)` | `bool CDefinitionManager::GetDef<COpinionSourceDef>(long, CDefPointer<COpinionSourceDef const> *) const` | PDB |
| 0x00777080 | `void std::random_shuffle<CUnprovenElement_00777080 **>(CUnprovenElement_00777080 **, CUnprovenElement_00777080 **)` | `void std::random_shuffle<long *>(long *, long *)` | descriptive: one-source:caller-binding |
| 0x007770C0 | `SKeyCameraRecord36 * UninitCopy_KeyCameraRecord36_007770c0(SKeyCameraRecord36 const *, SKeyCameraRecord36 const *, SKeyCameraRecord36 *, __false_type ...` | `CTCShop::GoodsPlace * std::__uninitialized_copy<CTCShop::GoodsPlace const *, CTCShop::GoodsPlace *>(CTCShop::GoodsPlace const *, CTCShop::GoodsPlace c...` | descriptive: one-source:caller-binding |
| 0x00786E40 | `SNamedRecord12_00786e40 * UninitCopy_NamedRecord12_00786e40(SNamedRecord12_00786e40 const *, SNamedRecord12_00786e40 const *, SNamedRecord12_00786e40 ...` | `CTCSkeletalMorph::CSkeletalMorph * std::__uninitialized_copy<CTCSkeletalMorph::CSkeletalMorph const *, CTCSkeletalMorph::CSkeletalMorph *>(CTCSkeletal...` | descriptive: one-source:caller-binding |
| 0x00787120 | `void _Destroy_range_CSpeechFrame(CSpeechFrame *, CSpeechFrame *)` | `void std::_Destroy<CTCSkeletalMorph::CSkeletalMorph *>(CTCSkeletalMorph::CSkeletalMorph *, CTCSkeletalMorph::CSkeletalMorph *)` | descriptive: one-source:caller-binding |
| 0x00787C23 | `int fn_00787c23(CR *)` | `bool CTCTrapBase::IsClosed(void) const` | PDB |
| 0x0078AB20 | `CAggregate_0078ab20::~CAggregate_0078ab20(void)` | `CCreatureAction_HeroLoadRangedWeapon::~CCreatureAction_HeroLoadRangedWeapon(void)` | PDB |
| 0x0078BE70 | `void CTCBerserk_Retail::GetSuperRumble(float &, float &, float &, float &)` | `void CTCBerserk::GetSuperRumble(float &, float &, float &, float &) const` | PDB |
| 0x0078BEC0 | `void CTCBerserk_Retail::IncreaseBerserkDamageToEnemyMultiplier(void)` | `void CTCBerserk::IncreaseBerserkDamageToMeMultiplier(void)` | PDB |
| 0x0078E4A0 | `SIcicleRecord_0078e4a0::SIcicleRecord_0078e4a0(SIcicleRecord_0078e4a0 const &)` | `CTCDivineWrath::PerCreatureInfo::PerCreatureInfo(CTCDivineWrath::PerCreatureInfo const &)` | PDB |
| 0x00793A80 | `SIcicleRecord_00793a80::SIcicleRecord_00793a80(SIcicleRecord_00793a80 const &)` | `CTCUnholyPower::PerCreatureInfo::PerCreatureInfo(CTCUnholyPower::PerCreatureInfo const &)` | PDB |
| 0x0079C660 | `void CTCBulletTime_Methods::CancelForCutscene(void)` | `void CTCBulletTime::CancelForCutscene(void)` | PDB |
| 0x0079D020 | `void CTCBulletTimeImpl::ImmediateCancel(void)` | `void CTCBulletTime::ImmediateCancel(void)` | PDB |
| 0x0079F680 | `void C_0079f680::M(unsigned long)` | `void CTCWillLightning::SetWeaponState(CTCSpecialAbilities::EWEAPON_STATE)` | PDB |
| 0x007AD270 | `void GFSerialiseMapBinaryOut<bool, CCharString, std::less<CCharString>>(CDataOutputStream &, std::map<CCharString, bool, std::less<CCharString>> const &)` | `void GFSerialiseMapBinaryOut<bool, CCharString, std::less<CCharString>>(CDataOutputStream &, std::map<CCharString, bool, std::less<CCharString>> const &)` | PDB |
| 0x007ADB50 | `CRetailTree_erase007acc50::~CRetailTree_erase007acc50(void)` | `std::_Rb_tree<CCharString, std::pair<CCharString const, bool>, std::_Select1st<std::pair<CCharString const, bool>>, std::less<CCharString>>::~_Rb_tree...` | descriptive: best-evidence:header-template-instance |
| 0x007B3B80 | `void GFSerialiseVectorBinaryOut<CCrimeWaitingForBribe>(CDataOutputStreamWriter &, std::vector<CCrimeWaitingForBribe> &)` | `void GFSerialiseVectorBinaryOut<CCrimeWaitingForBribe>(CDataOutputStream &, std::vector<CCrimeWaitingForBribe> &)` | PDB |
| 0x007B4420 | `void std::_Deque_base<CCrimeWaitingForBribe>::_M_initialize_map(unsigned int)` | `void std::_Deque_base<CCrimeWaitingForBribe>::_M_initialize_map(unsigned int)` | descriptive: best-evidence:header-template-instance |
| 0x007B4B00 | `void std::deque<CCrimeWaitingForBribe>::clear(void)` | `void std::deque<CCrimeWaitingForBribe>::clear(void)` | PDB |
| 0x007C4E80 | `void CRetailList_007c4e80::clear_CRetailList_007c4e80(void)` | `void std::_List_base<CIntelligentPointer<CThingCreatureBase>>::clear(void)` | descriptive: one-source:caller-binding |
| 0x007C5440 | `void C_007c5440::M(unsigned long)` | `void CTCGhostSword::SetAICast(long)` | PDB |
| 0x007C7720 | `bool CDefinitionManager::GetDef_007c7720(long, CDefPointer<CDefClassBase const> &)` | `bool CDefinitionManager::GetDef<CSpecialAbilitiesTurncoatSpellDef>(long, CDefPointer<CSpecialAbilitiesTurncoatSpellDef const> *) const` | PDB |
| 0x007C7810 | `void CTCTurncoat_Retail::SetTurncoatTimeLast(float)` | `void CTCTurncoat::SetTurncoatTimeLast(float)` | PDB |
| 0x007C8660 | `void CTCFireballSpell::SetWeaponState(long)` | `void CTCFireballSpell::SetWeaponState(CTCSpecialAbilities::EWEAPON_STATE)` | PDB |
| 0x007CCA80 | `float GetDamageMultiplier(S *)` | `float CTCMultiStrike::GetPerHitDamageMultiplier(void) const` | PDB |
| 0x007D22F0 | `CShoveHaPennyRegionDef * std::__uninitialized_copy<CShoveHaPennyRegionDef const *, CShoveHaPennyRegionDef *>(CShoveHaPennyRegionDef const *, CShoveHaP...` | `CShoveHaPennyRegionDef * std::__uninitialized_copy<CShoveHaPennyRegionDef *, CShoveHaPennyRegionDef *>(CShoveHaPennyRegionDef *, CShoveHaPennyRegionDe...` | descriptive: best-evidence:header-template-instance |
| 0x007D78A0 | `CCard ** std::vector<CCard *>::insert(CCard **, CCard *const &)` | `CCard ** std::vector<CCard *>::insert(CCard **, CCard *const &)` | descriptive: one-source:caller-binding |
| 0x007E0700 | `bool CTCHeroSpecialMovement_Retail::IsAvailableForSprint(void) const` | `bool CTCHeroSpecialMovement::IsAvailableForSprint(void) const` | PDB |
| 0x007EA280 | `char IsActiveThreadTerminating(S *)` | `bool CTCTargeted::IsTargetable(void) const` | PDB |
| 0x007EA2D0 | `long CTCTargeted_GetNumTargetPoints(CTCTargeted *)` | `long CTCTargeted::GetNumTargetPoints(void) const` | PDB |
| 0x007F76E0 | `void CTCActivationReceptorBase_Activate(CTCActivationReceptorBase *)` | `void CTCActivationReceptorBase::Activate(void)` | PDB |
| 0x007FA290 | `void std::__unguarded_insertion_sort_aux(CThing **, CThing **, CThing **, CThingCompare_BestForTargeting2)` | `void std::__unguarded_insertion_sort_aux<CThing **, CThing *, CThingCompare_BestForTargeting2>(CThing **, CThing **, CThing **, CThingCompare_BestForT...` | descriptive: one-source:caller-binding |
| 0x007FA980 | `void sort_heap(CThing **, CThing **, CThingCompare_BestForTargeting2)` | `void std::sort_heap<CThing **, CThingCompare_BestForTargeting2>(CThing **, CThing **, CThingCompare_BestForTargeting2)` | PDB |
| 0x00800500 | `long CTCPreCalculatedNavigationRoute::HasRoute(void) const` | `bool CTCPreCalculatedNavigationRoute::HasRoute(void) const` | PDB |
| 0x008023A0 | `void CTCTargetingPlayer_SetAsPickUpNewLockTarget(CTCTargetingPlayer *)` | `void CTCTargetingPlayer::SetAsPickUpNewLockTarget(void)` | PDB |
| 0x0080A480 | `void _Push_heap(NPlayerTargeting::CTargetPoint *, long, long, NPlayerTargeting::CTargetPoint, CThingCompare_BestForTargeting2)` | `void std::__push_heap<NPlayerTargeting::CTargetPoint *, int, NPlayerTargeting::CTargetPoint, CThingCompare_BestForTargeting2>(NPlayerTargeting::CTarge...` | descriptive: one-source:caller-binding |
| 0x0080B9F0 | `void N0080b9f0::sort_heap<N0080b9f0::NPlayerTargeting::CTargetPoint *, N0080b9f0::CThingCompare_BestForTargeting2>(N0080b9f0::NPlayerTargeting::CTarge...` | `void std::sort_heap<NPlayerTargeting::CTargetPoint *, CThingCompare_BestForTargeting2>(NPlayerTargeting::CTargetPoint *, NPlayerTargeting::CTargetPoin...` | PDB |
| 0x00810F30 | `float _unattributed::GetFloatThrough_0x08_0x2c_00810f30(void)` | `float NEntityEvents::CEventHitBase::GetBuildupTime(void) const` | PDB |
| 0x00810F50 | `unsigned char IsHitBlockedCall(void *, void *, X *)` | `bool NEntityEvents::CIsHitEventBlocked::operator()(NEntityEvents::CEventHitBase const *) const` | PDB |
| 0x00810F90 | `bool CIsHitEventHasHitByThing::operator()(SHitEvent_00810f90 const *)` | `bool NEntityEvents::CIsHitEventHasHitByThing::operator()(NEntityEvents::CEventHitBase const *) const` | PDB |
| 0x00812840 | `SGroupMemberPair_00812840::SGroupMemberPair_00812840(SGroupMemberPairMutable_00812840 const &)` | `std::pair<unsigned __int64 const, CGroupMemberData>::pair<unsigned __int64 const, CGroupMemberData>(std::pair<unsigned __int64 const, CGroupMemberData...` | descriptive: one-source:caller-binding |
| 0x00813C50 | `void CTCBoastingPodium::OnHeroBoast(long, CThing *)` | `void CTCBoastingPodium::OnHeroBoast(long, CThingCreatureBase &)` | PDB |
| 0x00819320 | `void std::fill<CTextureManagerPoolInfo *, CTextureManagerPoolInfo>(CTextureManagerPoolInfo *, CTextureManagerPoolInfo *, CTextureManagerPoolInfo const &)` | `void std::fill<CTextureMorphEntry *, CTextureMorphEntry>(CTextureMorphEntry *, CTextureMorphEntry *, CTextureMorphEntry const &)` | descriptive: best-evidence:header-template-instance |
| 0x00819DB0 | `SEntry * CVectorMap_00819db0::UpperBound_CVectorMap_00819db0(long const &)` | `std::pair<EHeroMorphType, CTextureMorphEntry> const * CVectorMap<EHeroMorphType, CTextureMorphEntry, CKeyPairCompareLess<EHeroMorphType, CTextureMorph...` | descriptive: one-source:caller-binding |
| 0x0081A940 | `void std::__unguarded_insertion_sort_aux<SKeyedBlock40 *, SKeyedBlock40, CKeyPairCompareLess>(SKeyedBlock40 *, SKeyedBlock40 *, SKeyedBlock40 *, CKeyP...` | `void std::__unguarded_insertion_sort_aux<std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, std::pair<EHeroMorphType, CParticleMorphs::CEntry>, CKe...` | descriptive: one-source:caller-binding |
| 0x0081AE50 | `bool CSkeletalMorphs::GetAllMorphsOfType(unsigned long, CEntryVector *)` | `bool CSkeletalMorphs::GetAllMorphsOfType(unsigned long, std::vector<CSkeletalMorphs::CEntry> &) const` | PDB |
| 0x0081B800 | `std::pair<long, SPayload36> * std::__unguarded_partition(std::pair<long, SPayload36> *, std::pair<long, SPayload36> *, std::pair<long, SPayload36>, st...` | `std::pair<EHeroMorphType, CParticleMorphs::CEntry> * std::__unguarded_partition<std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, std::pair<EHeroM...` | descriptive: one-source:caller-binding |
| 0x0081C4F0 | `void InsertionSort<Pair_0081c4f0<int, Payload_0081c4f0<9>>, Compare_0081c4f0>(Pair_0081c4f0<int, Payload_0081c4f0<9>> *, Pair_0081c4f0<int, Payload_00...` | `void std::__insertion_sort<std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>>(std::pa...` | descriptive: one-source:caller-binding |
| 0x0081E4F0 | `void CRigidBodyFileRecord_0081e4f0::CopyFrom(CRigidBodyFileRecord_0081e4f0 const &)` | `void CFileFormatBrush::ConvertFromOld(COldFileFormatBrush const *)` | PDB |
| 0x00828160 | `void FableHeap_00828160::_Push_heap<FableHeap_00828160::pair<int, FableHeap_00828160::CCountedPointer<FableHeap_00828160::CFaction>>, FableHeap_008281...` | `void std::__push_heap<std::pair<long, CCountedPointer<CRegionConnectionNode>> *, int, std::pair<long, CCountedPointer<CRegionConnectionNode>>, CKeyPai...` | descriptive: best-evidence:header-template-instance |
| 0x00828DC0 | `void FableHeap_00828dc0::_Adjust_heap<FableHeap_00828dc0::pair<int, FableHeap_00828dc0::CCountedPointer<FableHeap_00828dc0::CNavConnectorNode>>, Fable...` | `void std::__adjust_heap<std::pair<long, CCountedPointer<CRegionConnectionNode>> *, int, std::pair<long, CCountedPointer<CRegionConnectionNode>>, CKeyP...` | descriptive: best-evidence:header-template-instance |
| 0x0082DD90 | `bool CThing::CountMoneyBags(void)` | `bool CThingBuilding::IsLockable(void) const` | PDB |
| 0x0082DE20 | `bool CThing::CountMoneyBags(void) const` | `bool CThingBuilding::IsLocked(void) const` | PDB |
| 0x008300F0 | `bool CTCPhysicsStandard::CanCollideWithLandscape(void *)` | `bool CThingAICreature::GetWaveWithInformation(void) const` | PDB |
| 0x0083B120 | `std::_Rb_tree_iterator<CUnprovenValue_0083b120, std::_Nonconst_traits<CUnprovenValue_0083b120>> std::_Rb_tree<CUnprovenKey_0083b120, CUnprovenValue_00...` | `std::_Rb_tree_iterator<std::pair<EDamageAttribute const, CHeroStatIncreaseData>, std::_Const_traits<std::pair<EDamageAttribute const, CHeroStatIncreas...` | descriptive: best-evidence:header-template-instance |
| 0x00863030 | `pair<unsigned long, CAnimationEntry> * CVectorMap<unsigned long, CAnimationEntry, CKeyPairCompareLess<unsigned long, CAnimationEntry>>::UpperBound(uns...` | `std::pair<unsigned long, CAnimationEntry> const * CVectorMap<unsigned long, CAnimationEntry, CKeyPairCompareLess<unsigned long, CAnimationEntry>>::Upp...` | descriptive: best-evidence:header-template-instance |
| 0x00863260 | `void CTCPhysicsNavigator::EnableNavigator(bool)` | `void CThingBodyReorienter::SetStillCheckingForReorientationAngle(bool)` | PDB |
| 0x0086A7F0 | `void N0086a7f0::_Push_heap<N0086a7f0::pair<long, N0086a7f0::CRandomAppearanceMorph::CSkeletalMorph> *, int, N0086a7f0::pair<long, N0086a7f0::CRandomAp...` | `void std::__push_heap<std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, int, std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>, CKeyPai...` | descriptive: one-source:caller-binding |
| 0x0086B070 | `void _Adjust_heap(pair<long, CSkeletalMorph> *, long, long, pair<long, CSkeletalMorph>, CKeyPairCompareLess<long, CSkeletalMorph>)` | `void std::__adjust_heap<std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, int, std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>, CKeyP...` | descriptive: best-evidence:header-template-instance |
| 0x0086C950 | `void _Sort_heap(pair<long, CSkeletalMorph> *, pair<long, CSkeletalMorph> *, CKeyPairCompareLess<long, CSkeletalMorph>)` | `void std::sort_heap<std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph>>(std:...` | PDB |
| 0x0086DEB0 | `void GFReadVectorMapMemDump<CRandomAppearanceMorph::CTextureMorph, unsigned long, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureM...` | `void GFReadVectorMapMemDump<CRandomAppearanceMorph::CTextureMorph, unsigned long, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureM...` | PDB |
| 0x0086F100 | `void N0086f100::_Push_heap<N0086f100::pair<N0086f100::EExpressionType, N0086f100::CExpressionSet::CEntry> *, int, N0086f100::pair<N0086f100::EExpressi...` | `void std::__push_heap<std::pair<EExpressionType, CExpressionSet::CEntry> *, int, std::pair<EExpressionType, CExpressionSet::CEntry>, CKeyPairCompareLe...` | descriptive: best-evidence:header-template-instance |
| 0x008709F0 | `Entry_008709f0 * SmallVector<Entry_008709f0>::Erase(Entry_008709f0 *)` | `CThingComponentSet::CEntry * CSmallVector<CThingComponentSet::CEntry, 8>::erase(CThingComponentSet::CEntry *)` | PDB |
| 0x00877160 | `CGameflowAssistanceScript::CGameflowAssistanceScript(void *)` | `NCameraModes::CTools::CTools(CGameCameraManager const &)` | PDB |
| 0x00881860 | `void NScreenEffect::CScreenEffectPriorityStack::DeleteDisplacementEntry(NScreenEffect::CScreenEffectPriorityStack::CDisplacementMonochromeEffectColour...` | `void NScreenEffect::CScreenEffectPriorityStack::DeleteDisplacementEntry(void *, float)` | PDB |
| 0x00885ED0 | `SElement12 * Copy_SElement12_00885ed0(SElement12 *, SElement12 *, SElement12 *, SRandomAccessIteratorTag, long *)` | `NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight * std::__copy<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThem...` | descriptive: best-evidence:header-template-instance |
| 0x00886400 | `void CEnvironmentThemePriorityStackEntry::TransitionToDefaultTheme(long)` | `void NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::TransitionToDefaultTheme(float)` | PDB |
| 0x0088C7C0 | `void FableHeap_0088c7c0::_Push_heap(FableHeap_0088c7c0::SKeyedPair *, long, long, FableHeap_0088c7c0::SKeyedPair, FableHeap_0088c7c0::SKeyGreater)` | `void std::__push_heap<std::pair<long, CAIStateGroupBase *> *, int, std::pair<long, CAIStateGroupBase *>, CKeyPairCompareGreater<long, CAIStateGroupBas...` | descriptive: best-evidence:header-template-instance |
| 0x008AC180 | `CScriptThing * UninitFillN_CScriptThing_008ac180(CScriptThing *, unsigned int, CScriptThing const &, __false_type const &)` | `CScriptThing * std::__uninitialized_fill_n<CScriptThing *, unsigned int, CScriptThing>(CScriptThing *, unsigned int, CScriptThing const &, std::__fals...` | descriptive: best-evidence:header-template-instance |
| 0x008AC5A0 | `T * T::Init(int)` | `std::vector<CScriptThing>::vector<CScriptThing>(std::allocator<CScriptThing> const &)` | descriptive: best-evidence:header-template-instance |
| 0x008ACA50 | `CRetailVector_poly0xc::~CRetailVector_poly0xc(void)` | `void std::vector<CScriptThing>::_M_clear(void)` | descriptive: best-evidence:header-template-instance |
| 0x008B0640 | `void C::Stop(void)` | `void CCombatSequenceBase::Stop(void)` | PDB |
| 0x008E7E10 | `bool CIconText::HasEnoughIcons(void)` | `long NCreatureMode::CModeBriarRoseConcentrate::IsAllowedToHitBriarRose(void) const` | PDB |
| 0x008FA7E0 | `C3DVector CPhysicsForceModelBase::GetVelocity(void) const` | `C3DVector NCameraModes::CPhysicsForceModelBase::DoVelocityDamping(void)` | PDB |
| 0x00913A80 | `void std::deque<CBezierCurve>::_M_reallocate_map(unsigned int, bool)` | `void std::deque<CBezierCurve>::_M_reallocate_map(unsigned int, bool)` | descriptive: best-evidence:header-template-instance |
| 0x00916EF0 | `void CRetailVector_dword::PushBack_dword_00916ef0(long const &)` | `void std::vector<CCharString const *>::push_back(CCharString const *const &)` | descriptive: best-evidence:header-template-instance |
| 0x009267A0 | `void std::__unguarded_insertion_sort_aux(CIntelligentPointer<CThing const> *, CIntelligentPointer<CThing const> *, CIntelligentPointer<CThing const> *...` | `void std::__unguarded_insertion_sort_aux<CIntelligentPointer<CThing const> *, CIntelligentPointer<CThing const>, bool (__fastcall *)(CIntelligentPoint...` | descriptive: one-source:caller-binding |
| 0x00927B60 | `void Sort_SElement8_00927b60(SElement8 *, SElement8 *, SCompare)` | `void std::sort<CIntelligentPointer<CThing const> *, bool (__fastcall *)(CIntelligentPointer<CThing const>, CIntelligentPointer<CThing const>)>(CIntell...` | descriptive: one-source:caller-binding |
| 0x00963810 | `bool CIsImposterHit::operator()(void) const` | `bool CAIStateGroup_VersusScorpionKing::FindChargeEvent(void)` | PDB |
| 0x00968230 | `bool CAIStateGroupTavernKeeperMethods::WalkToPoint(C3DVector const &, CRightHandedSet const &)` | `bool CAIStateGroup_TavernKeeper::WalkToPoint(C3DVector const &, CRightHandedSet const &)` | PDB |
| 0x00984A20 | `long CAIStateGroup_OpinionReactionRoot::WatchUpdate(void)` | `bool CAIStateGroup_OpinionReactionRoot::WatchUpdate(void)` | PDB |
| 0x00984B40 | `bool COpinionReactionRecord::IsTargetValidAndDistant(void)` | `bool CAIStateGroup_OpinionReactionRoot::CommentToSelfIsRunnable(void)` | PDB |
| 0x00988350 | `void CShaderRenderManager_SetViewTransform(CShaderRenderManager *, int, SrcMat const *)` | `void CShaderRenderManager::SetViewTransform(CMatrix3x4 const &)` | PDB |
| 0x009887B0 | `void CShaderRenderManager::SetVSMatrixConstantTransposed(unsigned long, CMatrix const *, unsigned long)` | `void CShaderRenderManager::SetVSMatrixConstantTransposed(long, CMatrix3x4 const &, unsigned long)` | PDB |
| 0x0098B230 | `void CShaderRenderManagerRegisterLayoutView::RegisterVertexShaderConstantLayout(int, CVertexShaderConstantLayout *)` | `void CShaderRenderManager::RegisterVertexShaderConstantLayout(long, CVertexShaderConstantLayout const *)` | PDB |
| 0x0098B280 | `void UnregisterVertexShaderConstantLayouts(Self *)` | `void CShaderRenderManager::UnregisterVertexShaderConstantLayouts(void)` | PDB |
| 0x0098D870 | `void CRetailVector_0098d870::Resize_CRetailVector_0098d870(unsigned long, long const &)` | `void std::vector<CVertexShaderConstantLayout const *>::resize(unsigned int, CVertexShaderConstantLayout const *const &)` | descriptive: best-evidence:header-template-instance |
| 0x00991E10 | `@DeleteIfSet@4` | `void CCountedPointer<CLipSyncDataBank>::DeleteData(void *)` | descriptive: one-source:caller-binding |
| 0x00993F60 | `void CDataOutputStream_Methods::WritePixelFormat(CPixelFormat_Calls *)` | `void CDataOutputStream::WritePixelFormat(CPixelFormat const &)` | PDB |
| 0x00995770 | `CDateAndTime CDataInputStreamReader::ReadDateAndTime(void)` | `CDateAndTime CDataInputStream::ReadDateAndTime(void)` | PDB |
| 0x00995EB0 | `void CDataOutputStream::Write(CByteBlock const &)` | `void CDataOutputStream::Write(CMemoryDataOutputStream const &)` | PDB |
| 0x009B1FF0 | `pair<unsigned long, CRegisteredModeInfo> * CVectorMap<unsigned long, CRegisteredModeInfo, CKeyPairCompareLess<unsigned long, CRegisteredModeInfo>>::Up...` | `std::pair<unsigned long, unsigned long> const * CVectorMap<unsigned long, unsigned long, CKeyPairCompareLess<unsigned long, unsigned long>>::UpperBoun...` | descriptive: one-source:caller-binding |
| 0x009B5160 | `std::_Rb_tree_iterator<std::pair<unsigned long const, CIVCountedPointer<CIVCountedPointeeBase>>> std::_Rb_tree<unsigned long, std::pair<unsigned long ...` | `std::_Rb_tree_iterator<std::pair<unsigned long const, CDefPointer<CDefClassBase>>, std::_Nonconst_traits<std::pair<unsigned long const, CDefPointer<CD...` | descriptive: one-source:caller-binding |
| 0x009B77B0 | `void N009b77b0::_Push_heap<N009b77b0::pair<unsigned long, N009b77b0::CDefinitionManager::CDefClassInfo> *, int, N009b77b0::pair<unsigned long, N009b77...` | `void std::__push_heap<std::pair<unsigned long, CDefinitionManager::CDefClassInfo> *, int, std::pair<unsigned long, CDefinitionManager::CDefClassInfo>,...` | descriptive: one-source:caller-binding |
| 0x009B8CA0 | `void sort_heap(SDefClassInfoEntry *, SDefClassInfoEntry *, CKeyPairCompareLess)` | `void std::sort_heap<std::pair<unsigned long, CDefinitionManager::CDefClassInfo> *, CKeyPairCompareLess<unsigned long, CDefinitionManager::CDefClassInf...` | PDB |
| 0x009C8470 | `void CGroupEntry::ReadFromDataStream(InputReader &)` | `void NGameText::CGroupEntry::ReadFromDataStream(CDataInputStream &)` | PDB |
| 0x009CB7D0 | `void std::vector<NGameText::CTextTag>::resize(unsigned int)` | `void std::vector<NGameText::CTextTag>::resize(unsigned int)` | PDB |
| 0x009CBF60 | `void CMapsAndRegionsDialog::OpenMapDialog(long, long, long)` | `void CBankFile::ReadData(unsigned long, void *, unsigned long) const` | PDB |
| 0x009CC350 | `long CBankFile_Retail::GetMaxEntryIndex(void) const` | `long CBankFile::GetMaxEntryIndex(void) const` | PDB |
| 0x009FD1E0 | `void CGraphicHeader::Save(CDataOutputStream *)` | `void CGraphicDataBank::CGraphicHeader::Save(CDataOutputStream &) const` | PDB |
| 0x00B3B6D0 | `void CEngineResourceManagerNative::SetupVertexShaderResource(EShaderBankNo, CCharString const &, CVertexShaderInput const &)` | `void CEngineResourceManager::SetupVertexShaderResource(EShaderBankNo, CCharString const &, CVertexShaderInput const &)` | PDB |
| 0x00DFDE30 | `CRetailVector_CScriptThing_Retail_00dfde30::CRetailVector_CScriptThing_Retail_00dfde30(CRetailVector_CScriptThing_Retail_00dfde30 const &)` | `std::vector<CScriptThing>::vector<CScriptThing>(std::vector<CScriptThing> const &)` | PDB |

- Catalog names: 64 modules and 76 names of the oracle table are respelt with their homes; 73 manifest lines.
- TABLE_ADD.tsv takes out three dead lines of reloc_bindings.tsv: 0x007F76E0, 0x006E7B80 and 0x007E74D0 had a second name there that no landed object binds.

## 2. Headers (switches `FABLE_RETAIL_.._ONE`, off by default)

| Header | Rows that read it, on any way, by source or test |
|---|---|
| engine/CDataOutputStream.h | 6,202 |
| engine/CThingBodyReorienter.h | 3,832 |
| engine/CBankFile.h | 1,527 |
| engine/CRandomAppearanceMorph.h | 990 |
| engine/CCombatSequenceBase.h | 424 |
| engine/CHitParameters.h | 204 |
| engine/NEntityEvents_CEventHitBase.h | 139 |
| engine/CDefendingCombatantInfo.h | 137 |
| engine/CTCSpecialAbilities.h | 115 |
| engine/CEnvironmentSpellEffectInterpolator.h | 100 |
| engine/CAIStateGroup_OpinionReactionRoot.h | 95 |
| engine/CTCBulletTime.h | 28 |
| engine/CTCBerserk.h | 23 |
| engine/CFileFormatBrush.h | 23 |
| engine/CTCWillLightning.h | 22 |
| engine/CTCHeroSpecialMovement.h | 15 |
| engine/CTCFireballSpell.h | 9 |
| engine/CTCBoastingPodium.h | 6 |
| engine/CEnginePrimitiveAnimatingMesh.h | 5 |

Every block stands in the class that owns the member (hdrclass.py, 21 blocks). One line of engine/CTCHeroSpecialMovement.h outside a switch changes its spelling, not its text for the compiler: `FABLE_STATIC_ASSERT` becomes `FABLE_STATIC_ASSERT_AT` with the old line number.

## 3. Evidence

On the built objects (stage of this kit, the objects of the LAND_BUILDER run):

- Against Fable.exe alone (exekit.sh, rc 0): 185 of 185 objects EQUAL, all bytes and every relocation's target, by both readers (exe.py, retail.sh).
- Pre-check PASS, LAND_BUILDER PASS (logs/precheck.log, logs/land_check.log); kit tests 185 of 185 PASS (logs/kit_tests.log).
- Steps 7c and 7d on the objects of HEAD and of the build: 185 pass, 0 stop. home_change.py --report: 185 measured, 36 changed (the 34 instances and the 2 stated homes above), 149 unchanged.
- Step 6b: 0 clashes, 0 outside copies. Call targets: 892 references, 0 BAD; 2 are HEAD's own second names (0x008E8A10, a row of C_ONE_10; 0x004046B0 in 0x009AE150, as in HEAD's object).
- Class tables: 16 objects, vtgate2 as at HEAD or better (0x008AC180 above).

On the trial objects, before the build:

- Against Fable.exe alone: 184 of 184 rows EQUAL (`retail.sh`); `exe.py` 183 equal, 0 other bytes, 1 other `?A0x` number (0x008E7E10); section alignment as in Fable.exe: 184. 0x0081BBD0 is equal too.
- Tests: 184 pass, 180 of them alone and 4 with the row's object; the test of 0x0081BBD0 passes.
- leafeq.py: 184 of 184 own functions unchanged under the kit's names.
- Pre-check (land_check.sh with LAND_PRE=1) at 9be94d1dff: PASS. The tracker moves are the 187 of EXPECTED_ADD.tsv: 104 to agree_pdb, 83 to agree_descriptive; 0 addresses gain a name outside the list.
- Reader of gate step 6b, in a tree of real files, on 185 objects: 0 clashes; 196 landed or kit objects hold a copy of a new own name, all pick-any and identical. One old debt of HEAD stays: 0x006622D0 holds a copy of `IsPerformingAnyAction` 0x006622A0.
- Gate step 5 (pk_all): 0 findings.
- Header proof (equiv_check.py) at 9be94d1dff: the 9,671 rows that read one of the 19 headers, source and test: 0 preprocessed texts differ.

## Not checked

- The links with all landed objects and the full gate (account A, at the landing).
- Errors put into the objects.

## Landing

- Queue subject: `land: 187 functions with several names or a stand-in name have one name each now (C_ONE_02)`
- No line of DIFFCOPY_OK.txt, so no pair for order_link.py.
