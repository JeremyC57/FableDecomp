# C_NTEXT_7: retail's names for 38 rows and their callees, shared classes in place of local ones

Account C kit, made on C's second machine. 38 rows, 37 new tests and one extended test, one new shared header, eleven shared headers with small declaration switches that are off by default, one new compiler flag. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at 232616bbcf, gated at GATEDSHA.

**On top: what needs reading**

- **Two rows of the order are not here.** 0x00428D39: C_ACTIONDTOR_1 has landed it, nothing is left to do. 0x005B43A2 (`AddClothingToThing`): C_NR402_1 lands it, because it calls 0x00706640, which gets its enum parameter there. This kit needs only the name of 0x005B43A2, for 0x005B4EA8. C_NR402_1 brings the same switch `.._ADDCLOTHINGTOTHING` in CTCInventoryClothing.h: the kit that lands second drops the hunk.
- **0x0041E6D3: all twelve used copies that differed from their homes are cured,** and four of the six unused ones. Its own function keeps every byte. See "Copies" below.
- **0x0098E1B0 is `CThreadedFileManager::ProcessDirtyDiscError`.** Its caller 0x004189C2 called it `GFFrameHook`, a made-up name. Now caller and row have the name of both PDBs.
- **0x00862780 called slot 77 of the creature `AreWeaponsUnsheathed`; it is `IsPlayerCharacter`.** The landed rows 0x00835940 (CThingAICreature) and 0x0052ABE0 (CThingPlayerCreature) stand in that slot and have that name, which all three PDBs have for both classes. The call is virtual, so no symbol shows it. Two more corrections there: the player's getter is `GetPPlayerCharacter` (FableWin.pdb and Ego_d.pdb; FableWin.exe calls it at this place), not the made-up `GetPCharacterThing`; and bit 10h of +0x6C is the type bit of CThingAICreature, not "has information to give".
- **0x006637D0 gets the flag /d2inlS20** (CATALOG_EDITS.tsv). HEAD had five classes in the row (C3DVector and CRightHandedSet with `__forceinline` members, CThing, CTCDParticleEmitter and a class of table slots). With the shared classes VC7.1 calls `CThing::GetTCDriver` and `CRightHandedSet::Set` and makes 430 bytes; Fable.exe has both expanded, and with the flag the function has its 444 bytes, all equal.
- **New inline controls stand in one row, 0x0041E6D3; no header gets one.** `forceinline` (FABLE_FORCEINLINE, once): on the speed specialization `~CCountedPointer<CTexture>`, because Fable.exe expands it at the end of `UI_ACTION_TYPE_LOAD_PHOTO` (0x00426788 calls 0x0041BB30); as a plain inline VC7.1 calls the destructor there. `optimize`, five more `#pragma optimize("s", on)` lines (8 at HEAD, 13 now): each returns to the size mode of this unit behind a part that is read in speed mode, or behind a header that ends its own blocks with `optimize("", on)`. The parts are fable_containers.h (iterator operators 0x0041C7A0, 0x0041C7B0, 0x0041C7C0), fable_ui_size_copies.h, CVectorMap.h, CPixelFormat.h (0x0041C850) and the members of `CCountedPointer<CTexture>` (0x0041BB30, 0x0041BC90, 0x0041BD80, 0x0041C030). They are there only for the copies; the row's own function has the same bytes as at HEAD.
- **Seven names stand in none of the three PDBs** (searched in the raw files): the STLport 4.6 heap and sort functions on Lionhead types (0x005140A0, 0x00819B10, 0x0081AA50, 0x0081B730, 0x0081B910, 0x0081BAD0, 0x0081D450). The PDBs hold other versions of the library. They have a line each in DESCRIPTIVE.tsv. The two `sort_heap` (0x007214A0, 0x0081C670) stand in FableWin.pdb and Ego_d.pdb, not in Ego_r.pdb.
- **16 catalog edits:** the flag above and 15 modules that said `_global` or another class than the function's own; 13 manifest names (MANIFEST_RELABEL.tsv).
- **Seven strong functions become pick-any, because they are template functions now:** 0x00819B10, 0x0081AA50, 0x0081B730, 0x0081B910, 0x0081BAD0, 0x0081C670 and 0x0081D450. Their old rows were plain functions with made-up names. home_change.py calls each change "template" and ends with 0; HOME_CHANGE.tsv needs no line for them.
- **38 addresses move in the name tracker** (EXPECTED_MOVES.tsv): 30 to `agree_pdb`, 7 to `agree_descriptive` (the seven names above), 1 to `agree_std`. 31 of them are rows of the kit, seven are callees whose last wrong caller stands here: 0x005B43A2, 0x0071FF00, 0x00734210, 0x0073A760, 0x0073A7D0, 0x009E3940 and 0x009E3970.

**On the built objects:** 38 of 38 own functions equal to Fable.exe in two comparisons, all bytes and all targets (logs/exe.txt); 38 tests pass; used copies that differ 0, unused 2 as at HEAD. One start address is not aligned as its object asks: 0x0057DE14 (4 mod 16, object 16), and HEAD's object asks the same.

The three tests of the owner, in one line each: *matches retail:* own functions have the bytes of Fable.exe, relocation targets included (logs/retail.tsv). *Behaves as retail:* 38 tests link the rows' own objects. *Clean portable C++:* 36 rows lose local classes, 37 of the 38 have none left, no new asm, no volatile, no new pragma but the size and speed modes that the homes of the copies have.

**Pairs of HEAD that the check before the build let through: one name in one row** (0x0041E6D3: `CCountedPointer<NUISystem::CComponent>::DeleteData`, pick-any copy, strong home 0x00428B10). One early check of this builder's own build line (clash_t.py) lets through only pairs that HEAD has with the same name, home, row and selections (the user's answer of 2026-12-28 for it: "Let old ones through"); the full gate is unchanged and knows no such list. logs/HEAD_PAIRS.tsv, control with a pair that HEAD does not have in logs/HEAD_PAIRS_CONTROL.txt. Step 6b on the trial objects: 0 clashes, 1 line of HEAD's debt.

**Copies that differ from their home**

| | HEAD | now |
|---|---|---|
| used | 12 | 0 |
| unused | 9 | 2 |

New ones: none. The two left are unused copies of 0x0041E6D3 with the bytes and call targets of HEAD's object: `CThing::HasTC` (home 0x004118C0) and `CTexture`'s scalar deleting destructor (home 0x0041BB00). Open work.

How the twelve of 0x0041E6D3 were cured: the headers of the iterators and of CPixelFormat are read in speed mode, as their homes are speed code; existing switches of the shared headers for the map of CUIState, the string comparison, the interface lookup and the list insertion; the members of `CCountedPointer<CTexture>` as inline specializations in speed mode with the text of engine/CCountedPointer.h; `size()` of three lists as inline specializations that compare the nodes, because `operator!=` of the iterator must stay a call in this row.

## 1. The rows

| Row | Now | Before |
|---|---|---|
| 0x004189C2 | `CMainGameComponent::Run(CGameComponent** next)` | own name as now; callees or classes change |
| 0x0041E6D3 | `NUISystem::CManager::Action(CCountedPointer<CAction>&)` | own name as now, see below |
| 0x004AE9C0 | `CNetworkClient::WaitForSync()` | `?M@C004ae9c0@@QAEXXZ` |
| 0x005140A0 | `std::__push_heap over the houses with CIsHouseLargerThan` | `?_Push_heap@@YIXPAPAVCThingBuilding@@JJPAV1@VCIsHouseLargerThan@@@Z` |
| 0x0057DE14 | `CTCHeroStats::ApplyPenaltyForDeath()` | `?ApplyPenaltyForDeath@CTCHeroStats_Methods@@QAEXXZ` |
| 0x005B4EA8 | `CTCInventoryClothing::AddClothingToMannequin(long item)` | `?fn_005b4ea8@@YIHPAUIC@@HH@Z` |
| 0x005F4519 | `CTCInventoryAbilities::AssignAbilitySwappingPC(long, unsigned long, long, NUISystem::CComponent*, NUISystem::CComponent*)` | `?AssignAbilitySwappingPC@CTCInventoryAbilities@@QAEXJKKPAUCComponent@@0@Z` |
| 0x006637D0 | `CreateWeaponHitTargetEffect(const CThing*, const C3DVector&, const C3DVector&, bool, bool, bool)` | `?CreateWeaponHitTargetEffect@@YIXPBVCThing@@ABVC3DVector@@1_N22@Z` |
| 0x006D6340 | `CTCHeroExperience::ApplyPenaltyForDeath()` | `?ApplyPenaltyForDeath@CTCHeroExperience_Methods@@QAEXXZ` |
| 0x007214A0 | `std::sort_heap over the texture layers of the hero (std::pair<long, CTCHeroMorph::CTextureLayer>)` | `??$sort_heap@UElement@N007214a0@@UCKeyPairCompareLess@2@@N007214a0@@YIXPAUElement@0@0UC...` |
| 0x00730610 | `CTCDoor::IsLockableByOwner() const` | `?CTCDoor_IsLockableByOwner@@YI_NPAVCTCDoor@@@Z` |
| 0x00731BE0 | `CTCSpotLight::SetAngle(float)` | `?CTCSpotLight_SetAngle@@YIXPAVCTCSpotLight@@M@Z` |
| 0x00749D60 | `CTCCreatureGenerator::StatRegisterClass()` | `?M@C00749d60@@QAEXXZ` |
| 0x00749DC0 | `CTCCreatureGenerator::AreAllCreaturesAlive() const` | `?fn_operator@@YI_NXZ` |
| 0x0077B070 | `CTCActivationTrigger::SetPTCReceptor(CTCActivationReceptorBase*)` | `?M@C_0077b070@@QAEXK@Z` |
| 0x007BED70 | `NThingShot::CTCShotDefinitionBase::IsKnockDown() const` | `?M@C_007bed70@@QAEEXZ` |
| 0x007BED80 | `NThingShot::CTCShotDefinitionBase::IsDecapitate() const` | `?M@C_007bed80@@QAEEXZ` |
| 0x007C3000 | `CTCDrainLife::CancelMove()` | `?M@C007c3000@@QAEXXZ` |
| 0x00819B10 | `std::__push_heap over the texture morphs of the hero` | `?_Push_heap@N00819b10@@YIXPAU?$pair@W4EHeroMorphType@N00819b10@@UCTextureMorphEntry@2@@...` |
| 0x0081AA50 | `std::__adjust_heap over the texture morphs of the hero` | `?_Adjust_heap@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@@JJU1@V?$CKeyPairCo...` |
| 0x0081B730 | `std::__unguarded_partition over the texture morphs of the hero` | `?__unguarded_partition@std@@YIPAU?$pair@JVCTextureMorphEntry@@@1@PAU21@0U21@UCKeyPairCo...` |
| 0x0081B910 | `std::__pop_heap over the texture morphs of the hero` | `?__pop_heap@@YIXPAUSKeyedRecord20@@00U1@UCKeyPairCompareLess@@PAJ@Z` |
| 0x0081BAD0 | `std::__make_heap over the texture morphs of the hero` | `?__make_heap@std@@YIXPAU?$pair@JVCTextureMorphEntry@@@1@0UCKeyPairCompareLess@1@0PAH@Z` |
| 0x0081C670 | `std::sort_heap over the texture morphs of the hero` | `?sort_heap@@YIXPAUSTextureMorphPair@@0UCKeyPairCompareLess@@@Z` |
| 0x0081D450 | `std::__partial_sort over the texture morphs of the hero` | `?__partial_sort@std@@YIXPAU?$pair@JVCTextureMorphEntry@@@1@000UCKeyPairCompareLess@1@@Z` |
| 0x00862780 | `CModeStandBase::UpdateIdleAnim(CAnimateThing& anim)` | own name as now; callees or classes change |
| 0x008977F0 | `CGameScriptInterface::ApplyHeroPenaltyForDeath() const` | own name as now; callees or classes change |
| 0x0089AFF0 | `CGameScriptInterface::EntitySetCombatAbility(const CScriptThing& thing, float ability) const` | own name as now; callees or classes change |
| 0x0098E1B0 | `CThreadedFileManager::ProcessDirtyDiscError()` | `?M@C0098e1b0@@QAEXXZ` |
| 0x009AC9E0 | `CDefinitionManager::ScrambleDefs(bool)` | `?M@C009ac9e0@@QAEXH@Z` |
| 0x009F8C10 | `CProfileManager::Update()` | `?M@C009f8c10@@QAEXXZ` |
| 0x009FD2B0 | `CGraphicDataBank::GetTextureType(const CGraphicHeader& header, bool param)` | own name as now; callees or classes change |
| 0x00A0A940 | `CRenderManagerCore::Init(IDirect3DDevice9* device)` | `?Init@CRenderManagerCore_Init@@QAEXPAUIDirect3DDevice9@@@Z` |
| 0x00AA7EA0 | `CChunkedFileSuperChunk::CountSubChunksOfType(const char*) const` | `?CountSubChunksOfType@CChunkedFileSuperChunk@@QBEJPBD@Z` |
| 0x00ABFCD0 | `C3DMeshFileMaterialChunk::HasExtendedProperties() const` | `?HasExtendedProperties@C3DMeshFileMaterialChunk_Methods@@QAE_NXZ` |
| 0x00AC3E00 | `C3DClothPrimitive::C3DClothPrimitive(const C3DMeshFileClothChunk& chunk)` | own name as now; callees or classes change |
| 0x00B5A160 | `CEngineScreenEffectColourFilter::UpdateUVs()` | `?UpdateUVs@CEngineScreenEffectColourFilter_UpdateUVs@@QAEXXZ` |
| 0x00B8FAD0 | `CEnginePrimitiveTypeInfo::RegisterPrimitiveManager(CEnginePrimitiveManager* manager)` | `?RegisterPrimitiveManager@CEnginePrimitiveTypeInfo_Methods@@QAEXPAVCEnginePrimitiveMana...` |

"Before" is the spelling of the row's object at HEAD. Names: Ego_r.pdb and FableWin.pdb unless said above. 0x006637D0 stands in an unnamed namespace, whose hash depends on the file path; the row's leaf has the hash of the built object. All three PDBs have the name with this signature, with a hash of their own.

0x0041E6D3 changes one word in its classes: the first parameter of `AssignAbilitySwappingPC` is a `long`, as in both PDBs (0x005F4519), not an `EHeroAbility`. The rest of its change is the cure of the copies and eight local classes that come from shared headers now.

## 2. Shared headers

Eleven headers with small switches that are off by default: one switch each, CAnimateThing.h two. Declarations only, but for four one-line getters. Nothing moves in any class. With the switches off no reader changes its preprocessed text: 2,891 rows see CNetworkClient.h, 2,883 CMainGameComponent.h, 226 CTCHeroStats.h, 131 CTCInventoryAbilities.h, 44 CTCInventoryClothing.h, 129 CTCCombat.h, 111 CAnimateThing.h, 32 CParticleProgram.h, 14 C3DClothPrimitive.h, 13 CThreadedFileManager.h, 5 C3DMeshFileClothChunk.h; none differs (logs/readers.txt).

| Header | Switch | What it declares |
|---|---|---|
| CMainGameComponent.h | FABLE_RETAIL_CMAINGAMECOMPONENT_RUN | `UpdateRegular`, and protected `UpdateAverageFrameDuration` and `Shutdown` |
| CNetworkClient.h | FABLE_RETAIL_CNETWORKCLIENT_WAITFORSYNC | `WaitForSync` |
| CThreadedFileManager.h | FABLE_RETAIL_CTHREADEDFILEMANAGER_PROCESSDIRTYDISCERROR | `ProcessDirtyDiscError` |
| CTCHeroStats.h | FABLE_RETAIL_CTCHEROSTATS_APPLYPENALTYFORDEATH | `ApplyPenaltyForDeath` |
| CTCInventoryAbilities.h | FABLE_RETAIL_CTCINVENTORYABILITIES_ASSIGNABILITYSWAPPINGPC | `AssignAbilitySwappingPC` |
| CTCInventoryClothing.h | FABLE_RETAIL_CTCINVENTORYCLOTHING_ADDCLOTHINGTOTHING | `AddClothingToThing`, `AddClothingToMannequin` |
| CProfileManager.h (new) | none | the class with `Update`; members not laid out |
| C3DMeshFileClothChunk.h | FABLE_RETAIL_C3DMESHFILECLOTHCHUNK_CONTENTS | the const finders of the groups; `GetMaterialIndex`, `GetCompiledCodeSize`, `PeekCompiledCode`, expanded in Fable.exe |
| CTCCombat.h | FABLE_RETAIL_CTCCOMBAT_ISUSINGUNARMEDCOMBATIDLE | `IsUsingUnarmedCombatIdle` |
| CAnimateThing.h | FABLE_RETAIL_CANIMATETHING_RESETTRANSISTIONANIMATIONMODES | `ResetTransistionAnimationModes` |
| CAnimateThing.h | FABLE_RETAIL_CANIMATETHING_ISMAINANIMLOOPING | `IsMainAnimLooping`, expanded in Fable.exe |
| CParticleProgram.h | FABLE_RETAIL_CPARTICLEPROGRAM_ADDGROUP | `ReserveGroups`, `AddGroup` |
| C3DClothPrimitive.h | FABLE_RETAIL_C3DCLOTHPRIMITIVE_CTOR_FROM_CHUNK | the constructor from a C3DMeshFileClothChunk, for use with the virtual destructor of the switch .._VIRTUAL_DTOR |

All names stand in Ego_r.pdb and FableWin.pdb, but the four getters: FableWin.pdb and Ego_d.pdb. The names of the last four headers, and the virtual destructor of C3DClothPrimitive, were searched in the raw files: all three PDBs have them, but `IsMainAnimLooping`. C_NHARD_2 edits CTCCombat.h and C_NHEAD_3 CParticleProgram.h too, with other switches at other places.

## 3. Local classes

Only 0x0041E6D3 has local classes left: 29 of HEAD's 37 (counted by localdefs.py), see below.

The last two rows with a few local classes have the shared ones now, each with the declarations that were added to the header:

| Row | Class | With the shared class |
|---|---|---|
| 0x00862780 | CTCCombat, CAnimateThing | 798 bytes, equal to Fable.exe |
| 0x00AC3E00 | CParticleProgram, C3DClothPrimitive | 441 bytes, equal to Fable.exe |

0x00862780 no longer reads flag bits by hand: it calls `IsMainAnimFinished`, `GetMainAnimType` and `IsMainAnimLooping`, the three members that FableWin.exe calls at these places. `IsMainAnimFinished` there calls `CAnimSet::IsFinished`, which only reads the bit; here it reads the bit itself (the existing switch FABLE_RETAIL_CANIMSET_STRAFE_FINISHED_INLINE). With the call the row has the same bytes, but it keeps an unused copy of `CAnimSet::IsFinished` with 8 bytes, and the row that has this name, 0x00668A80, has 23. Those 23 bytes test for an empty list first, as `CAnimateThing::IsMainAnimFinished` does in FableWin.exe: the name of 0x00668A80 may be wrong. It is not a row of this kit; open question.

0x0041E6D3: each class was tried once, one at a time, with its shared header and the switches that declare the members used here. Eight classes and three enums come from the headers now: CWeaponDef, CTCInventoryWeapons, CTCInventoryStats, CTCQuickAccessMenu, CTCGamePlayer, CPlayerGuiDef, CTCWeapon, CWorld, EWeaponClass, EHeroAbility, EHeroTrainableStatType. The 29 others are open work:

- the header does not declare a member that the row uses, under any switch: CAnimationEntry, CTCHeroStats, CTCInventoryMap, CTCInventoryQuests, CTCInventoryExperience, CTCInventoryClothing, CTCInventoryAbilities, CTCQuestCompletionUI, CTCInGameMenu, CTCPhotojournalCapture, CTCHeroOnlineScoreboard, CFrontEndManager, CRedefinerList;
- other bytes than Fable.exe: CEngineGraphic, CTBaseSingletonNoDefaultAlloc, CHeroAbilityDef;
- the header brings in another class that the row still has: CThingBaseDef, CThingObjectDef, CTCInventoryItem, CQuestManager, CTCBoastUI, CTCTavernGame, CPlayerGui; these must go over together;
- did not compile in the one try for another reason: CObjectAugmentationsDef, CThingPlayerCreature, CTCInventory (private members), CTCInventoryTrade, CActionParamCCountedPointer (the compiler did not end within 70 seconds);
- no shared header: CActionParam2DVector.

## 4. Tests

37 rows have a new test that links the row's own object and runs its function with stand-ins for what it calls. 0x0041E6D3 keeps its landed test, which runs the row's object for two of the function's cases and a model for others; a third case is added for the object, the one with the changed call: `UI_ACTION_TYPE_ASSIGN_SPELL_PC`, 256 situations, both branches. Without the row's object none of the 38 links. All pass (logs/kit_tests.log).

Error control (logs/ctl.log): one byte is changed in the object, and the test must notice it. Changed one at a time, in the own function of all rows: every conditional jump, every offset through a register other than the stack pointer, every number written in an instruction (arithmetic, compare, store, push), every `neg`, and the `xor al, al` of 0x00749DC0. Not changed: places that the linker fills in (calls, addresses, constants in the data section), offsets from the stack pointer, the choice of registers. For 0x0041E6D3 only the code of the new case (0x00422053 to 0x00422100) was changed, 28 errors.

657 errors in 38 rows, 622 noticed. The 35 others:

- 0x004189C2 (2), 0x0057DE14, 0x00730610, 0x00862780 (3): a `true` that becomes 5 is still true.
- 0x007214A0 (6), 0x0081B910 (2), 0x0081BAD0 (2), 0x0081C670 (5): the constants of the division of a distance by 24, which give the same quotient for all lengths that fit in memory here; and at 0x0081C696 a remainder that the division drops.
- 0x0081C670 (1): the null pointer that only carries a type; the callee does not read it.
- 0x00862780 (3): two zeros in the default CAnimInit that `Init` overwrites, and the length of a compare that ends at the first byte.
- 0x0041E6D3 (1): the end of the component map; it is read only when the interface bit is set and the map has no such entry.
- 0x00AC3E00 (8): `free` of a null pointer; the alignment and size of the stack frame; the size asked of `new`; four places in the release of the temporary group, whose count cannot reach zero there because the assignment before it holds one more.

The empty functions (0x004AE9C0, 0x00749D60, 0x007C3000, 0x0098E1B0, 0x009AC9E0, 0x009F8C10) have nothing that can be changed; their tests call them a million times and look at the object and the stack.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 2 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 0 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 2.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??_GCTexture@@QAEPAXI@Z` | 0x0041BB00 | 1: 0x0041E6D3 | none |
| `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` | 0x004118C0 | 1: 0x0041E6D3 | none |

## Landing

- Queue subject: `land: 38 functions and the calls to them carry retail's names, on the shared classes (C_NTEXT_7)`
- CParticleProgram.h is edited by C_NHEAD_3 too, CTCCombat.h by C_NHARD_2, CTCInventoryClothing.h by C_NR402_1: the kit that lands second lays its hunk on the other's text and makes its BASE line new.
