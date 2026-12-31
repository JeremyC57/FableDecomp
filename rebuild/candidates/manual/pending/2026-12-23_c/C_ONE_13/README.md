# C_ONE_13: 45 addresses with several names or a stand-in keep one

Account C kit. 71 rows, 3 respelled tests, 8 shared headers with new text behind 9 switches that are off by default. No own function changes a byte. No new row, no new header, no flag change, no new `_<address>` name.

**On top: open work and what needs reading**

- **OPEN WORK, 43 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"): 0x0042D201 0x00487B80 0x0049C9B0 0x004A3740 0x005248B0 0x0052B270 0x0052BD10 0x0052C630 0x0057ADF7 0x0057F70F 0x0059D1B1 0x005A3734 0x005A8175 0x005B1A43 0x005B1A8D 0x005C0E81 0x005E0300 0x005EDE7F 0x0063E950 0x006412B0 0x00669CB0 0x006DD580 0x006E9450 0x00738980 0x00854DD0 0x0085AD30 0x00867F60 0x00867FE0 0x008A89D0 0x008C7B30 0x00902233 0x0093DCD0 0x0093FBC0 0x00940180 0x00940820 0x0094CA80 0x0094D480 0x0094EF90 0x00960F80 0x009612F0 0x009614A0 0x00968BC0 0x00968E00. These are not evidence and not counted as passed: a test on the row's own object is still to be written for each. The conditions were measured by script for every one (logs/COPY_ROWS.tsv).
- **20 rows change in names or in one expression only** and keep the old test too (reason "names only"). Eight rows have a test that links their object: 0x0057F78F 0x00755A30 0x0049D870 0x004A21F0 0x008571C0 0x0093FA30 0x00940530 0x00940750; 0x0049D870 0x004A21F0 0x008571C0 are respelled with the names.
- **OPEN WORK, 14 used copies in two rows differ from Fable.exe** (as at HEAD: same bytes, same relocations; the kit does not make them and does not cure them). 0x005A3734 and 0x005A8175 each hold and call an own copy of `_Rb_global<bool>::_M_increment` 0x004292C0, `CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound` 0x0040F020 and its const form 0x004365B0, the constructors of `pair<CWideString, long>` 0x005B12F4 and of the map's value 0x005B17C6, `map::insert` 0x005B2EC4 and `map::operator[]` 0x005B3100.
- **OPEN WORK, four strong copies of ordinary functions stay as at HEAD** (unchanged, and equal to Fable.exe). 0x005248B0 holds `CEntityRuntimePersistence::AddPersistedDeadEntity` 0x00520330 (95 bytes) and `CEntityRuntimePersistence::SetGamePersistentScript` 0x005237F0 (111 bytes); 0x005A3734 and 0x005AECC0 each hold `CTCInventoryTrade::GetMenuBranchFromDefIndex` 0x0059B79A (897 bytes). They go when the rows of one file become one file text.
- **Two homes go from strong to pick-any with a line of their own** (HOME_CHANGE.tsv). 0x00960F80, the constructor of `CThingFilter_IsOpinionSourceWithFreshDeed`: in Fable.exe the ordinary functions of the file stand together from 0x00960070 to 0x00960F00 (`CAIStateGroup_DeedReactionRootFromSleep::IsRunnable`, lines 493-532, the last one of the file); the constructor (line 52) and operator() (lines 54-73) come behind all of them, in front of the template function 0x00961080. An ordinary member would stand in front, so it is written in the class body. FableWin's object has the same order (the constructor is number 5, `IsRunnable` number 2). 0x0049C9B0 `CWorld::SetGuildSealRecallPos` is inline in world.hpp (FableWin.pdb, line 596). The template instances 0x0042CE29, 0x005CC6C0, 0x0093FA30, 0x00940530 and 0x00940750 become pick-any by their kind.
- **0x0057F70F and 0x005C0E81 join for the link order.** Each holds an unused copy of `CPersistTraits<long>::TransferOut` 0x005CC6C0, built for size, and both stand in front of the home in link_order.txt (lines 9990 and 11106, the home 11279); with the home's right name the linker would take the wrong copy. The copy is written as an explicit definition in the mode of its home now.
- **0x0057F78F and 0x00755A30 join for the same home.** They had 0x005CC6C0 under its old name (const member, `long const*`), so that name would have stayed in the repository. They take the PDB name `CPersistTraits<long>::TransferOut(CPersistContext&, CCharString&, long const&)`; their copies equal the home.
- **Eight rows join because a home of the kit gets its name and they hold a copy of it.** 0x0093FA30, 0x00940530 and 0x00940750 are the constructors of `CIntelligentPointer` for the three village tasks. 0x005248B0 (homes 0x0052BD10, 0x0052C630), 0x0059D1B1, 0x005A3734 and 0x005A8175 (home 0x005B1A8D) and 0x005AECC0 (home 0x005B1A43) get only what makes that copy equal to its home. 0x005248B0, 0x0059D1B1, 0x005A3734 and 0x005A8175 are planned in later kits; the rest of those plans stays open.
- **0x013B89BC is `CWorld::Frame`** (Ego_d.pdb, protected static long). 0x0049E200 `CWorld::GetChecksum` had it under the invented name `g_WorldChecksumSalt`, 0x0049F180 under `g_WorldFrame`; six rows had it as a private member.
- **0x013B8C38 is `CAnimationEntry::RegisteredComponentDefaults`.** The seven `GetComponent` rows (0x005E0300 0x00669CB0 0x00738980 0x0085AD30 0x00867F60 0x00867FE0 0x008C7B30) named a stand-in object `g_DefaultAnimComponents` 8 bytes in front of it (0x013B8C30, which has no name any more). DATA_ADDEND.tsv holds this one pair, for these seven rows only: 0x013B8C30 + 8 = 0x013B8C38, proved by leafeq.py --data-addend. They use the template of engine/CAnimationEntry.h now; the address in the code is the same, only the name and the number added to it change.
- **0x00854DD0 had bodies of its own for `CThing::GetPos` and `CThingPhysical::IsInRange` 0x006A4DF0.** Both are only declared now, as everywhere else; the function reads the radius through the shared class.
- **Copies without a home: 319 in 43 rows** (logs/COPY_NOHOME.tsv). Same bytes found in Fable.exe: 110 (no proof of the name); not found: 38; too short to search: 171.
- **Casts:** 10 rows have one cast more than at HEAD (0x005B1A43 0x005B1A8D 0x005E0300 0x00669CB0 0x00738980 0x00867FE0 0x008445A0 0x0094EF90 0x00961550 0x00968E00): the right callee takes or returns the base class.
- **Scaffolding, not retail** (each place says so in the source): explicit specialisations that give one copy the bytes of its home (0x00854DD0, 0x005A3734, 0x005A8175, 0x005AECC0, 0x0063E950), a helper in an unnamed namespace in 0x00960F80 that makes the compiler write the inline constructor.

**New inline controls** (each one taken out once and measured on the row's object)

- 0x0042D201: FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE; without it the compiler does not write the function under its name.
- 0x0052C630: noinline by FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL; without it the own function differs.
- 0x005248B0: FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL and FABLE_RETAIL_STLP_VECTOR_C; without the first the used copy of `resize` differs from its home 0x0052C630, without the second the used copy of `__copy` from 0x0052BD10.
- 0x0057F70F, 0x0057F78F and 0x005C0E81: optimize "" round `CPersistTraits<long>::TransferOut` (forceinline, as at HEAD); without it the unused copy differs from its home 0x005CC6C0.
- 0x0059D1B1: optimize "y" at the end of the file, where the compiler takes it for template members; without it the used copy of `_M_find` differs from its home 0x005B1A8D.
- 0x005A3734 and 0x005A8175: optimize "y" round an explicit specialisation of `_M_find`; without it the used copy differs from its home 0x005B1A8D.
- 0x005AECC0: `inline` in front of the specialisation of `_M_find` that stood there; without it the copy is a strong function beside its home 0x005B1A43.
- 0x0063E950: forceinline on the specialised test of the bound filter; without it the used copy of `GetAllThingsInRoughArea` differs from its home 0x0063FD40. Forceinline on its helper `Overlaps`; without it the unused copy of the bound filter differs from its home 0x0063F2C0. FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE gives the class the member that the shared template calls; without it the row does not compile.
- 0x00854DD0: optimize "s" round the specialisations of `_M_erase`, `clear` and the destructor of the damage tree; without it the used copy of the constructor of `CHitParameters` differs from its home 0x00789238.
- 0x00902233: forceinline by FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR and FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE; without either the own function differs (the row's own class had both as forceinline). Optimize "" at the end of the file; without it the unused copies of 0x0044AA60 and 0x0048BD00 differ from their homes.
- 0x0093DCD0: FABLE_RETAIL_CCOMBATMANAGER_GETCOMBATANTINFO_INLINE gives the class its inline accessors; without it the row does not compile.

## 1. What changes

71 rows. 20 functions take another name; the others keep theirs and only call by better names. Shared headers: 8 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ONE_13.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0042CE29 | `SResult CForwarder_0042ce29::Forward_CForwarder_0042ce29(SHandle, void *)` | `std::_Rb_tree_iterator<std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Nonconst_traits<std::pair<NUISystem::CManager::EUsedKeys const, long>>> std::map<NU...` | descriptive: one-source:caller-binding |
| 0x0042D201 | `long & std::map<NUISystem::CManager::EUsedKeys, long, std::less<NUISystem::CManager::EU...` | `long & std::map<NUISystem::CManager::EUsedKeys, long, std::less<NUISystem::CManager::EUsedKeys>>::operator[](NUISystem::CManager::EUsedKeys const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00487B80 | `void CClass_00487b80::AssignTarget_00487b80(CBaseObject *)` | `void CPlayer::SetPlayerCharacter(CThingPlayerCreature *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0049C9B0 | `void CTCCoopSpirit_ApplyMovementVector(CTCCoopSpirit *, int, C3DVector const *)` | `void CWorld::SetGuildSealRecallPos(C3DVector const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0049E200 | `unsigned long CWorld_Methods::GetChecksum(void)` | `unsigned long CWorld::GetChecksum(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0052B270 | `void CThingSearchToolsMethods::GetAllThings<CThingAICreature, CResultVector<CThingAICre...` | `void CThingSearchTools::GetAllThings<CThingAICreature, std::vector<CThingAICreature *>, CThingFilter_None>(CThingFilter_None const &, std::vector<CThingAICreature *> &...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0052BD10 | `NThingManager::CEntityScriptInfo * std::__copy<NThingManager::CEntityScriptInfo *, NThi...` | `NThingManager::CEntityRuntimePersistence::CEntityScriptInfo * std::__copy<NThingManager::CEntityRuntimePersistence::CEntityScriptInfo *, NThingManager::CEntityRuntimeP...` | descriptive: best-evidence:header-template-instance |
| 0x0057ADF7 | `void CTCHeroStats_Retail::RemoveHousePosition(CRegion const *, C3DVector const &)` | `void CTCHeroStats::RemoveHousePosition(CRegion const &, C3DVector const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005B1A43 | `std::_Rb_tree_node<std::pair<NUISystem::CComponent *const, NUISystem::CList *>> * std::...` | `std::_Rb_tree_node<std::pair<NUISystem::CComponent *const, NUISystem::CList *>> * std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, NUISys...` | descriptive: best-evidence:header-template-instance |
| 0x005B1A8D | `std::_Rb_tree_node<std::pair<NUISystem::CComponent *const, std::pair<CWideString, long>...` | `std::_Rb_tree_node<std::pair<NUISystem::CComponent *const, std::pair<CWideString, long>>> * std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *con...` | descriptive: best-evidence:header-template-instance |
| 0x005CC6C0 | `void CPersistTraits<long>::TransferOut(CPersistContext &, CCharString &, long const *) ...` | `void CPersistTraits<long>::TransferOut(CPersistContext &, CCharString &, long const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005EDE7F | `int CTCInventoryAbilities_GetAbilityGraphicIndex(CTCInventoryAbilities *, void *, int)` | `long CTCInventoryAbilities::GetAbilityGraphicIndex(EHeroAbility) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00641260 | `void CTCLight::AttachParticles(void)` | `void CTCLight::AttachParticles(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006A4DF0 | `long CThingPhysical::IsInRange(C3DVector const &, float)` | `bool CThingPhysical::IsInRange(C3DVector const &, float) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006B8410 | `void CClass_006b8410::GetTarget_006b8410(void)` | `void CEnvironmentSpellEffectInterpolator::ClearScreenFilters(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006DD580 | `void GFSerialiseVectorBinaryIn<CAttackHistoryCombo>(CMemoryDataInputStreamReader &, std...` | `void GFSerialiseVectorBinaryIn<CAttackHistoryCombo>(CMemoryDataInputStream &, std::vector<CAttackHistoryCombo> &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006E9450 | `bool CCombatManager_Retail::IsCreatureWithValidMeleeCombatSequence(CThingCreatureBase_R...` | `bool CCombatManager::IsCreatureWithValidMeleeCombatSequence(CThingCreatureBase const &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0093DCD0 | `bool CCombatStateMethods::IsEnemyCreatureInCombatPosition(void)` | `bool CAIStateGroup_MeleeCombatNearby2::IsEnemyCreatureInCombatPosition(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0094D480 | `void CAIStateGroupWithBuilding_0094d480::Cleanup(void)` | `void CTCTavernGame::UnRegisterGameMaster(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00960F80 | `CThingFilter_IsOpinionSourceWithFreshDeed::CThingFilter_IsOpinionSourceWithFreshDeed(CB...` | `CThingFilter_IsOpinionSourceWithFreshDeed::CThingFilter_IsOpinionSourceWithFreshDeed(CThingAICreature *, long, unsigned __int64)` | FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0040F020 | `std::pair<ETCInterfaceType, CTCBase *> * CVectorMap<ETCInterfaceType, CTCBase *, CKeyPairCompareLess<ETCInterfaceType...` | 0x006412B0 |
| 0x0042AE0E | `std::_Rb_tree_node<std::pair<NUISystem::CManager::EUsedKeys const, long>> * std::_Rb_tree<NUISystem::CManager::EUsedK...` | 0x0042D201 |
| 0x0042C1C1 | `std::_Rb_tree_iterator<std::pair<NUISystem::CManager::EUsedKeys const, long>, std::_Nonconst_traits<std::pair<NUISyst...` | 0x0042CE29 |
| 0x0049C770 | `std::list<CClass *> const & CThingSearchTools::PeekClassList(void) const` | 0x0052B270 |
| 0x00515CC0 | `void std::vector<CThingAICreature *>::_M_insert_overflow(CThingAICreature **, CThingAICreature *const &, std::__true_...` | 0x0052B270 |
| 0x0057FD32 | `std::pair<CRegion const *, C3DVector> * std::vector<std::pair<CRegion const *, C3DVector>>::erase(std::pair<CRegion c...` | 0x0057ADF7 |
| 0x0063FD40 | `void CThingSearchTools::GetAllThingsInRoughArea<CThing, std::list<CThing *>, CFilter_Bind2<CThingFilter_OverlappingCi...` | 0x0063E950 |
| 0x006590D4 | `CVillageTaskHorn * CTCVillage::GetBestHornTaskForThing(CThing const &)` | 0x00940820 |
| 0x006590E4 | `CVillageTaskPickCrops * CTCVillage::GetBestCropTaskForThing(CThing const &)` | 0x00940180 |
| 0x006590F4 | `CVillageTaskSecuritySweep * CTCVillage::GetBestSecuritySweepTaskForThing(CThing const &)` | 0x0093FBC0 |
| 0x006DC6A0 | `void CPersistTraits<CAttackHistoryCombo>::TransferBinaryIn(CMemoryDataInputStream &, CAttackHistoryCombo &)` | 0x006DD580 |
| 0x006DD4A0 | `void std::vector<CAttackHistoryCombo>::resize(unsigned int)` | 0x006DD580 |
| 0x0085AD30 | `void CAnimationEntry::GetComponent<CAnimComponentStrikeSpeedMultiplier>(CAnimComponentStrikeSpeedMultiplier **)` | 0x008571C0 |
| 0x00867F60 | `void CAnimationEntry::GetComponent<CAnimComponentFollowingOnAnimFilter>(CAnimComponentFollowingOnAnimFilter **)` | 0x008664F0 |
| 0x008FCF40 | `void CAIStateGroupBase::Terminate(void)` | 0x00911F00 |
| 0x008FCF90 | `CPlayerManager & CAIStateGroupBase::GetPlayerManager(void) const` | 0x00911F00, 0x00927C80, 0x009612F0, 0x009614A0, 0x00961550 |
| 0x009498B0 | `void CAIStateGroup_GoToPub::OnReplace(void)` | 0x0094CA80 |
| 0x01231C4C | `const CIntelligentPointer<CThingPlayerCreature>::`vftable'` | 0x00487B80, 0x00902233, 0x0094EF90, 0x009612F0, 0x009614A0 |
| 0x0123E7E0 | `const CIntelligentPointer<CThingAICreature>::`vftable'` | 0x0094D480, 0x00960F80, 0x00968BC0, 0x00968E00 |
| 0x0128B098 | `const CIntelligentPointer<CVillageTaskSecuritySweep>::`vftable'` | 0x0093FBC0 |
| 0x0128B0A0 | `const CIntelligentPointer<CVillageTaskPickCrops>::`vftable'` | 0x00940180 |
| 0x0128B0A8 | `const CIntelligentPointer<CVillageTaskHorn>::`vftable'` | 0x00940820 |
| 0x013B89BC | `long CWorld::Frame` | 0x0049D870, 0x0049D880, 0x0049E200, 0x0049F180, 0x0049F4C0, 0x004A21F0, 0x004A3740, 0x004A5A40 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x0042CE29 _unattributed -> std::map<NUISystem::CManager::EUsedKeys, long, std::less<NUISystem::CManager::EUsedKeys>, std::allocator<std::pair<NUISystem::CManager::EUsedKeys const, long>>>, 0x0042D201 std::map<NUISystem::CManager::EUsedKeys, long> -> std::map<NUISystem::CManager::EUsedKeys, long, std::less<NUISystem::CManager::EUsedKeys>, std::allocator<std::pair<NUISystem::CManager::EUsedKeys const, long>>>, 0x00487B80 _unattributed -> CPlayer, 0x0049C9B0 CTCCoopSpirit -> CWorld, 0x005B1A43 std::_Rb_tree -> std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, NUISystem::CList *>, std::_Select1st<std::pair<NUISystem::CComponent *const, NUISystem::CList *>>, std::less<NUISystem::CComponent *>, std::allocator<std::pair<NUISystem::CComponent *const, NUISystem::CList *>>>, 0x005B1A8D std::_Rb_tree -> std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, std::pair<CWideString, long>>, std::_Select1st<std::pair<NUISystem::CComponent *const, std::pair<CWideString, long>>>, std::less<NUISystem::CComponent *>, std::allocator<std::pair<NUISystem::CComponent *const, std::pair<CWideString, long>>>>, 0x006B8410 _unattributed -> CEnvironmentSpellEffectInterpolator, 0x0094D480 CAIStateGroupWithBuilding_0094d480 -> CTCTavernGame.

**Tests.** 63 rows keep their old test (MODEL_TESTS.tsv: 20 change in names only, 43 have other classes round an unchanged function); 3 tests link their object and are respelled.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 9, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00487B80, 0x00902233, 0x0093FBC0, 0x00940180, 0x00940820, 0x0094D480, 0x0094EF90, 0x00960F80, 0x009612F0, 0x009614A0, 0x00968BC0, 0x00968E00.
- Slot names against the homes: all 167 slots of the 18 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x005A3734: `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` (home 0x004292C0, 48 bytes)
  - 0x005A3734: `??0?$pair@VCWideString@@J@std@@QAE@ABU01@@Z` (home 0x005B12F4, 30 bytes)
  - 0x005A3734: `?insert@?$map@PAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@` (home 0x005B2EC4, 29 bytes)
  - 0x005A3734: `??0?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@QAE@ABQAVCComponent@NUISystem@@ABU?$pair@VCWideString@@J@1@@Z` (home 0x005B17C6, 31 bytes)
  - 0x005A3734: `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@P` (home 0x004365B0, 64 bytes)
  - 0x005A3734: `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@P` (home 0x0040F020, 64 bytes)
  - 0x005A3734: `??A?$map@PAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pa` (home 0x005B3100, 110 bytes)
  - 0x005A8175: `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` (home 0x004292C0, 48 bytes)
  - 0x005A8175: `??0?$pair@VCWideString@@J@std@@QAE@ABU01@@Z` (home 0x005B12F4, 30 bytes)
  - 0x005A8175: `?insert@?$map@PAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@` (home 0x005B2EC4, 29 bytes)
  - 0x005A8175: `??0?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@QAE@ABQAVCComponent@NUISystem@@ABU?$pair@VCWideString@@J@1@@Z` (home 0x005B17C6, 31 bytes)
  - 0x005A8175: `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@P` (home 0x004365B0, 64 bytes)
  - 0x005A8175: `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@P` (home 0x0040F020, 64 bytes)
  - 0x005A8175: `??A?$map@PAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pa` (home 0x005B3100, 110 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??$Transfer@VC3DVector@@@CPersistContext@@QAEXPBDAAVC3DVector@@@Z` (home 0x00485B44) in 0x0049F4C0
  - `??$GetTC@VCTCBase@@@CThing@@QAE_NW4ETCInterfaceType@@PAPAVCTCBase@@@Z` (home 0x005943A2) in 0x004A3740
  - `??8_Rb_tree_base_iterator@std@@QBE_NABU01@@Z` (home 0x0041C820) in 0x0059D1B1, 0x005A3734, 0x005A8175
  - `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` (home 0x004118C0) in 0x005A3734, 0x005A8175, 0x005AECC0
  - `??9_Rb_tree_base_iterator@std@@QBE_NABU01@@Z` (home 0x0041C830) in 0x005A3734, 0x005A8175
  - `?GetPItem@?$CIntelligentPointer@VCThing@@@@QBEPAVCThing@@XZ` (home 0x00A01B50) in 0x008445A0
- On trial objects before the build: 71 of 71 rows equal to Fable.exe, 0 other targets, 0 other strings (exe.py and retail.sh).
- The preprocessed text of the readers of the eight headers is that of HEAD.
- The names that the kit takes away stand in no landed object outside the kit (orphan_check.py).

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00515CC0: 0x0052B300, 0x006186F0, 0x00618790; 0x0052B270: 0x0051F980.
- A test on the row's own object for each of the 43 rows named on top; the 14 copies in 0x005A3734 and 0x005A8175.
- Homes that wait, each with its rows in a later kit: 0x00477428 (22 rows outside hold a used copy, with 0x004773F1 0x004774D6 0x00450E3A 0x0045EFE5), 0x0051C110 with 0x0051C800 (0x00507070 and the homes 0x00518C00 and 0x00518C90 belong to it), 0x00429CFB with 0x005FF190 (one unit with 0x0060C900 and 0x0060EEB0, which define the same ordinary function).

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 71.
- Behaviour tests (`logs/kit_tests.log`): 71 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 22 rows pass, 0 stop.
- Call targets (step 4c): C_ONE_13: 1904 references, 0 BAD, 0 BAD VALUE, 2 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ONE_13: 71 rows read, 230 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 71 row objects, 0 clashes; 44 new self names, 66 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ONE_13 renamed homes 43 call sites 953 groups to look at 8
- Local classes (`local_models.py`): 71 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 1579 names, 0 wrong.
- The builder's check (`LAND_BUILDER=1 land_check.sh`: steps 0 to 6b, the tracker and the size guard) passed on FullDecomp-C b468566204 (`logs/land_check.log`, last line). Steps 7b, 7c and 7d and the selection report were read ahead on its objects, without a stop.
- **Selection change (step 7d).** 7 homes, 0x0042CE29, 0x0049C9B0, 0x005CC6C0, 0x0093FA30, 0x00940530, 0x00940750, 0x00960F80, go from strong to pick-any: 5 template functions and members of class templates (0x0042CE29, 0x005CC6C0, 0x0093FA30, 0x00940530, 0x00940750), 2 with the reason in HOME_CHANGE.tsv (0x0049C9B0, 0x00960F80).
- The builder's check (LAND_BUILDER=1: steps 0 to 6b, the tracker, the size guard) passed on this stage on b468566204 (`logs/land_check.log`); the full gate runs once, at the landing.

## Landing

- Queue subject: land: functions and data with several names or a stand-in name have one name each now (71 rows)
- Body: Names kit, 71 rows. Every address that the kit names is called by one name in all rows of the kit. The names come from the PDBs; the STLport instances that no PDB has are named by their types, with a line in the table of descriptive names. Eight shared headers get text behind new switches that are off by default. No function changes its own bytes.
