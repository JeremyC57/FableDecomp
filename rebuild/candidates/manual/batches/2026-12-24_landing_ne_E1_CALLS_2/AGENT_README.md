# E1_CALLS_2: 79 rows call landed functions by their own names

Built at a238cc3bbc with `respell_batch.py prep / build --hand --headers` (edits: `logs/edits.patch`). No function byte changes.

**Problem.** The code of these rows calls a landed function by a name that the function does not have: an invented name, or the right function with other parameter or return types. A linker finds no such function, or a stand-in that is bound to it by hand.

**Change.** 79 rows of the research list RS6 (G003, G004) use the name of the landed function now. For each line the place in Fable.exe was read: the call goes to the address in the table, and that address is the landed row with the new name. The class is declared by its shared header where one exists.

**Shared headers.** Declarations only, each under its own new switch: `CCombatSequenceBase.h`, `CCreatureAction_DropWeapon.h`, `CMainGameComponent.h`, `CQuestManager.h`, `CTCCombat.h`, `CTCPerceiveThing.h`, `CTCTargetingAI.h`, `CThingAICreature.h`, `CThingBuilding.h`, `CThingCreatureBase.h`. Nothing else in them changes.

**Three landed names were wrong.** RS6 would have handed them to the callers. Each came from another function with the same bytes; the rows stood on no list and take their PDB names here (Ego_r.pdb and FableWin.pdb):
- 0x004AFDB0 is CQuestManager::RemoveAllAvailableQuestCards (was CEngine::ChangeCameraAngle): it clears the CQuestCard list at +0x58 and sets QuestCardsNeedUpdating at +0x8F; Ego_r has the same 20 bytes of size; its only caller is CGameScriptInterface::RemoveAllAvailableQuestCardsFromGuild 0x00891510.
- 0x008B0600 is CCombatSequenceBase::IncrementActionIndex (was CGameScriptThing::DecrementScriptCounter): it stands right before IsZoneValid, as in Ego_r's object file (4 bytes there too), and raises CurrentActionIndex; its only caller 0x006EA540 calls it on the current combat sequence.
- 0x007F6150 is CTCTargetingAI::HasThingsToNotAttack (was CTCUserActionPointBase::IsActionPointFree): it reads the list at +0x48 that its neighbour ClearAllThingsToNotAttack 0x007F6160 clears; its only caller 0x00911A00 asks the targeting component.
`modck.py` (class against neighbours) and `pdb_sig_check.py` (signature against the PDBs) found no other doubtful name in this kit; the one line pdb_sig_check.py prints is an STLport vector::erase, whose iterators are plain pointers in retail.

**Tests that follow the names.** 0x00850310 stubs the callee under its new name, 0x0077D3E0 calls the row as the member that it is now; 0x004AFDB0 checks the quest card function in place of the camera function and prints the same pass marker. Each test checks as much as before.

**Two rows left out.** 0x007EA2D0 (CTCTargeted::GetNumTargetPoints): the landed row 0x007EA580 defines the same function in its own source, because retail expands it there; both belong into one unit. 0x0065D8D0 (copy constructor of CCountedPointer<CVillageTaskSecuritySweep>): the landed row 0x00659800 calls a copy of its own that differs from this home. Both come in later kits.

**One partial move.** 0x0065D8F6 has its PDB name now; its caller 0x0065F3FE (a list node function on the open list HS) still uses an invented name, so the tracker counts the address as split until that row follows.

**One copy cured.** 0x0065196C called its own copy of `LowerBound` (home 0x004365B0), compiled with the file's size flags. It takes the shared header's switch for the owner's flags; the copy equals Fable.exe now.

**Nine class tables stay short.** 0x00855C40, 0x008BC0C0, 0x008BD040, 0x008CE3F0, 0x008E4AD0, 0x0094E5F0, 0x009534D0, 0x00956760 and 0x0096C6E0 are constructors whose local class has only its destructor. Here only the call of the deleting destructor changes, to ~CCombatActionBase 0x0062E900, as in Fable.exe. Their tables give the verdict they gave before.

| | |
|---|---|
| rows | 79 |
| names corrected | 71 |
| rows that change their own name | 14 |

## Per line
| row | name in the code at HEAD | now | Fable.exe | basis |
|---|---|---|---|---|
| 0x0065196C | `CGuiDef * PeekGuiDef(void)` | `static CPlayerGuiDef const & CPlayerGui::PeekGuiDef(void)` | 0x00438570 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0065A852 | `void CTCEnemy::RemoveEnemyThing(CThing *)` | `void CTCEnemy::RemoveEnemyThing(CThing const *)` | 0x0076CC00 | B settles it (O2_2); Fable.exe: 1 uses go to the row |
| 0x0065D8F6 | `CCountedPointer<CUnprovenPointee_0065d8f6>::CCountedPointer<CUnprovenPointee_0065d8f6>(CCountedPointer<CUnprovenPointee_0065d8f6> const &)` | `CCountedPointer<CVillageTaskCarryCrate>::CCountedPointer<CVillageTaskCarryCrate>(CCountedPointer<CVillageTaskCarryCrate> const &)` | 0x0065D8F6 | follows the renamed row |
| 0x00660213 | `void * __copy_trivial(void const *, void const *, void *)` | `void * std::__copy_trivial(void const *, void const *, void *)` | 0x00405BA0 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x006647F0 | `void CTCCarrying::GetWeapons_006a22d0(CThingVector *, bool)` | `void CTCCarrying::RemoveAllThingsInPrimarySlot(std::vector<CThing *, std::allocator<CThing *>> &, bool)` | 0x006A22D0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0066EA46 | `void NHeroInformationScreens::CManager::GetAllRegisteredInventoryScreens(NHeroInformationScreens::CVector<NHeroInformationScreens::CBase const *> &) c ...` | `void NHeroInformationScreens::CManager::GetAllRegisteredInventoryScreens(std::vector<NHeroInformationScreens::CBase const *, std::allocator<NHeroInfor ...` | 0x0066E9E9 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00691870 | `void CTCFireheartMinigame::ProcessInput(long)` | `void CTCFireheartMinigame::ProcessInput(EFireheartMinigameInput)` | 0x007E79C0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x006B7380 | `CScreenEffectPriorityStack::~CScreenEffectPriorityStack(void)` | `NScreenEffect::CScreenEffectPriorityStack::~CScreenEffectPriorityStack(void)` | 0x008814C0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x006BA100 | `void std::iter_swap<std::pair<unsigned long, CCountedPointer<CFaction>> *, std::pair<unsigned long, CCountedPointer<CFaction>> *>(std::pair<unsigned l ...` | `void std::swap<std::pair<unsigned long, CCountedPointer<CFaction>>>(std::pair<unsigned long, CCountedPointer<CFaction>> &, std::pair<unsigned long, CC ...` | 0x006B8E70 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x006DF480 | `void CDrawQuestInfo::UpdateMiniGame(float, long, long)` | `void NPlayerGui::CDrawQuestInfo::UpdateMiniGame(float, long, long)` | 0x00644EFD | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x006E0FA0 | `void Target4::Notify(void)` | `static void CTCDParticleEmitter::SendDestructionCriteriaSound(CThing &)` | 0x006E0F10 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x006EA540 | `void CCombatSequenceBase::OnActionPerformed(void)` | `void CCombatSequenceBase::IncrementActionIndex(void)` | 0x008B0600 | RS6 |
| 0x0071AA50 | `static long CMainGameComponent::SecondsToFrames(float)` | `static long CMainGameComponent::ConvertSecondsToWF(float)` | 0x00415FC1 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00742360 | `void std::__unguarded_linear_insert(std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> *, std::pair<unsigned long, CTCCreatureModeM ...` | `void std::__unguarded_linear_insert<std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> *, std::pair<unsigned long, CTCCreatureModeM ...` | 0x0073CFC0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00743EC0 | `std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> * std::__unguarded_partition(std::pair<unsigned long, CTCCreatureModeManager::CR ...` | `std::pair<unsigned long, CTCCreatureModeManager::CRegisteredModeInfo> * std::__unguarded_partition<std::pair<unsigned long, CTCCreatureModeManager::CR ...` | 0x0073DE50 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00749E20 | `bool CTCCreatureGenerator_IsDepleted(CTCCreatureGenerator *)` | `bool CTCCreatureGenerator::IsDepleted(void) const` | 0x00749E20 | follows the renamed row |
| 0x00751BC0 | `bool CTCGraphicAppearance::WasRenderedLastFrame(void) const` | `bool NGraphicAppearance::CTCGraphicAppearance::WasRenderedLastFrame(void) const` | 0x004BD200 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00757F90 | `void CTCWound::AddWound(long)` | `void CTCWound::AddWound(EBodyLocation)` | 0x00757B30 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0075F7A0 | `void CActiveFile_Base_0075f580(CActiveFile *)` | `void std::_List_base<CCharString, std::allocator<CCharString>>::clear(void)` | 0x0075F580 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0076BF80 | `void std::vector<CDefPointer<CThingBaseDef const>, std::allocator<CDefPointer<CThingBaseDef const>>>::_M_fill_insert(CDefPointer<CThingBaseDef const>  ...` | `void std::vector<CDefPointer<CThingBaseDef const>, std::allocator<CDefPointer<CThingBaseDef const>>>::_M_fill_insert(CDefPointer<CThingBaseDef const>  ...` | 0x0076B950 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x007781B0 | `void std::sort_heap<long *, std::less<long>>(long *, long *, std::less<long>)` | `void std::_Sort_heap<long *, std::less<long>>(long *, long *, std::less<long>)` | 0x00777EE0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x007849C0 | `bool COpinionReactionManager::AttachOpinionSource(CThing *, CCharString const &, CTCOpinionSource **)` | `bool COpinionReactionManager::AttachOpinionSource(CThing &, CCharString const &, CTCOpinionSource **) const` | 0x00700780 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x007888B4 | `SHitThing * CHitThingVector::erase(SHitThing *)` | `std::pair<CIntelligentPointer<CThing>, long> * std::vector<std::pair<CIntelligentPointer<CThing>, long>, std::allocator<std::pair<CIntelligentPointer< ...` | 0x00789085 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0079E520 | `unsigned long CTCPhysicalShieldSpell::PlaySound(CCharString const &, bool)` | `unsigned long CTCPhysicalShieldSpell::PlaySoundW(CCharString const &, bool)` | 0x0079DE00 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x007B9DC0 | `void CRetailVector_007b9dc0::InsertN(long *, unsigned long, long const &)` | `void std::vector<CThingAICreature *, std::allocator<CThingAICreature *>>::_M_fill_insert(CThingAICreature **, unsigned int, CThingAICreature *const &)` | 0x007B98C0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x007CBC80 | `void std::list_T_007cbc80::clear(void)` | `void std::_List_base<std::pair<CIntelligentPointer<CThingObject>, bool>, std::allocator<std::pair<CIntelligentPointer<CThingObject>, bool>>>::clear(vo ...` | 0x007CBB80 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x007DA360 | `void CTCTavernGameCardBase::FrameUpdate(void)` | `void CTCTavernGameCardBase::FrameUpdate(void)` | 0x008F1D40 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x007F7850 | `CInformTriggerOfReceptorDeath _For_each(CThing **, CThing **, CInformTriggerOfReceptorDeath)` | `CInformTriggerOfReceptorDeath std::_For_each<CThing **, CInformTriggerOfReceptorDeath>(CThing **, CThing **, CInformTriggerOfReceptorDeath)` | 0x007F7B70 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0080E480 | `CTypedObject * CTCInterface31::GetObject(void) const` | `CTCCreatureModeManager::CModeBase & CTCCreatureModeManager::GetCurrentMode(void) const` | 0x0073A6E0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0081C700 | `void _Adjust_heap(SKeyedBlock40 *, int, int, SKeyedBlock40, CKeyPairCompareLess)` | `void std::__adjust_heap<SKeyedBlock40 *, int, SKeyedBlock40, CKeyPairCompareLess>(SKeyedBlock40 *, int, int, SKeyedBlock40, CKeyPairCompareLess)` | 0x0081AB40 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00824B60 | `void std::list_T_00824b60::clear(void)` | `void std::_List_base<CScriptedMapBrush, std::allocator<CScriptedMapBrush>>::clear(void)` | 0x00824580 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x008254C0 | `void std::list_T_008254c0::clear(void)` | `void std::_List_base<CScriptedMapBrush, std::allocator<CScriptedMapBrush>>::clear(void)` | 0x00824580 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00826180 | `void std::iter_swap<std::pair<long, CCountedPointer<CContainmentVolume>> *, std::pair<long, CCountedPointer<CContainmentVolume>> *>(std::pair<long, CC ...` | `void std::swap<std::pair<long, CCountedPointer<CContainmentVolume>>>(std::pair<long, CCountedPointer<CContainmentVolume>> &, std::pair<long, CCountedP ...` | 0x008250E0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00828F60 | `void std::iter_swap<std::pair<long, CCountedPointer<CRegionConnectionNode>> *, std::pair<long, CCountedPointer<CRegionConnectionNode>> *>(std::pair<lo ...` | `void std::swap<std::pair<long, CCountedPointer<CRegionConnectionNode>>>(std::pair<long, CCountedPointer<CRegionConnectionNode>> &, std::pair<long, CCo ...` | 0x00827FD0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0082B7C0 | `void CMiniMapDisplay::RefreshMarkers(void)` | `void CMiniMapDisplay::UpdateMarkersNow(void)` | 0x0082B750 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00835AC0 | `void CTCGraphicAppearance::PrepareForDraw(CEnginePrimitivePrepareInfo const &)` | `void NGraphicAppearance::CTCGraphicAppearance::Draw(CEnginePrimitivePrepareInfo const &)` | 0x004BE4E0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0083D800 | `void CThingPhysical::Save(CCharString &)` | `void CThingPhysical::Save(CCharString &)` | 0x006A4BA0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0084A5F0 | `void DropWeapon(CThing *, CTCCarrying *, CThingCreatureBase *)` | `static void CCreatureAction_DropWeapon::DropWeapon(CThing &, CTCCarrying &, CThing &)` | 0x00845CE0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x008502F0 | `void std::list_T_008502f0::clear(void)` | `void std::_List_base<std::pair<float, std::list<C3DVector, std::allocator<C3DVector>>>, std::allocator<std::pair<float, std::list<C3DVector, std::allo ...` | 0x00850280 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00850310 | `void base_helper_850280(void *)` | `void std::_List_base<std::pair<float, std::list<C3DVector, std::allocator<C3DVector>>>, std::allocator<std::pair<float, std::list<C3DVector, std::allo ...` | 0x00850280 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0086FEB0 | `void std::__make_heap<std::pair<EExpressionType, CExpressionSet::CEntry> *, CKeyPairCompareLess<EExpressionType, CExpressionSet::CEntry>, std::pair<EE ...` | `void std::__make_heap<std::pair<EExpressionType, CExpressionSet::CEntry> *, CKeyPairCompareLess<EExpressionType, CExpressionSet::CEntry>, int, std::pa ...` | 0x0086F930 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00883360 | `void std::list_T_00883360::clear(void)` | `void std::_List_base<NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry, std::allocator<NScreenEffect::CScreenEffectPriorityStack::CScreenF ...` | 0x00882C40 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00883CC0 | `void std::list_T_00883cc0::clear(void)` | `void std::_List_base<NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry, std::allocator<NScreenEffect::CScreenEffectPriorityStack::CScreenF ...` | 0x00882C40 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00891510 | `void Guild_RemoveAllAvailableQuestCards(CGuild *)` | `void CQuestManager::RemoveAllAvailableQuestCards(void)` | 0x004AFDB0 | RS6 |
| 0x00899BA0 | `char CheckBlocking(void *)` | `bool CTCCombat::IsBlocking(void) const` | 0x007331E0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0089D340 | `float CTCHearing_Retail::GetHearingRadius(void)` | `float CTCPerceiveThing::GetSoundRadius(void) const` | 0x00744440 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x008A1CC0 | `void CThing::SetIsAvailableForResidency(bool)` | `void CThingBuilding::SetIsAvailableForResidency(bool)` | 0x0082E090 | the landed name stands; Fable.exe: 2 uses go to the row |
| 0x008B8BC0 | `CCombatTypeDef * CThing::GetCombatTypeDef(void)` | `CCombatTypeDef const & CThingCreatureBase::GetCombatTypeDef(void) const` | 0x00666D10 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x008C6430 | `CThing * CreateShot(long, CThing *, CThing *, CThing *, float, float, float, CDefPointer<CMeleeCombatAbilityDef> *, C3DVector *, CRightHandedSet *)` | `CThing * NThingShot::CreateShot(long, CThing *, CThing *, CThing const *, float, float, float, CDefPointer<CMeleeCombatAbilityDef const> const &, C3DV ...` | 0x007C0AD0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x008CB500 | `CThing * CreateThing(long, C3DVector const &)` | `static CThing * CTCDExplosion::Create(long, C3DVector const &)` | 0x0080C460 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x008D0470 | `long CThing_Retail::GetCurrentStateGroupType(void)` | `EAIStateGroupType CThingAICreature::GetCurrentStateGroupType(void) const` | 0x006D5AE0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x008F1D40 | `void CTCTavernGame::FrameUpdate(void)` | `void CTCTavernGame::FrameUpdate(void)` | 0x005EB9E0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x008F4480 | `CModeDragonStrafe::CModeDragonStrafe(CThing *, float, float, float, float)` | `NCreatureMode::CModeDragonStrafe::CModeDragonStrafe(CThing &, float, float, float, float)` | 0x008DDFB0 | RS6 |
| 0x008F6E30 | `void std::vector<CHeightMapCell, std::allocator<CHeightMapCell>>::_M_fill_insert(CHeightMapCell *, unsigned int, CHeightMapCell const &)` | `void std::vector<CHeightMapCell, std::allocator<CHeightMapCell>>::_M_fill_insert(CHeightMapCell *, unsigned int, CHeightMapCell const &)` | 0x008F6C90 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x008FBD80 | `void std::list_T_008fbd80::clear(void)` | `void std::_List_base<CPhysicsMeshObject, std::allocator<CPhysicsMeshObject>>::clear(void)` | 0x008FBAB0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x008FBEA0 | `void std::list_T_008fbea0::clear(void)` | `void std::_List_base<CPhysicsMeshObject, std::allocator<CPhysicsMeshObject>>::clear(void)` | 0x008FBAB0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x00911A00 | `bool CTCWanderControl::IsEnabled(void) const` | `bool CTCTargetingAI::HasThingsToNotAttack(void) const` | 0x007F6150 | RS6 |
| 0x0091B2F0 | `long GFSecondsToFrames(float)` | `static long CMainGameComponent::ConvertSecondsToWF(float)` | 0x00415FC1 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x0093D030 | `long CAIStateGroup_FlyingThingBase::ExecuteFlyingPath(C3DVector const *)` | `EAIActionReturn CAIStateGroup_FlyingThingBase::AIAction_RandomFlyToPos(C3DVector const &)` | 0x009130D0 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x009613A0 | `long CTCBoss::GetHitsThisPhase(void) const` | `long CTCBoss::GetStrikesSinceHitHero(void)` | 0x007AED40 | the landed name stands; Fable.exe: 1 uses go to the row |
| 0x004AFDB0 | `@FableCameraSubTick_4afdb0@4` | `void std::_List_base<CQuestManager::CQuestCard, std::allocator<CQuestManager::CQuestCard>>::clear(void)` | 0x004B8BB0 | the landed name stands; Fable.exe: 1 uses go to the row; write the call with: void clear(); (declared at rebuild/src/compiled/00/4a/CEngine_ChangeCameraAngle_004afdb0.cpp:6); script stopped: stl_header:FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE: no member named 'CQuestCard' in 'CQuestManager' |
| 0x00855C40 | `CCreatureAction_BlockCounter::~CCreatureAction_BlockCounter(void)` | `CCombatActionBase::~CCombatActionBase(void)` | 0x0062E900 | the landed name stands |
| 0x008BC0C0 | `CCreatureAction_CastWillHarvestSoulSpell::~CCreatureAction_CastWillHarvestSoulSpell(void)` | `CCombatActionBase::~CCombatActionBase(void)` | 0x0062E900 | the landed name stands |
| 0x008BD040 | `CCreatureAction_TeleportIn::~CCreatureAction_TeleportIn(void)` | `CCombatActionBase::~CCombatActionBase(void)` | 0x0062E900 | the landed name stands |
| 0x008CE3F0 | `CCreatureAction_BuildUpBattleCharge::~CCreatureAction_BuildUpBattleCharge(void)` | `CCombatActionBase::~CCombatActionBase(void)` | 0x0062E900 | the landed name stands |
| 0x008E4AD0 | `CCreatureAction_DragonStrafeOutOf::~CCreatureAction_DragonStrafeOutOf(void)` | `CCombatActionBase::~CCombatActionBase(void)` | 0x0062E900 | the landed name stands |
| 0x0094E5F0 | `CCreatureAction_TrollGroundPound::~CCreatureAction_TrollGroundPound(void)` | `CCombatActionBase::~CCombatActionBase(void)` | 0x0062E900 | the landed name stands |
| 0x009534D0 | `CCreatureAction_DragonHoverInto::~CCreatureAction_DragonHoverInto(void)` | `CCombatActionBase::~CCombatActionBase(void)` | 0x0062E900 | the landed name stands |
| 0x00956760 | `CCombatAction_WillShieldInto::~CCombatAction_WillShieldInto(void)` | `CCombatActionBase::~CCombatActionBase(void)` | 0x0062E900 | the landed name stands |
| 0x0096C6E0 | `CCreatureAction_ThunderLightningStorm::~CCreatureAction_ThunderLightningStorm(void)` | `CCombatActionBase::~CCombatActionBase(void)` | 0x0062E900 | the landed name stands |

**Checks.** Base a238cc3bbc, after E1_CALLS_1. Strict leaf and headers: 79 of 79. Pre-check passed, 44 tracker moves as expected. Kit tests: 79 of 79 PASS. Class tables: 9 objects, the nine short tables, HEAD's verdict unchanged, 0 refused by the comparison with HEAD.
Call targets: 433 references, 0 bad, 10 through stand-in names. pk_all: 30 equal, 0 not equal; PKGATE PASS. New own names: 12, no clash, two identical copies outside. No selection change (79 rows measured), no HOME_CHANGE line. Orphans 0. Two copies in 0x0084A5F0 differ from their home (0x00485033, 0x0048550C): both unused and the same as before the kit.
Undefined names that no self_symbols line and no table binds: 16. lfc/pdb_sig_check.py on the lines: 1 name, the STLport vector erase (home 0x00789085), of the kind judged before.
ship.sh stops on two row-local class names (CTCForcePushPower in 0x007A5420, CMessageEventFilter_HasExtraData in 0x006AF1A0). Each is the row's old local class under its right name; rebuild/include has no header for either. Needs SHIP_LOCALMODEL_OK=1.

## Landing
- Queue subject: `land: 79 rows call landed functions by their own names (E1_CALLS_2)`
- Body: `Name-risk work, list RS6. The callers use the name that the called function has in the landed sources. No function byte changes.`
