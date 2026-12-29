# C_NR3P3_1: names of the combined order: CThingComponentSet, CFileInstaller, CInputManager, CQuestManager and the empty text of CCharString, 46 rows

Account C link-first kit, from the combined order (names and wrong copies), lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Measured against Fable.exe itself:** all 46 functions have its bytes and its target at every relocation (exe.py: `rows 46 equal to Fable.exe 46 other bytes 0 other target 0`; retail.sh, with exception tables and strings: `RETAIL rows 46 {'EQUAL': 46}`). One target stands in no table of names: the exception handler of 0x009F5D70 is 0x012109E0, `mov eax,0x013694B4 ; jmp 0x00BFEB34` (`__CxxFrameHandler`). Its table at 0x013694B4 was compared by hand, because retail.sh does not follow it: two states, one try block, one catch of everything at 0x009F5DE9, as in the object. The names of the three `?A0x` functions are read from the object.
- **0x0083AF60 `CHitParameters::GetPHitMaterialDef` goes from strong to pick-any (on the MAY list of home_change.py).** FableWin.pdb has it on line 123 of hit_parameters.hpp and takes it from thing_game_object.obj, while the class has an object of its own (hit_parameters.obj). So it is inline. HOME_CHANGE.tsv has the line.
- **0x004B02F0, 0x004B1D30 and 0x004B2280 stand in one file, that of 0x004B1D30.** In quest_manager.cpp they stand together (FableWin.pdb), and Fable.exe expands RemoveAvailableQuestCardType 0x004B02F0 in the two others. With `inline` VC7.1 leaves a pick-any copy of 27 bytes in their objects, beside the strong home. In one file there is one strong definition and no copy. 0x004B02F0 and 0x004B2280 include that file.
- **0x008702D0, the constructor `CThingComponentSet::CEntry::CEntry()`, is inline (strong to pick-any, on the MAY list).** FableWin.pdb has it on line 22 of thing_component_set.hpp and takes it from definition_manager.obj. In Fable.exe 0x00870396 gives its address to the array constructor 0x004038C0, for elements of 9 bytes. The row includes the file of 0x00870480, which uses it.
- **Two classes stand in the row's file, accepted by main (REVIEW of the local-model check):**
  - 0x007E35F0 `CTCAtmosPlayer`: no shared header has this class. Its base is CTCBase, as in the RTTI of Fable.exe (rtti_bases.tsv).
  - 0x0099CC80 `_String_base`: stlport/fable_string.h has it too, and also the basic_string, allocator and char_traits of the row. Tried once with that header: 146 bytes, Fable.exe has 141.
- **Four more rows stand on shared headers now, equal to Fable.exe in all bytes and targets:** 0x009E73F0 on stlport/fable_containers.h, fable_string.h and engine/CSymbolMap.h (412 bytes, with the switches of the landed 0x006FC950); 0x009F50A0 on engine/CInputEvent.h and engine/CInputManager.h (201 bytes); 0x0087AA10 and 0x0087AFF0 on engine/NCameraModes_CProjectileWeaponParams.h (CTanMethod, CCotMethod) and the template of engine/NMaths_GetRootsNumerically.h, with 2 pi as `TWO_PI` 0x0124F2B8. No shared header has the function object of 0x008185B0 and `CVersion` of 0x009F5D70.
- **0x009F6A70 is `CInputEventPackage::~CInputEventPackage()`; it was landed as the destructor of `std::vector<CInputEvent>`.** The two have the same 49 bytes, because the vector is the only member with something to destroy, so the bytes alone do not tell them apart. The name follows from the caller: Fable.exe has one call of 0x009F6A70, at 0x009F5DDB in LoadAllEventPackages 0x009F5D70, for its local package, and there the compiled source calls the destructor of the package. FableWin.pdb (lib_input_manager.obj) and Ego_d.pdb have the function. The row includes the file of 0x009F5D70.
- **Five tests are no evidence for their row in the gate** (MODEL_TESTS.tsv). 0x008A9DB0 and 0x009F50A0 keep a test that only holds a copy of the function; in the object of each one name changes (co.sh: NAME_ONLY). 0x009E73F0 has a new test that links the row: its object holds copies now that HEAD's object did not have. 0x008185B0, 0x0087AA10 and 0x0087AFF0 have a test that the plain link of the gate cannot join to the function:
  **The tests of 0x008185B0, 0x0087AA10 and 0x0087AFF0 run the row's function only with `/OPT:NOREF`.** Its name holds the number of an unnamed namespace, so no other file can call it, and a plain link drops it. In a plain link the test takes `TWO_PI` from the row's object, checks it, and runs its own model only. With `/OPT:NOREF` it finds the function in the program and compares the results float for float: 3926 of 4041, 4030 of 4037 and 4031 of 4037 cases (the others lie too near an edge for a float comparison). For 0x008185B0 the test of 0x00816410 runs the function as well, through `GetClosestPointToPos2D`. Log of these runs, with 33 errors put in and all found: logs/NOREF_TESTS.txt.
- **No new copy differs from its home (new: 0).** The copy of `IS_THING_DEAD<CIntelligentPointer<const CThingCreatureBase> >` (39 bytes, home 0x00910BE0, nothing calls it) in 0x00910D50 and 0x00910DA0 is the old one of 0x00910DF0: the two rows include that row's file, and HEAD's object of 0x00910DF0 holds the same copy, byte for byte (comdat_cmp.py; logs/IS_THING_DEAD_COPIES.txt). Its two lines in PK_DEBT.tsv and T3_ADD.tsv say the same: an old debt of 0x00910DF0, seen through two more rows.
- **thincheck says NOT IN THE OBJECT for three rows.** Their own name holds the `?A0x` number of an unnamed namespace, and that number depends on the path of the source. Compared under the name that the built object has (logs/thin_A0x.txt), all three are equal over the whole length:

| Row | Bytes | Relocations |
|---|---|---|
| 0x008185B0 | 1360 | 28 |
| 0x0087AA10 | 1504 | 38 |
| 0x0087AFF0 | 1522 | 43 |

- **The table had the wrong address for the constructor `CDefString::CDefString(CCharString const &)`.** rebuild/oracles/reloc_bindings.tsv bound `??0CDefString@@QAE@ABVCCharString@@@Z` to 0x009D5060. That function is `CDefString::SetString`, 24 bytes, which returns nothing. The constructor stands at 0x005DF530: 19 bytes, which call SetString and return `this`. In FableWin.pdb it is inline (lib_definition_string.hpp, line 58). TABLE_CHANGES.tsv takes the line with 0x009D5060 out and adds one with 0x005DF530.
  - Only 0x0086BB60 and 0x00870750 called the name, and both write the constructor inline now and call SetString. The copy in their objects equals 0x005DF530 in all 19 bytes and in the call target (logs/CDEFSTRING_CTOR.txt).
  - Six landed rows outside the kit hold a copy too; none of them calls it. In 0x005DB4C0 0x005DB530 0x009ADAE0 0x009ADC90 0x009AE7C0 it equals 0x005DF530. In 0x004670F5 it has 21 bytes, because that file is compiled for size with an EBP frame; it differed from the old address as well, and the kit does not touch it.
- **Gap found: 0x005DF530 has no row.** Nothing in Fable.exe calls it or holds its address. The kit adds no row; whether it gets one is for the owner to decide.
- **For account A: the corrected binding.** With it 0x009D5060 has one name instead of two (split_pdb_multi to agree_pdb), and 0x005DF530 comes into the tracker without a row (agree_pdb). Both moves stand in EXPECTED_MOVES.tsv, added by hand, because the builder does not predict them. Nothing is to be done for 0x005DF530.
- **Seven shared headers get switches, CThingComponentSet.h and CInputManager.h two; all are off by default** (table below).
- **Left out, 8 rows of the order's list:**
  - 5 have nothing left to do (kits that landed since have corrected them): 0x0080FD90 0x00833800 0x008E35F0 0x00A3F960 0x00A3F970.
  - 0x009BB0D0, 0x009BBCC0 and 0x009BC120 are in the kit C_PERSISTCTX_2.
- 0x00816410 and 0x008158D0 keep their texts; they include the file of 0x008185B0. 0x009AD350 keeps its text too. All three get a changed test. 0x00910D50 and 0x00910DA0 include the file of 0x00910DF0. The Leaf line of 22 rows changes.

## 1. What changes

46 rows. 15 functions take another name; the others keep theirs and only call by better names. Shared headers: 7 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NR3P3_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x004B02F0 | `void CQuestManager::RemoveAvailableQuestCardType(CCharString *)` | `void CQuestManager::RemoveAvailableQuestCardType(CCharString const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007646C0 | `CCountedPointer * Move_CountedPointer_007646c0(CCountedPointer *, CCountedPointer *, CC...` | `CCountedPointer<NShape::CShape> * std::__copy<CCountedPointer<NShape::CShape> *, CCountedPointer<NShape::CShape> *, int>(CCountedPointer<NShape::CShape> *, CCountedPoi...` | STLport; in no PDB, reason below |
| 0x0077F270 | `void CVectorMap_TargetPoints::Add(CCharString const &, STargetPoint const &)` | `void CVectorMap<CCharString, C3DVector, CKeyPairCompareLess<CCharString, C3DVector>>::Insert(CCharString const &, C3DVector const &)` | FableWin.pdb, Ego_d.pdb |
| 0x00786580 | `void CCoverListOwner_00786580::RemoveThingFromCoverList(CThing *)` | `void CTCSkeletalMorph::ClearSkeletalMorphs(long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007E35F0 | `void C::Ask(int)` | `void CTCAtmosPlayer::SetPos(C3DVector const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0082A230 | `bool CMarkerInfo::IsRotatedOnMap(void)` | `bool CMiniMapDisplay::CMarkerInfo::IsRotatedOnMap(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0083AF60 | `CDefPointer<CDefPointee> CThing::GetPBaseDef(void) const` | `CDefPointer<CMaterialDef const> CHitParameters::GetPHitMaterialDef(void) const` | FableWin.pdb, Ego_d.pdb |
| 0x008702D0 | `InvalidHandle * Handle_InitInvalid_008702d0(InvalidHandle *)` | `CThingComponentSet::CEntry::CEntry(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00870370 | `void SmallVector<Entry_00870370>::Resize(int, Entry_00870370 const &)` | `void CSmallVector<CThingComponentSet::CEntry, 8>::resize(long, CThingComponentSet::CEntry const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00870480 | `void CThingComponentSet::Add(CEntry const &)` | `void CSmallVector<CThingComponentSet::CEntry, 8>::push_back(CThingComponentSet::CEntry const &)` | FableWin.pdb, Ego_d.pdb |
| 0x00910D50 | `CMessageEvent * CAIStateGroup_MinionGuardHeardYellForHelp::FindYellForHelpEvent(void)` | `CMessageEvent const * CAIStateGroup_MinionGuardHeardYellForHelp::FindYellForHelpEvent(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009C3A60 | `CBufferChunk * CFileInstaller::AllocateBuffer(bool)` | `CFileInstaller::CBufferChunk * CFileInstaller::AllocateBuffer(bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009C7EB0 | `bool CGroupEntry::UnloadResource(void)` | `bool NGameText::CGroupEntry::UnloadResource(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009F4D40 | `bool CInputManager::IsEventInQueue(CInputEvent const &)` | `bool CInputManager::IsEventInQueue(CInputEvent const &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009F6A70 | `std::vector<CInputEvent>::~vector<CInputEvent>(void)` | `CInputEventPackage::~CInputEventPackage(void)` | FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004B9250 | `void std::list<CQuestManager::CQuestCard>::remove_if<CIsQuestCardWithDefName>(CIsQuestCardWithDefName)` | 0x004B02F0 |
| 0x00706000 | `bool CTCHeroAttachableAppearanceModifiers::IsWearingAppearanceModifier(long, EHeroAttachableAppearanceModifierType) c...` | 0x0089B530 |
| 0x0077F130 | `void std::vector<std::pair<CCharString, C3DVector>>::push_back(std::pair<CCharString, C3DVector> const &)` | 0x0077F270 |
| 0x00786EC0 | `CTCSkeletalMorph::CSkeletalMorph * std::__copy<CTCSkeletalMorph::CSkeletalMorph *, CTCSkeletalMorph::CSkeletalMorph *...` | 0x00786580 |
| 0x008AE660 | `void CTCAIScratchpad::AddGossip(CCharString)` | 0x008A9DB0 |
| 0x00910CF0 | `CMessageEvent const * CMessageEventManager::FindMostRecentMessage<CFilter_Bind3<CMessageEventFilter_IsOfType, CMessag...` | 0x00910D50, 0x00910DA0 |
| 0x0099C550 | `void std::_String_base<unsigned short>::_M_throw_length_error(void) const` | 0x0099CC80 |
| 0x009C3330 | `void CFileInstaller::FreeBuffer(CFileInstaller::CBufferChunk *)` | 0x009C3AE0 |
| 0x009D5060 | `void CDefString::SetString(CCharString const &)` | 0x0086BB60, 0x00870750 |
| 0x0124F2B8 | `double const TWO_PI` | 0x00816410, 0x008185B0, 0x0087AA10, 0x0087AFF0 |
| 0x0129AAF4 | `char const CCharString::NullChar` | 0x009959F0, 0x00995A20, 0x00995A80, 0x009AD580, 0x009ECC70 |

**Not a plain rename.** Rows were landed with helper names or with classes of their own, so that a caller and the function it calls did not have one name; two rows called a constructor that Fable.exe expands, and bound its name to CDefString::SetString; 0x004B1D30 and 0x004B2280 held a second definition of 0x004B02F0. The kit has 46 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01237F1C | `CIntelligentPointer<const CThing>` | 1 | 1 | 0 | 1 | 0 | 0x00910D50 0x00910DA0 0x00910DF0 |
| 0x0125A894 | `CIntelligentPointer<const CThingTrackNode>` | 1 | 1 | 1 | 1 | 0 | 0x008FE983 |
| 0x0125AAEC | `CIntelligentPointer<const CThingCreatureBase>` | 1 | 1 | 0 | 1 | 0 | 0x00910D50 0x00910DA0 0x00910DF0 |
| 0x01264BAC | `CIntelligentPointer<const CThingAICreature>` | 1 | 1 | 1 | 1 | 0 | 0x008124A0 0x00812550 |

**Renamed homes.** 15 homes change their name. 14 of the new names are in the PDBs. Not in this spelling in a PDB: 0x007646C0; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x004B02F0 | `?RemoveAvailableQuestCardType@CQuestManager@@QAEXPAVCCharString@@@Z` | `?RemoveAvailableQuestCardType@CQuestManager@@QAEXABVCCharString@@@Z` |
| 0x007646C0 | `?Move_CountedPointer_007646c0@@YIPAUCCountedPointer@@PAU1@00USIteratorTag@@1@Z` | `??$__copy@PAV?$CCountedPointer@VCShape@NShape@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCShape@NShape@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z` |
| 0x0077F270 | `?Add@CVectorMap_TargetPoints@@QAEXABVCCharString@@ABUSTargetPoint@@@Z` | `?Insert@?$CVectorMap@VCCharString@@VC3DVector@@V?$CKeyPairCompareLess@VCCharString@@VC3DVector@@@@@@QAEXABVCCharString@@ABVC3DVector@@@Z` |
| 0x00786580 | `?RemoveThingFromCoverList@CCoverListOwner_00786580@@QAEXPAVCThing@@@Z` | `?ClearSkeletalMorphs@CTCSkeletalMorph@@QAEXJ@Z` |
| 0x007E35F0 | `?Ask@C@@QAEXH@Z` | `?SetPos@CTCAtmosPlayer@@QAEXABVC3DVector@@@Z` |
| 0x0082A230 | `?IsRotatedOnMap@CMarkerInfo@@QAE_NXZ` | `?IsRotatedOnMap@CMarkerInfo@CMiniMapDisplay@@QBE_NXZ` |
| 0x0083AF60 | `?GetPBaseDef@CThing@@QBE?AV?$CDefPointer@UCDefPointee@@@@XZ` | `?GetPHitMaterialDef@CHitParameters@@QBE?AV?$CDefPointer@$$CBVCMaterialDef@@@@XZ` |
| 0x008702D0 | `?Handle_InitInvalid_008702d0@@YIPAUInvalidHandle@@PAU1@@Z` | `??0CEntry@CThingComponentSet@@QAE@XZ` |
| 0x00870370 | `?Resize@?$SmallVector@UEntry_00870370@@@@QAEXHABUEntry_00870370@@@Z` | `?resize@?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QAEXJABVCEntry@CThingComponentSet@@@Z` |
| 0x00870480 | `?Add@CThingComponentSet@@QAEXABUCEntry@@@Z` | `?push_back@?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QAEXABVCEntry@CThingComponentSet@@@Z` |
| 0x00910D50 | `?FindYellForHelpEvent@CAIStateGroup_MinionGuardHeardYellForHelp@@QAEPAVCMessageEvent@@XZ` | `?FindYellForHelpEvent@CAIStateGroup_MinionGuardHeardYellForHelp@@AAEPBVCMessageEvent@@XZ` |
| 0x009C3A60 | `?AllocateBuffer@CFileInstaller@@QAEPAUCBufferChunk@@_N@Z` | `?AllocateBuffer@CFileInstaller@@IAEPAVCBufferChunk@1@_N@Z` |
| 0x009C7EB0 | `?UnloadResource@CGroupEntry@@QAE_NXZ` | `?UnloadResource@CGroupEntry@NGameText@@UAE_NXZ` |
| 0x009F4D40 | `?IsEventInQueue@CInputManager@@QAE_NABVCInputEvent@@@Z` | `?IsEventInQueue@CInputManager@@IBE_NABVCInputEvent@@@Z` |
| 0x009F6A70 | `??1?$vector@VCInputEvent@@V?$allocator@VCInputEvent@@@std@@@std@@QAE@XZ` | `??1CInputEventPackage@@QAE@XZ` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x004B02F0 | CQuestManager SubList | none |
| 0x007646C0 | CCountedPointer SCountBlock SIteratorTag | none |
| 0x0077F270 | CCharString CTargetPointPairVector CVectorMap_TargetPoints STargetPoint STargetPointPair | none |
| 0x00786580 | CCharString CCoverEntryVector CCoverListOwner_00786580 SCoverEntry SRandomAccessIteratorTag | none |
| 0x007E35F0 | C S | CTCAtmosPlayer (its name in the kit) |
| 0x007F9FF0 | CThing CThingCompare_BestForTargeting2 CVectorCompare_BestForTargeting | none |
| 0x008124A0 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x00812550 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x0082A230 | CMarkerInfo CPlayerGui CPlayerGuiDef SGuiMarkerIcons_0082a230 | none |
| 0x0083AF60 | CDefPointee CDefPointer CThing | none |
| 0x008702D0 | InvalidHandle | none |
| 0x00870370 | Entry_00870370 SmallVector | none |
| 0x00870480 | CDefString CEntry CSmallVector CThingComponentSet | none |
| 0x00870750 | CDefString CEntry CSmallVector_CEntry CThingComponentSet | none |
| 0x008707A0 | CDataInputStream CDefString CEntry CMemoryDataInputStream CSmallVector CThingComponentSet | none |
| 0x0087AA10 | CTanMethod | none |
| 0x0087AFF0 | CCotMethod | none |
| 0x0089B530 | CCharString CDefinitionManager CGameDefinitionManager CPlayer CTCHeroAttachableAppearanceModifiers_Retail CThingPlayerCreature CThing_Retail pair | none |
| 0x008A9DB0 | CCharString | none |
| 0x008FE983 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x00910D50 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionGuardHeardYellForHelp CFilter_Bind2 CFilter_Bind3 CMessageEventFilter_HasExtraData CMessageEventFilter_IsForThing CMessageEventFilter_IsOfType CMessageEventManager CWorld | none |
| 0x00910DA0 | CAIBrain CAIStateGroupBase CAIStateGroup_MinionGuardHeardYellForHelp CFilter_Bind2 CFilter_Bind3 CMessageEventFilter_HasExtraData CMessageEventFilter_IsForThing CMessageEventFilter_IsOfType CMessageEventManager CWorld | none |
| 0x009959F0 | CBasicString CCharString CCharStringData CDataOutputStream CDataStream | none |
| 0x00995A20 | CBasicString CCharString CCharStringData CDataOutputStream | none |
| 0x00995A80 | CBasicString CCharString CCharStringData CDataOutputStream | none |
| 0x009AD580 | CCRC CCharString CCharStringData CDefClassInfo CDefinitionManager CKeyPairCompareLess CVectorMap pair | none |
| 0x009C3A60 | CBufferChunk CBufferChunkArray CFileInstaller | none |
| 0x009C3AE0 | CActiveFile CActiveRead CBufferChunk CFileInstaller _OVERLAPPED | none |
| 0x009C4F20 | CActiveFile CCharString CCompressorZlib CCriticalSectionLock CFileInfo CFileInstaller CPendingWrite CWideString _Const_traits _Identity _List_base _List_iterator _List_iterator_base _List_node _List_node_base _Nonconst_traits _RTL_CRITICAL_SECTION _Rb_tree _Rb_tree_base _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy allocator less list pair set | none |
| 0x009C71A0 | CActiveFile CCompressorZlib CFileInstaller CPendingWrite _List_base _List_node _List_node_base _STLP_alloc_proxy allocator list | none |
| 0x009C7EB0 | CBankFileAsyncData CDataBankEntryOwner_Retail CGroupEntry CIVCountedPointer_Resource CResourceObject_Retail | none |
| 0x009E73F0 | CCharString CSymbolInfo CSymbolMap _STLP_alloc_proxy _Vector_base __false_type allocator bidirectional_iterator_tag forward_iterator_tag input_iterator_tag pair random_access_iterator_tag vector | none |
| 0x009ECC70 | CCharString CCharStringData CConsole CGenericVar _STLP_alloc_proxy _Vector_base allocator less map pair vector | none |
| 0x009F4D40 | CInputEvent CInputManager CRetailVector | none |
| 0x009F50A0 | CChecksum CInputEvent CInputManager CInputManagerInit NativeVector | none |
| 0x009F5D70 | CAFile CInputEventPackage CInputManager | CVersion |
| 0x009F6A70 | CInputEvent _STLP_alloc_proxy _Vector_base __false_type __true_type __type_traits allocator vector | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CConsole.h | FABLE_RETAIL_CCONSOLE_KEYBINDINGS | declares ConsoleAddKeyBinding, writes AddKeyBinding inline and gives KeyBindingMap its type map<char, CCharString> | 0x009ECC70 |
| engine/CFileInstaller.h | FABLE_RETAIL_CFILEINSTALLER_CACTIVEFILE_IMPLICIT_DTOR | leaves the destructor of CActiveFile to the compiler | 0x009C4F20 0x009C71A0 |
| engine/CInputEvent.h | FABLE_RETAIL_CINPUTEVENT_KEYBOARD_SETTERS | declares SetAsKeyboardKeyPressed, Held and Released and names the first four event types | 0x009F50A0 |
| engine/CInputManager.h | FABLE_RETAIL_CINPUTMANAGER_EVENTQUEUE | declares IsEventInQueue and LoadAllEventPackages, both protected | 0x009F4D40 0x009F50A0 0x009F5D70 |
| engine/CInputManager.h | FABLE_RETAIL_CINPUTMANAGER_KEYBOARDQUEUE | declares IsKeyboardEventInQueue | 0x009F50A0 |
| engine/CSmallVector.h | FABLE_RETAIL_CSMALLVECTOR_CARRAY | writes GetAsCArray, GetByteSize and GetZeroSizeArray (protected) inline | 0x008707A0 |
| engine/CThingComponentSet.h | FABLE_RETAIL_CTHINGCOMPONENTSET_ADD | declares Add(const CCharString&, bool) | 0x00870750 |
| engine/CThingComponentSet.h | FABLE_RETAIL_CTHINGCOMPONENTSET_TRANSFERBINARYIN | declares TransferBinaryIn | 0x008707A0 |
| engine/NCameraModes_CProjectileWeaponParams.h | FABLE_RETAIL_MATH_TRIG_TWO_PI | an existing switch of engine/GFSin.h and engine/GFCos.h; GFTan in this header takes 2 pi by its name too under it | 0x0087AA10 0x0087AFF0 |
| engine/NCameraModes_CProjectileWeaponParams.h | FABLE_RETAIL_PROJECTILE_ROOT_METHODS_ONLY | leaves only the function objects CTanMethod and CCotMethod in the header, so that it stands alone | 0x0087AA10 0x0087AFF0 |

**The name of 0x007646C0.** `std::__copy` over CCountedPointer<NShape::CShape> stands in no PDB. It is the STLport function, and the landed caller 0x00764D10 (call at 0x00764D2A) binds this name to 0x007646C0 at HEAD. A name of the STL needs no line in descriptive_names.tsv.

**Classes of the row alone.** 35 rows hold no class of their own any more; 0x007E35F0 and 0x009F5D70 keep one each, 0x008185B0 its function object and 0x0099CC80 its string classes; the classes come from the shared headers or from the file of the parent row.

**The empty text.** 0x009959F0, 0x00995A20, 0x00995A80, 0x009AD580 and 0x009ECC70 return `&NullChar`, the protected static member of CCharString at 0x0129AAF4 (Ego_d.pdb `?NullChar@CCharString@@1DB`), where they had a text of their own.

**2 pi.** 0x008185B0, 0x0087AA10 and 0x0087AFF0 use the shared definition of `TWO_PI` 0x0124F2B8 in engine/GFTwoPi_Flee.h; a `const` of the row alone had a name of its own.

**Tests.** 41 of the 46 rows have a test that runs the function of the row in the gate; without the object of the row none of them links. The other five are in MODEL_TESTS.tsv: two hold a copy of the function, three run the function only with /OPT:NOREF. Each test but the two copies was run again with one error at a time in the text of the row or of a header it uses: 476 errors, all 476 found. Three errors that change nothing in the result were taken out (two in 0x007F9FF0, one in 0x00816410). The test of 0x008185B0 does not see one more error: without the upper bound in the last loop it still passes; the tests of 0x0087AA10 and 0x0087AFF0, instances of the same text, do see it. The old test of 0x00816410 held a copy that was wrong at the centre of the cylinder; the function gives the point of the circle at half a turn there.

**Comments.** Head comments that named a helper, a wrong class or a wrong length say what the PDBs and Fable.exe say now.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x008124A0, 0x00812550, 0x008FE983.
- Slot names against the homes: all 9 slots of the 4 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??0?$_Vector_base@MV?$allocator@M@std@@@std@@QAE@IABV?$allocator@M@1@@Z` (home 0x00450E3A) in 0x008185B0, 0x0087AA10, 0x0087AFF0
  - `??0?$vector@MV?$allocator@M@std@@@std@@QAE@ABV01@@Z` (home 0x00477428) in 0x008185B0, 0x0087AA10, 0x0087AFF0
  - `??$IS_THING_DEAD@V?$CIntelligentPointer@$$CBVCThingCreatureBase@@@@@@YI_NABV?$CIntelligentPointer@$$CBVCThingCreatureBase@@@@@Z` (home 0x00910BE0) in 0x00910D50, 0x00910DA0, 0x00910DF0
  - `??1?$list@VCPendingWrite@CFileInstaller@@V?$allocator@VCPendingWrite@CFileInstaller@@@std@@@std@@QAE@XZ` (home 0x009C6730) in 0x009C4F20, 0x009C71A0
  - `??1?$list@PAVCActiveRead@CFileInstaller@@V?$allocator@PAVCActiveRead@CFileInstaller@@@std@@@std@@QAE@XZ` (home 0x009C67D0) in 0x009C4F20, 0x009C71A0

## 3. Open work

- Three landed rows outside the kit call a function of the kit by a helper name, as at HEAD; the kit does not change them. 0x009C7580 and 0x009C7760 call 0x009C71A0 as `clear` of the classes `list_T_009c7580` and `list_T_009c7760`; 0x009E7C70 calls 0x009E73F0 as `CArray<SSymbolPair>::_M_range_insert`.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 46.
- Behaviour tests (`logs/kit_tests.log`): 46 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 46 rows pass, 0 stop.
- Call targets (step 4c): C_NR3P3_1: 383 references, 0 BAD, 0 BAD VALUE, 6 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out. The 6 are one name, as at HEAD: 0x009E73F0 calls 0x009E6270 as `__uninitialized_copy` with a plain first pointer type, its home has the const one.
- Row data (step 4d): C_NR3P3_1: 46 rows read, 86 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 46 row objects, 0 clashes; 27 new self names, 8 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 4; NONAME lines 4. None of the 4 is a new difference (see on top). Two, the constructor of CDefString in 0x0086BB60 and 0x00870750, are counted because this check still reads the old table line with 0x009D5060; both equal the constructor at 0x005DF530. The other two are the old copy of 0x00910DF0 in 0x00910D50 and 0x00910DA0; they are counted because the check reads each row against its own object at HEAD. The NONAME lines are as at HEAD: in 0x009C4F20 and 0x009C71A0 the destructor of CActiveFile calls `~_List_base` where the homes 0x009C67D0 and 0x009C6730 have the name `~list`; the bytes are equal.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NR3P3_1 renamed homes 30 call sites 70 groups to look at 5. Two are 0x0087AA10 and 0x0087AFF0, which 0x00879680 names with another number of the unnamed namespace, as at HEAD. In the other three the call stands behind the end of the landed row, in code without a row: 0x007648FC (to 0x007646C0), 0x005FA5D5 (to 0x009959F0), 0x009C7F8A 0x009C7F95 0x009C7FA0 (to 0x00995A80).
- Local classes (`local_models.py`): 43 sources, 2 new models, OK.
- Access letters against the PDBs (`access.py`): 557 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 5 homes, 0x007646C0, 0x0077F270, 0x0083AF60, 0x008702D0, 0x00870480, go from strong to pick-any: 3 template functions and members of class templates (0x007646C0, 0x0077F270, 0x00870480), 2 with the reason in HOME_CHANGE.tsv (0x0083AF60, 0x008702D0).
- Full gate, all steps, on this stage: GATES_PASS on 89bda62472 (`logs/land_check.log`).

## Landing

- Queue subject: land: 46 rows call and are called by their PDB names: CThingComponentSet and its CSmallVector, CFileInstaller, CInputManager, three functions of CQuestManager, the CIntelligentPointer constructors and the empty text CCharString::NullChar (46 rows)
- Body: Work of the combined order (names and wrong copies). Helper names and classes of a row alone give way to the class and function names of the PDBs, on the shared headers where one exists. CTCSkeletalMorph::ClearSkeletalMorphs 0x00786580, CTCAtmosPlayer::SetPos 0x007E35F0, CHitParameters::GetPHitMaterialDef 0x0083AF60, CVectorMap::Insert 0x0077F270, CThingComponentSet::CEntry with its CSmallVector and CFileInstaller::CBufferChunk have their names. Three functions of quest_manager.cpp stand in one file again, so RemoveAvailableQuestCardType 0x004B02F0 has one definition. The constructor of CDefString from a text is inline, as in Fable.exe. The empty text of a CCharString is its own static member. No function changes its bytes.
