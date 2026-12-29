# C_NTEXT_1: retail's names for 111 rows and their callees, shared classes in place of local ones

Account C kit, made on C's second machine. 111 rows, 110 new tests, twenty-eight shared headers with small switches that are off by default, two new shared headers, three new compiler flags. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at BASESHA, gated at GATEDSHA.

**On top: what needs reading**

- **0x00496FD0 is not here.** It goes with C_NTEXT_8, which has the additions for its name. 0x0082A460 is here in addition: 0x004426E0 becomes a thin row of it, so both stand in one kit. Its code is unchanged, its head comment was out of date, and it gets a test of its own object.
- **0x0082A500 `CMiniMapDisplay::AddAutoMarker` is here in addition too.** It is the one landed caller of 0x0082C920 `list<CMarkerInfo>::insert`, which gets its STLport name here; the row called it by the old spelling. Its local classes go. With them comes 0x0082C4C0, the constructor `CMarkerInfo(const CThing&, long, bool)`: the shared class has it inline, so its strong home would be a second definition.
- **This kit is built after C_NTEXT_2 (shared header CCombatManager.h) and after C_NCURE_6, C_NCURE_8, C_NCURE_2 and C_NCURE_18.** The official check of strong definitions (step 6b, on the trial objects) names four landed rows that use an inline copy of a function to which this kit gives its name, with other bytes than its home: 0x0047F58B (C_NCURE_2) and 0x00597228 (C_NCURE_18) for 0x0040E1E0, 0x00659800 (C_NCURE_6) for 0x0048BC40, 0x006C3E80 (C_NCURE_8) for 0x0062ED40. These copies are wrong at HEAD too; the homes had other names there, so no check saw them. The four kits cure exactly these copies. Nothing else is left in that check.
- **Five rows change their selection from strong to pick-any** (HOME_CHANGE.tsv). All five stand on the MAY list: 0x0048BC40 `CThing::IsIncludedInThingScans` and four constructors, 0x004048E0 `CRGBColour()` (FableWin.pdb: lib_colour.hpp, line 36), 0x004D4033 `CShopItem()` (tc_shop.hpp, line 15), 0x0082C4C0 `CMarkerInfo(const CThing&, long, bool)` (mini_map_display.hpp, line 26) and 0x00B288C0 `CEngineComponentParams()` (compiler-generated, no line). Other rows hold inline copies of all four, so a strong one would be a second definition. No call in Fable.exe goes to 0x0082C4C0: it is the copy that the linker kept.
- **0x00B288C0 is `CEngineComponentParams::CEngineComponentParams()`** (FableWin.pdb and Ego_d.pdb), not the made-up `CStringOwner_00b288c0`: it constructs `CEngineInterpolationInfo` at +4 (0x0042FA30), and this is the only class of the PDB with that member there.
- **0x004D4033 (`CShopItem`), 0x004048E0 (`CRGBColour`) and 0x0044A5A0 (`CIntelligentPointer<CThingPlayerCreature>`) are default constructors, 0x004DCE57 is the constructor of CTCSoundAtmosphereVillage.** These four names, and the one of 0x0082C4C0, stand in FableWin.pdb and Ego_d.pdb only, as the one above. 76 names stand in all three PDBs.
- **29 names stand in none of the three PDBs** (searched in the raw files): members of STLport 4.6 on Lionhead's types. The PDBs hold other versions of the library. They have a line each in DESCRIPTIVE.tsv.
- **0x00494380: the two waiting times are the literals 0.4 and 0.25.** HEAD had two made-up variables for them at 0x012384E0 and 0x012384E8. Each is read once, here.
- **0x004AC0F0 `vector<CIntelligentPointer<CThing> >::erase(first, last)` and 0x0065F744 `CThingSearchTools::GetPBestThing<..>` joined after the first check.** Both called a copy of a function that gets its name here, with other bytes than its home. 0x004AC0F0 is the shared STLport vector now, its local classes are gone. In 0x0065F744 the size mode starts behind the headers: the copies of `CThing::IsIncludedInThingScans` and of the list iterator are equal now, the function is unchanged. Both have a test of their own object.
- **0x006EDC50: `CombatTrace` and `GetDefNameString` of HEAD were made up.** The first is `CCombatManager::DisplayCombatTrace(const CCharString&) const` (all three PDBs; empty in the release build), the second is the conversion of `CDefString` to `CCharString`: FableWin.exe calls both at these places. HEAD wrote the lookup of the last call as a member `GetCombatantInfo` of a local class, public by its spelling. The real one is private, 0x006E9390, and an ordinary function: FableWin.pdb has it in combat_manager.cpp, lines 1484 to 1489, behind this caller (line 1152). Here the lookup is written out. A call needs the body in this file. As an inline member of the class it leaves a pick-any copy beside the strong home (clash_t.py: 1 pair). With both functions in one source all bytes are equal (328 and 41), but step 6b then names the landed 0x006ECEA0 and 0x006ED030, which hold pick-any copies of the same member (logs/onefile_6b.txt). The form of the original is one source for these four functions: for a later kit.
- **0x0061A2C0 and 0x0077D400** were given up in the order ("no working form"). They have one now: a loop over the vector with `Get()` and `erase(it)`, all bytes equal, no copy in either row differs from its home.
- **0x00690480 reads the private `SaveGameIndex` of the menu.** No PDB has an accessor for it, and FableWin.pdb would have one, as a debug build. So CTCInGameMenu names CInputProcessInGameMenu as a friend, behind the new switch. PDBs hold no friends: this is inferred.
- **38 catalog edits:** three flags (`/Gr` for 0x0046BD11, 0x00479C94 and 0x004E8BFF, `uninitialized_fill_n` for three types: the name is `__fastcall`) and the modules that said `_global` or another class than the function's own; 33 manifest names (MANIFEST_RELABEL.tsv).
- **101 addresses move in the name tracker** (EXPECTED_ADD.tsv): 62 to `agree_pdb`, 29 to `agree_descriptive`, 10 to `agree_std`.
- **0x0137548E is `bool GDrawWeaponTrails`** (all three PDBs, between `GUseSaveGameSignatures` and `GRunIniScripts`, `GDrawGui`, `GStaticMapQuality`; the landed `GStaticMapQuality` is 0x01375490), not the made-up `g_ShowWeaponTrails`. The two rows that read it change together: 0x00703590 and the landed 0x00663C40, which is here for this name only: its text, its local classes and its test are as at HEAD otherwise. The lines in reloc_bindings.tsv, descriptive_names.tsv and data_vas.tsv are in BINDINGS_FOR_A.tsv.

The three tests of the owner, in one line each: *matches retail:* own functions have the bytes of Fable.exe, relocation targets included (logs/retail.tsv, 111 of 111). *Behaves as retail:* 109 new tests link the rows' own objects, one includes the source; 0x00663C40 keeps the test of HEAD, a model of the function (MODEL_TESTS.tsv). *Clean portable C++:* no local class is left but those of 0x00663C40, 25 of them; no new asm, no volatile. Three casts stand in the other 110 sources: a double to float in 0x0042DC94, the definition to its class in 0x0045C549, the message to its text in 0x00A5B260.

**Pairs of HEAD that the check before the build let through:** none. One early check of this builder's own build line (clash_t.py) would let through only pairs that HEAD has with the same name, home, row and selections. The kit has 0 of them and 0 new ones (logs/HEAD_PAIRS.tsv; a planted pair is reported, logs/HEAD_PAIRS_CONTROL.txt). The full gate is unchanged and knows no such list. Step 6b says about the kit: the four rows above, nothing else.

**Copies that differ from their home**

| | HEAD | now |
|---|---|---|
| used | 2 | 0 |
| unused | 14 | 1 |

New ones: none. The used ones of HEAD stood in 0x004AC0F0 and 0x0065F744, the unused ones in 0x0046B30C, 0x0046C5F8, 0x0047D6F2 (3), 0x004AA610, 0x004AC0F0, 0x00518850, 0x0061A2C0, 0x0065F744 (3), 0x0077D400 and 0x00663C40. The one that is left is `CThing::HasTC` 0x004118C0 in 0x00663C40, 51 bytes, as at HEAD: the copy comes from its local class, and the row is here for one name (logs/copies_head.txt, logs/copies_kit.txt).

## 1. The rows

| Row | Now | Before |
|---|---|---|
| 0x004048E0 | `CRGBColour::CRGBColour()` | `?M@C004048e0@@QAEPAU1@XZ` |
| 0x00406770 | `CUserProfileManager::DeleteTempSavesForProfile(const CWideString& profile)` | `?$E2@@YGXPAX@Z` |
| 0x00406800 | `CUserProfileManager::OnPostDeviceReset()` | `?CUserProfileManager_OnPostDeviceReset@@YADXZ` |
| 0x0040D350 | `CUserProfileManager::Load()` | own name as now; callees or classes change |
| 0x0040E1E0 | `CPersistContext::GetDefaultVal<CCharString>()` | `??$GetDefaultVal@VCCharString@@@@YI?AVCCharString@@XZ` |
| 0x0041CE6A | `NUISystem::CManager::ClearErrorMessage()` | `?CManager_ClearErrorMessage@@YIXPAUCManager@@@Z` |
| 0x0041E61B | `ShowErrorMessage(ERRORMESSAGE_TYPE type)` | `?ShowErrorMessageOnInstance@CManager@NUISystem@@SIXJ@Z` |
| 0x0042DC94 | `CNewFrontendGameComponent::Update()` | own name as now; callees or classes change |
| 0x00434DC0 | `CDisplayEngine::ChangeTextureColourDepth(long depth)` | `?M@C00434dc0@@QAEXH@Z` |
| 0x004379F0 | `CPlayerGui::HideScreenshotMessage()` | `?Hide@CPlayerGui_Methods@@QAEXXZ` |
| 0x00440B40 | `std::__destroy_aux over a deque of subtitle requests` | `??$__destroy_aux@U?$_Deque_iterator@VCSetTextInfo@CSubtitleRenderer@@@std@@@std@@YIXU?$...` |
| 0x004426E0 | `CMiniMapDisplay::`scalar deleting destructor'(unsigned int)` | `?ScalarDeletingDestructor@CMiniMapDisplay@@QAEPAXI@Z` |
| 0x00445BA0 | `CGamePlayerInterface::IsToggleSneak() const` | `?GetToggleSneak@CGamePlayerInterface_Methods@@QBE_NXZ` |
| 0x00445BB0 | `CGamePlayerInterface::IsToggleExpressionShift() const` | `?GetToggleExpressionShift@CGamePlayerInterface_Methods@@QBE_NXZ` |
| 0x00445BC0 | `CGamePlayerInterface::IsRequireAttackButtonHeldForFlourish() const` | `?GetFlourishNeedsAttackButtonHeld@CGamePlayerInterface_Methods@@QBE_NXZ` |
| 0x0044A5A0 | `CIntelligentPointer<CThingPlayerCreature>::CIntelligentPointer()` | own name as now; callees or classes change |
| 0x00450774 | `std::_Rb_tree<ECombatCreatureType, pair<const ECombatCreatureType, long>, ..>::_M_erase(node)` | `?BuildTreeArray@LTextTreeWalkThrough@@QAEXPAVTreeNode@@@Z` |
| 0x0045087C | `std::_Rb_tree<EOpinionAttitudeType, pair<const EOpinionAttitudeType, bool>, ..>::_M_erase(node)` | `?LTextTree_BuildTreeArray@@YIXPAULTextTree@@UNodePtr@@@Z` |
| 0x00450930 | `std::_Rb_tree<EWeaponClass, EWeaponClass, _Identity, ..>::_M_erase(node)` | `?BuildTreeArray@CFoo@@QAEXPAUNode@@@Z` |
| 0x004522C6 | `CSmashableDef::Transfer(CPersistContext& context)` | own name as now; callees or classes change |
| 0x004569A7 | `CExpressionDef::Transfer(CPersistContext& context)` | own name as now; callees or classes change |
| 0x0045C549 | `CSoundThemeDef::Copy(const CDefClassBase* other)` | `?CSoundThemeDef_Copy@@YIXPAVCSoundThemeDef@@PAX@Z` |
| 0x00464CED | `GFSerialiseVectorBinaryOut<float>(CDataOutputStream& os, std::vector<float>& vec)` | `??$GFSerialiseVectorBinaryOut@M@@YIXAAUCDataOutputStreamWriter@@AAV?$vector@M@std@@@Z` |
| 0x0046923D | `CMaterialDef::Transfer(CPersistContext& context)` | own name as now; callees or classes change |
| 0x00469309 | `GFSerialiseMapBinaryOut<CBlendedParticleEffectSet, long>(CDataOutputStream& os, const std::map<long, CBlendedParticleEffectSet>& m)` | `??$GFSerialiseMapBinaryOut@VCBlendedParticleEffectSet@@JU?$less@J@std@@@@YIXAAUCDataOut...` |
| 0x0046B30C | `std::vector<CAtmosBankEntry>::_M_insert_overflow(..)` | `?_M_insert_overflow@?$vector@VCAtmosBankEntry@@@std@@QAEXPAVCAtmosBankEntry@@ABV3@ABU__...` |
| 0x0046BD11 | `std::uninitialized_fill_n<CMusicSetEntry*>` | `?Fill_n@@YIPAUV12@@PAU1@IPBU1@@Z` |
| 0x0046C5F8 | `std::vector<CObjectFamilyEntry>::_M_insert_overflow(..)` | `?_M_insert_overflow@?$vector@VCObjectFamilyEntry@@@std@@QAEXPAVCObjectFamilyEntry@@ABV3...` |
| 0x00472841 | `GFSerialiseMapBinaryOut<CCharString, long>(CDataOutputStream& os, const std::map<long, CCharString>& m)` | `??$GFSerialiseMapBinaryOut@VCCharString@@JU?$less@J@std@@@@YIXAAVCDataOutputStream@@ABV...` |
| 0x0047616E | `std::vector<CQuickAccessItemButtonGuiDef>::erase(first, last)` | own name as now; callees or classes change |
| 0x00479C94 | `std::uninitialized_fill_n<CEngineLocalDetailLayerDef*>` | `?UninitFillN_CEngineLocalDetailLayerDef_00479c94@@YIPAVCEngineLocalDetailLayerDef@@PAV1...` |
| 0x0047D6F2 | `CTCInGameMenu::IsSaveMenuReceivingInput() const` | `?IsSaveComponentReceivingInput@CTCInGameMenu@@QAE_NXZ` |
| 0x0048BC40 | `CThing::IsIncludedInThingScans() const` | `?CThing_IsIncludedInThingScans@@YIHPAVCThing@@@Z` |
| 0x0048BD00 | `CIntelligentPointer<CThingPlayerCreature>::CIntelligentPointer(CThingPlayerCreature* item)` | own name as now; callees or classes change |
| 0x00493503 | `std::allocator<CSubtitleRenderer::CEmbeddedHighlight>::allocate(unsigned int n, const void*)` | `?allocate@CRetailAllocator_20@@QAEPAUelement@1@KPBX@Z` |
| 0x00494380 | `CFrontendGameComponent::ChangeSelection(movement)` | `?ChangeSelection@CFrontendGameComponent_00494380@@QAE_NJ@Z` |
| 0x0049DBD0 | `CWorld::PopDontPopulateNextLoadedRegion()` | `?PopDontPopulateNextLoadedRegion@@YIEPAUS@@@Z` |
| 0x004AA610 | `std::__copy(CIntelligentPointer<CThing>* first, last, result, random access)` | `?__copy@@YIPAV?$CIntelligentPointer@VCThing@@@@PAV1@00ABUrandom_access_iterator_tag@@PA...` |
| 0x004AC0F0 | `std::vector<CIntelligentPointer<CThing> >::erase(first, last)` | own name as now; callees or classes change |
| 0x004AE9D0 | `CNetworkClient::Update(long, unsigned long, unsigned long)` | `?CNetworkClient_Update@@YIXPAUCNetworkClient@@PAXHHH@Z` |
| 0x004B1110 | `CQuestManager::IsBetweenQuestStartAndFinishScreensIgnoringVignettes() const` | `?IsBetweenQuestStartAndFinishScreensIgnoringVignettes@CQuestManager@@QAE_NXZ` |
| 0x004BC620 | `NGraphicAppearance::CTCGraphicAppearance::UpdateRenderedLastFrameFlag() const` | `?UpdateRenderedLastFrameFlag@CTCGraphicAppearance@NGraphicAppearance@@QAEXXZ` |
| 0x004BD200 | `NGraphicAppearance::CTCGraphicAppearance::WasRenderedLastFrame() const` | own name as now; callees or classes change |
| 0x004C0240 | `NGraphicAppearance::CTCGraphicAppearance::SetPMeshEffect(..)` | `?SetPMeshEffect@CTCGraphicAppearance@NGraphicAppearance@@QAEXV?$CIVCountedPointer@VCEng...` |
| 0x004C7770 | `CThing::SetAsActivated(bool activated)` | `?SetAsGameStatePersisted@@YIXPAVCThing@@PAX_N@Z` |
| 0x004D4033 | `CShopItem::CShopItem()` | `??0CFloatRecord_004d4033@@QAE@XZ` |
| 0x004D4759 | `CTCBoastingCrowdControl::Alloc(CThing& thing)` | `?CTCBoastingCrowdControl_Alloc@@YIPAVCTCBoastingCrowdControl@@PAVCThing@@@Z` |
| 0x004D4A99 | `CTCDivineWrath::Alloc(CThing& thing)` | `?CTCDivineWrath_Alloc@@YIPAVCTCDivineWrath@@PAVCThing@@@Z` |
| 0x004D4ACC | `CTCUnholyPower::Alloc(CThing& thing)` | `?CTCUnholyPower_Alloc@@YIPAVCTCUnholyPower@@PAVCThing@@@Z` |
| 0x004D4B12 | `CTCForcePushed::Alloc(CThing& thing)` | `?CTCForcePushed_Alloc@@YIPAVCTCForcePushed@@PAVCThing@@@Z` |
| 0x004D5896 | `CTCMultiStrike::Alloc(CThing& thing)` | `?CTCMultiStrike_Alloc@@YIPAVCTCMultiStrike@@PAVCThing@@@Z` |
| 0x004D5AAA | `CTCTavernGameCardBlackjack::Alloc(CThing& thing)` | `?CTCTavernGameCardBlackjack_Alloc@@YIPAUCTCTavernGameCardBlackjack@@PAVCThing@@@Z` |
| 0x004D805C | `CChestDef::Alloc()` | `?CChestDef_Alloc@@YAPAVCChestDef@@XZ` |
| 0x004D8942 | `CTCCombatLeader::Alloc(CThing& thing)` | `?CTCCombatLeader_Alloc@@YIPAVCTCCombatLeader@@PAVCPlayerGuiDef@@@Z` |
| 0x004DAF4B | `CTCCreatedEntity::Alloc(CThing& thing)` | `?CTCCreatedEntity_Alloc@@YIPAVCTCCreatedEntity@@PAVCInputProcessGameBaseInit@@@Z` |
| 0x004DB124 | `CTCTavernTankard::Alloc(CThing& thing)` | `?CTCTavernTankard_Alloc@@YIPAVCTCTavernTankard@@PAVCInputProcessGameBaseInit@@@Z` |
| 0x004DC821 | `CTCInterestingToVillagers::Alloc(CThing& thing)` | `?CTCInterestingToVillagers_Alloc@@YIPAVCTCInterestingToVillagers@@PAVCThing@@@Z` |
| 0x004DCE57 | `CTCSoundAtmosphereVillage::CTCSoundAtmosphereVillage(CThing& thing)` | own name as now; callees or classes change |
| 0x004DCE88 | `CTCSoundAtmosphereVillage::`scalar deleting destructor'(unsigned int)` | own name as now; callees or classes change |
| 0x004DE36B | `COpinionOfHeroDef::Transfer(CPersistContext& context)` | own name as now; callees or classes change |
| 0x004E676A | `CRumbleDef::Transfer(CPersistContext& context)` | own name as now; callees or classes change |
| 0x004E8BFF | `std::uninitialized_fill_n(CDefIndex* first, unsigned int n, const CDefIndex& value)` | `?Fill_n_ulong@@YIPAKPAKI0@Z` |
| 0x00518850 | `CThingSearchTools::GetAllThings(filter, result) const for things in a quest region with a component inside an area` | `??$GetAllThings@VCThing@@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@V?$CF...` |
| 0x005191E0 | `NThingMap::CThingMapManager::CThingMapManager()` | own name as now; callees or classes change |
| 0x0051A080 | `NThingMap::CThingMapManager::`scalar deleting destructor'(unsigned int)` | `?CThingMapManager_scalar_deleting_destructor@@YIPAXPAUCThingMapManager@@HI@Z` |
| 0x0051DF60 | `CThingManager::AddToPhysicalList(CThingPhysical& thing)` | `?M@C0051df60@@QAEXH@Z` |
| 0x0051DF70 | `CThingManager::AddToGameObjectList(CThingGameObject& thing)` | `?M@C0051df70@@QAEXH@Z` |
| 0x0051DFF0 | `CThingManager::RemoveFromGameObjectList(CThingGameObject& thing)` | `?M@C0051dff0@@QAEXH@Z` |
| 0x00523540 | `CThingManager::CThingManager(..)` | own name as now; callees or classes change |
| 0x0052C610 | `CThingManager::`scalar deleting destructor'(unsigned int)` | own name as now; callees or classes change |
| 0x00557840 | `NUISystem::CKeyRedefiner::ResetButtonCounts()` | `?ResetButtonCounts@@YAXXZ` |
| 0x0056D4F0 | `std::_Rb_tree<..>::_M_insert(x, y, v, w) of std::map<NUISystem::CMenuEntry*, CQuestManager::CBoast>` | `?_M_insert@?$_Rb_tree@PAVCMenuEntry@NUISystem@@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast...` |
| 0x0056D5C0 | `std::_Rb_tree<NUISystem::CMenuEntry*, pair<NUISystem::CMenuEntry* const, NUISystem::CComponent*>, ..>::_M_insert(x, y, value, w)` | `?_M_insert@?$_Rb_tree@PAVCUnprovenKey_0056d5c0@@U?$pair@QAVCUnprovenKey_0056d5c0@@PAVCU...` |
| 0x0056DAB0 | `std::pair<const long, vector<NUISystem::CMenuEntry*> >::pair(const pair<long, vector<NUISystem::CMenuEntry*> >&)` | `??0SPairLongCSecond_0056d490@@QAE@ABU0@@Z` |
| 0x0057A5A5 | `CTCHeroStats::ResetDeathRecoverMarkerNameToDefault()` | `?Dtor@S@@QAEXXZ` |
| 0x0057A5B6 | `CTCHeroStats::ResetWhetherToFailQuestOnDeathToDefault()` | `?M@C0057a5b6@@QAEXXZ` |
| 0x0057EFF0 | `std::allocator<CHeroMarriageInfo>::allocate(unsigned int n, const void*)` | `?allocate@CRetailAllocator_24@@QAEPAUelement@1@KPBX@Z` |
| 0x0057F109 | `GFSerialiseVectorBinaryOut<CHeroMarriageInfo>(CDataOutputStream& os, std::vector<CHeroMarriageInfo>& vec)` | `??$GFSerialiseVectorBinaryOut@VCHeroMarriageInfo@@@@YIXAAUCDataOutputStreamWriter@@AAV?...` |
| 0x0057F8A7 | `std::vector<CHeroMarriageInfo>::_M_allocate_and_copy<CHeroMarriageInfo*>(n, first, last)` | own name as now; callees or classes change |
| 0x0057F929 | `std::__copy_ptrs(CHeroMarriageInfo* first, last, result, __false_type)` | `?Forward_CForwarder_0057f929@CForwarder_0057f929@@QAEPAXPAX0@Z` |
| 0x0057FEB1 | `std::_Rb_tree<void*, pair<void* const, float>, ..>::_M_lower_bound(key) const` | `?UInt_RBTreeFindGreaterOrEqual@@YIPAURBNode@@PAURBTree@@HPAI@Z` |
| 0x0058044A | `std::vector<CHeroMarriageInfo>::_M_insert_overflow(..)` | own name as now; callees or classes change |
| 0x005806DF | `std::vector<CHeroMarriageInfo>::reserve(unsigned int n)` | `?reserve@?$vector@VCHeroMarriageInfo@@@std@@QAEXI@Z` |
| 0x0059266B | `std::__copy(CTCInventory::CContextSensitiveItem* first, last, result, random access)` | `??$__copy@PAUCContextSensitiveItem@@PAU1@H@std@@YIPAUCContextSensitiveItem@@PAU1@00ABUr...` |
| 0x00592D0A | `std::__copy_ptrs(CTCInventory::CContextSensitiveItem* first, last, result, __false_type)` | `?Forward_CForwarder_00592d0a@CForwarder_00592d0a@@QAEPAXPAX0@Z` |
| 0x00592D68 | `std::__copy_ptrs(CFadeInFadeOutBase* first, last, result, __false_type)` | `?Forward_CForwarder_00592d68@CForwarder_00592d68@@QAEPAXPAX0@Z` |
| 0x005BA81B | `std::__copy_ptrs(pair<EClothingSuitPart, NUISystem::CComponent*>* first, last, result, __false_type)` | `?Forward_CForwarder_005ba81b@CForwarder_005ba81b@@QAEPAXPAX0@Z` |
| 0x005BAC98 | `std::_Rb_tree<long, pair<const long, CEnginePrimitiveHandle>, ..>::_M_lower_bound(key) const` | `?RBTree_FindNode@Tree@@QAEPAUNode@@PBH@Z` |
| 0x005BAD11 | `std::_Rb_tree<EClothingSuitPart, EClothingSuitPart, _Identity, ..>::_M_lower_bound(key) const` | `?RBTree_FindLE_Reverse@@YIPAURBNode@@PAURBTree@@PAXPAH@Z` |
| 0x005BAD36 | `std::_Rb_tree<EClothingSuitPart, EClothingSuitPart, _Identity, ..>::_M_upper_bound(key) const` | `?RBTree_FindLT_Reverse@@YIPAUNode@@PAUTree@@PAXPAH@Z` |
| 0x0061A2C0 | `CTCInventoryQuests::GetQuestPositionAndRemoveIt(long quest_def_index)` | own name as now; callees or classes change |
| 0x0062ED40 | `std::vector<CIntelligentPointer<CThing> >::vector(const vector& x)` | own name as now; callees or classes change |
| 0x00637980 | `NThingMap::CThingMapManager::RemoveMapwhoNodeFromCell(CThingMapCell& cell, CMapwhoNode& node)` | `?RemoveMapwhoNodeFromCell@CThingMapManager@NThingMap@@QAEXPAUCMapwhoCell@@PAUCMapwhoNod...` |
| 0x00637A10 | `NThingMap::CThingMapManager::RemoveThing(CTCMapwho& mapwho)` | own name as now; callees or classes change |
| 0x0065F744 | `CThingSearchTools::GetPBestThing<CThingFilter_HasTC, CThingCompare_Nearest, CThingAICreature>(const CThingFilter_HasTC&, const CThingCompare_Nearest&, CThingAICreature**) const` | own name as now; callees or classes change |
| 0x00663C40 | `CThingCreatureBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)` | own name as now; callees or classes change |
| 0x00690480 | `CInputProcessInGameMenu::ProcessInput(const CInputEvent& event, CProcessedInput& processed_input)` | own name as now; callees or classes change |
| 0x006EDC50 | `CCombatManager::RegisterCombatant(attacker, attacked, flag)` | own name as now; callees or classes change |
| 0x00703590 | `CThingObject::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)` | own name as now; callees or classes change |
| 0x00771230 | `CTCDriverBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)` | own name as now; callees or classes change |
| 0x0077D400 | `CTCHeroCentre::RemoveQuestCard(CThing* pThing)` | own name as now; callees or classes change |
| 0x0082A460 | `CMiniMapDisplay::CMiniMapDisplay()` | own name as now; callees or classes change |
| 0x0082A500 | `CMiniMapDisplay::AddAutoMarker(const CThing& thing, long graphic_index)` | own name as now; callees or classes change |
| 0x0082C4C0 | `CMiniMapDisplay::CMarkerInfo::CMarkerInfo(const CThing& thing, long graphic_index, bool auto_marker)` | own name as now; callees or classes change |
| 0x0082C920 | `std::list<CMiniMapDisplay::CMarkerInfo>::insert(position, x)` | `?insert@?$list@VCMarkerInfo@CMiniMapDisplay@@V?$allocator@VCMarkerInfo@CMiniMapDisplay@...` |
| 0x0083BA70 | `CThingHolySite::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)` | own name as now; callees or classes change |
| 0x00891870 | `CGameScriptInterface::IsHeroOnQuest() const` | own name as now; callees or classes change |
| 0x00896FD0 | `CGameScriptInterface::ResetDeathRecoveryMarkerNameToDefault() const` | own name as now; callees or classes change |
| 0x008970F0 | `CGameScriptInterface::ResetWhetherToFailQuestOnDeathToDefault() const` | own name as now; callees or classes change |
| 0x00A5B260 | `CCachedFile::Open(filename, access, flags)` | own name as now; callees or classes change |
| 0x00B288C0 | `CEngineComponentParams::CEngineComponentParams()` | `??0CStringOwner_00b288c0@@QAE@XZ` |

"Before" is the spelling of the row's object at HEAD. Five rows are thin: 0x004426E0 (of 0x0082A460), 0x0051A080 (of 0x005191E0) and 0x0082C4C0 (of 0x0082A500) now, 0x004DCE57 (of 0x004DCE88) and 0x0052C610 (of 0x00523540) as at HEAD; their units write the class table and with it the function, or in the case of 0x0082C4C0 the inline constructor.

## 2. Shared headers

Twenty-eight headers are edited, with small switches that are off by default. With the switches off no reader changes its preprocessed text: 10,115 rows see CEnginePrimitiveHandle.h, 2,264 CWorld.h, 1,606 CTCPhysicsBase.h, 902 CPersistTraits.h, 444 NUISystem_CManager.h, 401 CSubtitleRenderer.h, 311 CQuestManager.h, 307 NGraphicAppearance_CTCGraphicAppearance.h, 306 CInputEvent.h, 225 CTCHeroStats.h, 197 CUserProfileManager.h, 183 CThingManager.h, 147 CDisplayEngine.h, 88 CCombatManager.h, 52 CNewFrontendGameComponent.h, 41 CTCCarryable.h, 40 CTCInventoryQuests.h, 39 CTCInGameMenu.h, 29 CThingMapManager.h, 16 CTCTavernGameCardBlackjack.h, 15 CFrontendGameComponent.h, 12 NUISystem_CKeyRedefiner.h, 10 CEngineLocalDetailLayerDef.h, 9 NPlayerGui_CDrawNPCName.h, 8 CSoundThemeDef.h, 5 CBlendedParticleEffectSet.h, 5 CChestDef.h, 3 CTCParticleAttachmentTracker.h; none differ (logs/readers.txt).

Two headers are new and have no reader outside this kit: CTCSoundAtmosphere.h (CTCSoundAtmosphere and CTCSoundAtmosphereVillage, every member of the class records in the PDBs, 0x14 and 0x1C bytes) and CThingFilter_InArea.h (0x10 bytes). C_NMIX_24 will use the first one for 0x007F50B0.

| Header | Switch (FABLE_RETAIL_..) | What it does |
|---|---|---|
| CBlendedParticleEffectSet.h | CBLENDEDPARTICLEEFFECTSET_TRANSFERBINARYOUT | declares `TransferBinaryOut` |
| CChestDef.h | CCHESTDEF_ALLOC | declares the constructor and `Alloc` |
| CCombatManager.h | CCOMBATMANAGER_REGISTERCOMBATANT | declares `UpdateAttackingCombatantsList`; `GetWorld`, one line, expanded in Fable.exe |
| CDisplayEngine.h | CDISPLAYENGINE_CHANGETEXTURECOLOURDEPTH | declares `ChangeTextureColourDepth` |
| CEngineLocalDetailLayerDef.h | CENGINELOCALDETAILLAYERDEF_COPY_CTOR_DECL | declares the copy constructor |
| CEnginePrimitiveHandle.h | CENGINEPRIMITIVEHANDLE_WASRENDERED | `WasRendered`, one line, expanded in Fable.exe |
| CFrontendGameComponent.h | CFRONTENDGAMECOMPONENT_CHANGESELECTION | declares `ChangeSelection` |
| CInputEvent.h | CINPUTEVENT_ALL_EVENTTYPES | all enumerators of EInputEventType (same hunk as C_NTEXT_2) |
| CNewFrontendGameComponent.h | CNEWFRONTENDGAMECOMPONENT_ISCONTROLLERDISCONNECTED | declares `IsControllerDisconnected` |
| CPersistTraits.h | CPERSISTTRAITS_CBLENDEDPARTICLEEFFECTSET_BINARYOUT, .._CHEROMARRIAGEINFO_BINARYOUT, .._CCHARSTRING_BINARYOUT | the traits of three types with `TransferBinaryOut`; two are expanded in Fable.exe |
| CQuestManager.h | CQUESTMANAGER_ISBETWEENIGNORINGVIGNETTES | declares `IsBetweenQuestStartAndFinishScreensIgnoringVignettes` |
| CSoundThemeDef.h | CSOUNDTHEMEDEF_COPY | declares `Copy` and `operator=` |
| CSubtitleRenderer.h | CSUBTITLERENDERER_SETTEXTINFO_IMPLICIT_DTOR | takes the declared destructor of CSetTextInfo away: the PDBs mark it as compiler-generated |
| CTCCarryable.h | CTCCARRYABLE_CARRIEDPOSITIONINTERPOLATORS | declares the second `GetCarriedPositionInfo` |
| CTCHeroStats.h | CTCHEROSTATS_RESETDEATHDEFAULTS | declares the two resets |
| CTCInGameMenu.h | CTCINGAMEMENU_RECEIVINGINPUT | declares five members and the friend CInputProcessInGameMenu |
| CTCInventoryQuests.h | CTCINVENTORYQUESTS_GETQUESTPOSITIONANDREMOVEIT | declares `GetQuestPositionAndRemoveIt` |
| CTCParticleAttachmentTracker.h | CTCPARTICLEATTACHMENTTRACKER_UPDATEATTACHEDPARTICLES | declares `UpdateAttachedParticles` |
| CTCPhysicsBase.h | CTCPHYSICSBASE_GETINTERPOLATORS | declares `GetPositionInterpolator` and `GetOrientationInterpolator` |
| CTCTavernGameCardBlackjack.h | CTCTAVERNGAMECARDBLACKJACK_ALLOC | declares `Alloc` |
| CThingManager.h | CTHINGMANAGER_ADDTOLISTS | declares `AddToPhysicalList` and `AddToGameObjectList` |
| CThingMapManager.h | CTHINGMAPMANAGER_REMOVEMAPWHONODEFROMCELL | declares `RemoveMapwhoNodeFromCell` |
| CThingMapManager.h | CTHINGMAPMANAGER_CTOR_DTOR (with .._PLACE_PASS27) | declares constructor and destructor |
| CUserProfileManager.h | CUSERPROFILEMANAGER_DEVICERESETCALLBACK | the class with its two bases, `OnPreDeviceReset` and `OnPostDeviceReset` |
| CUserProfileManager.h | CUSERPROFILEMANAGER_DELETETEMPSAVESFORPROFILE, .._LOAD | declare one and three members |
| CWorld.h | CWORLD_GETFRAMEASSTRING | declares `GetFrameAsString` |
| CWorld.h | CWORLD_GETFRAMESTARTED3DRENDERING | `GetFrameStarted3DRendering`, one line, expanded in Fable.exe |
| NGraphicAppearance_CTCGraphicAppearance.h | CTCGRAPHICAPPEARANCE_DRAW | declares the two `Draw` |
| NGraphicAppearance_CTCGraphicAppearance.h | CTCGRAPHICAPPEARANCE_UPDATERENDEREDLASTFRAMEFLAG | declares the const member; the two members that it writes are mutable |
| NPlayerGui_CDrawNPCName.h | NPLAYERGUI_CDRAWNPCNAME_HIDESCREENSHOTMESSAGE | `HideScreenshotMessage`, one line, expanded in Fable.exe |
| NUISystem_CKeyRedefiner.h | CKEYREDEFINER_RESETBUTTONCOUNTS | declares `ResetButtonCounts` and the two counters |
| NUISystem_CManager.h | CMANAGER_SHOWERRORMESSAGE | declares both `ShowErrorMessage` and the enum in front of the class |
| NUISystem_CManager.h | CMANAGER_ERRORMESSAGE_ENUMERATORS | the two enumerators of ERRORMESSAGE_TYPE |

Nothing moves in any class. The names stand in all three PDBs, but these stand in FableWin.pdb and Ego_d.pdb only: `CWorld::GetFrameStarted3DRendering`, `CCombatManager::GetWorld`, `CEnginePrimitiveHandle::WasRendered`, `CDrawNPCName::HideScreenshotMessage`, `TransferBinaryOut` of `CPersistTraits<CBlendedParticleEffectSet>` and of `CPersistTraits<CCharString>`; in the new headers `CThingFilter_InArea(const C2DBoxF&)`, `CTCSoundAtmosphereVillage(CThing&)` and the two StatGet functions. The class records with these members are in all three. Other kits edit twelve of these headers too, most at other places and with other switches: CCombatManager.h, CPersistTraits.h and CTCHeroStats.h (C_NTEXT_2, the last C_NTEXT_7 too), CNewFrontendGameComponent.h (C_WSCRIPT_1), CDisplayEngine.h, CSoundThemeDef.h, CSubtitleRenderer.h, CThingMapManager.h, CUserProfileManager.h and NUISystem_CKeyRedefiner.h (C_NTEXT_8), NUISystem_CManager.h (C_COMPDELETE_1). In CThingMapManager.h both kits have the switch .._CTOR_DTOR with the same text: the kit that lands second drops it. The hunk in CInputEvent.h is the one of C_NTEXT_2, letter for letter: the kit that lands second drops it. CCombatManager.h lies on the text of C_NTEXT_2, which lands first and declares `RegisterAttackingCombatant`; 0x006EDC50 takes that switch.

## 3. Local classes

HEAD's texts of these rows define 410 classes, structs and enums of their own, in 100 rows, 108 of them STLport's. Now only 0x00663C40 has local classes, 25 of them, as at HEAD (localdefs.py, logs/localdefs.txt): it is here for one name. Every other class and enum comes from the shared headers.

## 4. Tests

109 rows have a new test that links the row's own object and runs its function with stand-ins for what it calls. Without the object none of them links. 0x0057A5A5 assigns a variable of an unnamed namespace, whose symbol depends on the path of the source; its test includes the source. 0x00663C40 keeps the test of HEAD, a model that does not link the row: only a name changes in it, the object is compared with Fable.exe. The stack is filled before the calls of the row's function in 104 of the 109 new tests that link their object; the other five functions (0x00406770, 0x00434DC0, 0x0051DF60, 0x0051DF70, 0x0051DFF0) are one `ret 4` without a frame. All pass (logs/kit_tests.log).

**Error control** (logs/controls.txt). In the own function of each of the 109 objects these places are changed, one at a time: every conditional jump (reversed), every number and every offset by one bit (4; not offsets from esp, not places with a relocation), the size of the return, and every store without a relocation (NOPs in its place). A few functions have none of these; there a register or the jump itself is changed. 1,606 errors planted, 1,528 noticed, and every test notices at least one. The 78 others, in 30 rows, have their reason per place in that file. In short: 5 instead of 1 for `true`; the bit of a comparison that only a NaN sets; addresses of empty tag or allocator objects that the called function never reads; start values that are overwritten before they are read; the end of the component map while the component bit is set, a state that no thing has; temporaries and flag bits that nothing reads. For 0x0057A5A5 three errors were planted in the source; all three are noticed.
