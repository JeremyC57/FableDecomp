# C_NTEXT_8: 103 functions of the engine, its lists and its player classes have retail's names

Account C kit (second builder machine). 116 changed rows, 6 shared headers (HDRNEW new), no new row. Built with `respell_batch.py prep / build` at BASESHA, gated at GATEDSHA.

**On top: what needs reading**

- **Account A: line 264 of `rebuild/oracles/nohome_copies.tsv` has to go with this landing** (`??_GCTCTavernGame@@UAEPAXI@Z`, `addr:005eda30`). 0x005EDA30 has its home now, so the line has no use any more.
- **0x004936EC turns from strong to pick-any and is a thin row of 0x004940AC.** It is the assignment operator of `CSubtitleRenderer::CEmbeddedHighlight`; its 45 bytes copy the members `Text`, `CharIndex`, `Offset` and `Split`. The class records of Ego_r.pdb and FableWin.pdb mark it as compiler-generated. The one call stands in `std::__copy` of this class, 0x00493A5A, which `vector::erase` 0x004940AC uses. Account A has put it on the list of `home_change.py`; its line stands in `HOME_CHANGE.tsv`.
- **Four rows of the order's 107 stay as they are at HEAD.** Copies of the same functions in rows of other kits would be other code under the same name, and gate step 6b stops there. 0x005BB4E6 waits for the cures of 0x005B76D1 and 0x005B8743 (C_NCURE_18), 0x0052BD10 and its caller 0x0052C630 for that of 0x005248B0 (C_WCURE_4), 0x005EDE7F for 0x005F1B10 (C_NCURE_6).
- **0x00581D2A has no helper class any more.** The list of fade times is read with the checked index of the shared STLport header, under a switch that exists already (`FABLE_RETAIL_STLP_VECTOR_INDEX_START`).
- **Tests: 19 rows keep a landed test that does not link the row's object** (`MODEL_TESTS.tsv`). In these rows only symbol names differ from HEAD's object. The tests compile and pass; they are open work, not evidence. The other 97 rows have new tests that link their own object.
- **Three rows of other kits are in here for the same reason, with the prepared texts of those kits:** 0x0049FFD0 of C_NCURE_2 (its copy of 0x004AC2C0 is equal now), 0x004940AC of C_WSCRIPT_1 (its copy of 0x004936EC) and 0x0058301A of C_WCURE_4 (its copies of 0x005939EE and 0x005931B5). In 0x0058301A the list iterator also gets its second template argument, so that the calls have the names of their homes. The later kit drops the row.
- **0x0049D550 and 0x0049D6B0 join as hosts.** They are the overloads with three arguments of the two path functions. 0x0049DDD0 and 0x0049DEC0 expand them, so both stand in one unit now, on the shared headers, and 0x0049DDD0 and 0x0049DEC0 are thin rows.
- **Seven more rows join,** because a caller and its home must have the same name: 0x0056E5CA (see below), 0x005C14C4 (`NInventory::CPerItemData`), 0x00661287, 0x0066124B and 0x006611F7 (the iterator of `set<long>` has the traits argument that STLport gives it), 0x004C46C0 and 0x00496FD0. 0x004C46C0, `reserve` of `vector<CMeshInfo>`, calls the copy function 0x004C2AD0; it loses the switch that made it pass const pointers, so the function has one name for all its callers. **0x00496FD0 also stands in C_NTEXT_1;** the text here is that of C_NTEXT_1 with one more PDB name in it (`GetAsCharArray`); the later of the two kits has to drop it.
- **24 rows still define parts of STLport themselves,** 113 classes that the shared `stlport/` headers have; 14 of them came with this kit. Open work, listed in section 3.
- **0x00625A20, the destructor of `CTCQuickAccessMenu`, joins too.** Its thin row 0x00628610 took over three copies from it, the same bytes as in the object of 0x00625A20 at HEAD, that nothing calls and that differ from their homes, `_List_base::clear` of `CList*` (0x004855A3), `vector::erase` (0x00485AA7) and `vector::clear` (0x00485D25) of `CComponent*`. The row takes `CTCQuickAccessMenu`, `NUISystem::CManager`, `NUISystem::CList`, `NUISystem::CComponent` and the STLport containers from the shared headers in place of its own copies, and `#pragma optimize("s", on)` stands at the end of the file, where the compiler writes the copies. Now both objects have the bytes of Fable.exe in all three. `FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW` makes `__copy_trivial` 0x00405BA0 `__fastcall`, as its landed row has it; the destructor still expands it.
- **Five other rows are thin rows now** (`OPTION_S.tsv`): the four deleting destructors 0x0044C030, 0x005EDA30, 0x005FA461 and 0x00628610 include the row whose object already holds them (0x0044A140, 0x005EC8A0, 0x005F3CFE, 0x00625A20; so each object also holds the function of its host, and step 6b finds no clash there), and 0x0056E5CA includes 0x0056ECCB. There Fable.exe calls `IncrementStatIndicator` at 0x0056ECD9 and does not load `this` again after it; the compiler does so only when it sees the body in the same file.
- **Two rows run along without an edit,** 0x0043E420 and 0x0051D1E0: they include a source of this kit.
- **26 rows turn from strong to pick-any.** 21 of them are STLport templates or members of STLport class templates, four are deleting destructors; the compiler makes both only as pick-any and `home_change.py` asks for no line for them. The last is 0x004936EC. List in section 2.
- **Three own names stay as at HEAD although they are not in `std`:** `__make_heap` 0x00497350, `__linear_insert` 0x00497500 and `__partial_sort` 0x00497620. Their callers 0x004975E0 and 0x00497740 are outside this kit. The names that they call are right.
- **0x005F9E36 keeps the made-up class `CVectorMap_005f9e36`.** `CVectorMap` of `engine/CVectorMap.h` has no `Add`.
- **33 new names stand in no PDB,** by a raw search of the three files for the exact symbols (`logs/pdbraw.tsv`). All are instances of STLport 4.6 templates; each has its line in `descriptive_names.tsv`.
- **Clean portable C++.** No assembler, no `volatile`. No compiler flag changes; 0x005931B5 had `/Os` in the prepared text and has `#pragma optimize("s", on)` instead.
- **Used copies that differ from their home:** 0 new. No new copy that nothing calls differs from its function in Fable.exe (`logs/nuc.log`). In 0x005066E0 the checker compares the constructor of `CArray<CMapInfo>` with 0x00515AD0, because `reloc_bindings.tsv` gives it that address; HEAD's text of this row bound it so. 0x00515AD0 is the constructor of `vector<CMapInfo>`. Fable.exe has one body with the 19 bytes of the copy and a call to 0x00515AD0: 0x0051A1B0. It has no row, and nothing in Fable.exe calls it. The constructor of `vector<CPlayerPositionInfo>` (0x00515720, 114 bytes) in the same object is as at HEAD.

## 1. What changes, and why

**Problem.** The functions stood under stand-in names: `CForwarder_00579044`, `ListWrapper_005939ee`, `SQuestPersistRecord10`, `fn_00548630`, or a wrong class. A link would not have joined callers and functions.

**Change.** Every function has the name of the PDBs, or the name of the STLport template that it is. Wrong classes that end here, among others:

| Row | Old name | Name now |
|---|---|---|
| 0x00434AD0 | `CPlayerGui_ForceOpen` | `CDisplayEngine::PrepareForLoad` |
| 0x00445B90 | `CTCShotDefinitionBase_CanBeHitByMeleeStrike` | `CGamePlayerInterface::IsToggleSpells` |
| 0x00449B40 | `CSpellContainerList::AddChild` | `CPlayerManager::RemovePlayerCharacter` |
| 0x0049B990 | `DrawGetSeaLevel` | `CFrameRateSmoother::GetSmoothedTime` |
| 0x005486B0, 0x005486D0 | `CEditControlCentre_PeekConnectedToTrackNode` | `CUserProfileManager::GetResolution`, `GetRefreshRate` |
| 0x00557940 | `CTCKraken_HaveAllTentaclesBeenHit` | `NUISystem::CKeyRedefiner::IsUndefined` |
| 0x005949A5 | `operator delete` | `std::make_heap` |
| 0x006359C0 | `CPlayer_Methods::InitModeClickPastText` | `CPlayer::InitModeYesNoQuestion` |

No function changes a byte.

**Headers.** Each of the six gets one switch that is off by default: `CPlayer.h`, `CPlayerManager.h`, `CFrameRateSmoother.h`, `CDisplayEngine.h` and `NUISystem_CKeyRedefiner.h` one declaration each, `CUserProfileManager.h` six getters with the members they read. The names `IsVibrationEnabled`, `IsUsingHeadPhones`, `IsShowingBuddyNames`, `GetResolution` and `GetRefreshRate` stand in FableWin.pdb and Ego_d.pdb; `GetEffectsDetail` stands in all three PDBs. The other switches of that header have only padding where these members are, so none of them can carry the getters. No reader outside the kit gets another text: 3,618 rows were preprocessed with both header texts; only in 0x004FB310 the path in `__FILE__` differs, because the tree under test stood in another folder.

## 2. Evidence

- All 116 rows are equal to Fable.exe.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Behaviour tests, `logs/kit_tests.log`: TESTLINE. Deliberate errors in 96 of the 97 rows with their own tests, up to six places a row (`logs/ctl.log`, `logs/ctl_again.log`): 360 of 380 are caught. In 0x00625A20 and its thin row 0x00628610, up to twelve places each with a better test (`logs/ctl7.log`): 13 of 13. Eight rows have no place to change: they only pass their arguments on, and the tests check these.
- Class tables, gate step 6: STEP6. In 0x0050F380, 0x0065D7D6 and 0x00730360 slot 0 of `CIntelligentPointer<CThingBuilding>` had a wrong name at HEAD; it is the deleting destructor 0x0050F3A0 now.
- Strong to pick-any: 0x0044C030, 0x00478EBC, 0x004936EC, 0x00496FD0, 0x0051D2D0, 0x005659D0, 0x00579044, 0x005790E7, 0x0057F62D, 0x00592AD3, 0x00592D22, 0x005931B5, 0x005939EE, 0x00593F00, 0x00593F1F, 0x005949A5, 0x005BA146, 0x005C13F9, 0x005EDA30, 0x005FA461, 0x00623F80, 0x00624800, 0x00624880, 0x00624FC0, 0x00628610, 0x009B58B0.
- Spellings that were measured: 0x00557940 needs two `if` lines (24 bytes; one `return` with `&&` gives 28). In 0x008F8CC0 the third error text is a `std::string` with its constructor out of line, the two others are not.

## 3. Not checked, and open work

- HEAD's texts of these rows hold 190 local classes in 71 rows that a shared header has too. 33 are left, in 21 rows. The table gives the reason for each: the header does not declare what the row needs, under any switch, or a trial with the header and its switches changed the bytes or a copy of another function. No header was extended for this. These numbers count only the classes of `engine/`.
- **113 local classes in 24 rows are parts of STLport that the shared `stlport/` headers define too;** 99 of them stand in HEAD's text of the same row, 14 in ten rows came with this kit (HEAD has 144 in 36 rows; `logs/ld.log`): 0x0043F310, 0x00478EBC, 0x004940AC, 0x004C2AD0, 0x004EDCC2, 0x005066E0, 0x0057F62D, 0x0057FED6, 0x00580B2F, 0x00592D22, 0x0059AC9F, 0x0059AEF9, 0x005C13F9, 0x005D86B2, 0x00655516, 0x00655C55, 0x0065CE9B, 0x006611F7, 0x0066124B, 0x00661287, 0x009B58B0, 0x00A0E0A0, 0x00A0E310, 0x00D34FD0.
- LATER_ROWS: the 24 rows of the line before this one take the shared `stlport/` headers after the work on names.

| Row | Class that stays | Why |
|---|---|---|
| 0x00438230 | `CDrawHealth` | the header has `ClearEffects` only with a body, which the compiler expands: 134 bytes instead of 133 |
| 0x00438230 | `CDrawStamina`, `CDrawQuickAccessIcons`, `CDrawMeleeActionButtonEffects` | the headers declare no `ClearEffects` |
| 0x00438460 | `CPlayerGui`, `CSubtitleRenderer` | the headers declare no `PrepareForLoad` |
| 0x00438460 | `CDrawMiniMap` | the header declares no `SetAsActive` |
| 0x0045C5AB | `CSoundThemeDef` | the header declares no `Alloc`, the row's own function |
| 0x004940AC | `CSubtitleRenderer` | the header brings the shared STLport headers: 52 bytes instead of 55 |
| 0x004940AC | `CEmbeddedHighlight` | a member class of `CSubtitleRenderer`, see there |
| 0x004DCEDD | `CTCLightningOrb` | the header declares the destructor, so it sets the class table again: 62 bytes instead of 56 |
| 0x005066E0 | `CThingMapManager` | the header declares no constructor |
| 0x005066E0 | `CArray`, `CRegion`, `CWorldMap` | equal bytes, but the call of 0x00515AD0 takes the name of the constructor of `CArray`, and copies of 0x0043019F, 0x00430022, 0x00430345, 0x00515720, 0x004302CD, 0x0043020A and 0x0043027A differ from their homes |
| 0x005066E0 | `CPlayerPositionInfo` | a member class of `CWorldMap`, see there |
| 0x0055BB40 | `CHoverable` | `engine/NUISystem_CClickable.h` declares no `GIsAnyAlreadyHovered`, the row's own function; the class stands on the shared base now |
| 0x0055BF10 | `CHoverable` | the same: `GIsAnyAlreadyHovered` is called here |
| 0x0056EC8C | `CTCInventoryExperience` | the header declares no `DecrementStatIndicator`; the class stands on the shared base now |
| 0x0056ECCB | `CTCInventoryExperience` | the header declares no `IncrementStatIndicator`; the class stands on the shared base now |
| 0x00594FDB | `CSystemRegistry` | the header declares neither `GetString` nor the two key names |
| 0x005BEC40 | `CPerItemData` | the header leaves the copy constructor to the compiler, so the object holds a second body of the strong 0x005C14C4 and step 6b stops |
| 0x005C14C4 | `CPerItemData` | the header leaves the copy constructor, the row's own function, to the compiler |
| 0x00636E50 | `CPlayer` | the header declares no `InitModes`, the row's own function; the members come from the header |
| 0x00643E2E | `CDrawMiniMap` | the header declares no `SetAsActive`, the row's own function; the class stands on the shared base now |
| 0x0064401C | `CDrawMiniMap` | the same: `SetAsActive` is called here |
| 0x0065CE9B | `CTCVillage` | the header declares no `OnSerialise`, the row's own function |
| 0x008F8CC0 | `LSocket` | the header declares no `Listen`, the row's own function |
| 0x008F8CC0 | `sockaddr_in`, `LAddress` | they stand in `engine/LSocket.h` too, see `LSocket` |
| 0x00A0E0A0 | `CJoystickPositionTracker` | the `deque` of `stlport/fable_deque.h` has no `resize` |
| 0x00B424D0 | `CEngineWorldMap` | the header declares no `FrameStart`, the row's own function |
| 0x00D34FD0 | `CFireHeartPatternDef` | the header declares `operator=`, so it is called and not expanded: 67 bytes instead of 74 |

- The deliberate errors that no test catches: 20 of 380. Four change the rounding of a quotient in a way that needs a difference below zero or beyond any list (0x004C46C0, 0x0052B5E0, 0x00624800, 0x00624FC0), one adds a byte to a count that is rounded down (0x00624FC0). Four change the size that is asked from the allocator, which the tests do not look at (0x004C46C0, 0x005066E0, 0x0055BF10, 0x00592AD3). Three change an argument that the called copy function does not read (0x004940AC, 0x00579044, 0x00594946). One only loses a block of memory at the end (0x0065CE9B). One is a class table pointer that the next store replaces (0x005066E0). In 0x008F8CC0 two change an error text that nobody reads and one the unused last bytes of the address. In 0x00B424D0 three stand in an empty loop.
- `CIsStateSwapping` in 0x00547380 is a new local helper; no header has it.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

NONAMELINE

## Copies that differ from their landed function at HEAD already

NEQOLD

## Landing
- Queue subject: `land: 103 functions of the engine, its lists and its player classes have retail's names (C_NTEXT_8)`
- Body: `The functions stood under stand-in names or under a wrong class. They take the names of the PDBs or of the STLport templates that they are. 116 rows and 6 headers change; the headers only gain switches that are off by default. No function changes a byte.`
