# C_NTEXT_8: 117 functions of the engine, its lists and its player classes use retail's names

Account C kit (second builder machine). 117 changed rows, 28 shared headers (none new), no new row. Built with `respell_batch.py prep / build` at a1661731a1, gated at 3716148568.

**On top: what needs reading**

- **Account A: line 264 of `rebuild/oracles/nohome_copies.tsv` has to go with this landing** (`??_GCTCTavernGame@@UAEPAXI@Z`, `addr:005eda30`). 0x005EDA30 has its home now, so the line has no use any more.
- **0x004936EC turns from strong to pick-any and is a thin row of 0x004940AC.** It is the assignment operator of `CSubtitleRenderer::CEmbeddedHighlight`; its 45 bytes copy the members `Text`, `CharIndex`, `Offset` and `Split`. The class records of Ego_r.pdb and FableWin.pdb mark it as compiler-generated. The one call stands in `std::__copy` of this class, 0x00493A5A, which `vector::erase` 0x004940AC uses. Account A has put it on the list of `home_change.py`; its line stands in `HOME_CHANGE.tsv`.
- **Four rows of the order's 107 stay as they are at HEAD.** Copies of the same functions in rows of other kits would be other code under the same name, and gate step 6b stops there. 0x005BB4E6 waits for the cures of 0x005B76D1 and 0x005B8743 (C_NCURE_18); until then it calls 0x005BA146 by its old name, `__uninitialized_copy` of `SValue04`, and more than that name would have to change there, because its own name holds the same made-up type, 0x0052BD10 and its caller 0x0052C630 for that of 0x005248B0 (C_WCURE_4), 0x005EDE7F for 0x005F1B10 (C_NCURE_6).
- **0x00581D2A has no helper class any more.** The list of fade times is read with the checked index of the shared STLport header, under a switch that exists already (`FABLE_RETAIL_STLP_VECTOR_INDEX_START`).
- **Tests: 9 rows keep a landed test that does not link the row's object** (`MODEL_TESTS.tsv`). In eight of them only symbol names differ from HEAD's object; the ninth is 0x0051CDF0, see below. The tests compile and pass; they are open work, not evidence. The other 108 rows have new tests that link their own object.
- **Three rows of other kits are in here for the same reason, with the prepared texts of those kits:** 0x0049FFD0 of C_NCURE_2 (its copy of 0x004AC2C0 is equal now), 0x004940AC of C_WSCRIPT_1 (its copy of 0x004936EC) and 0x0058301A of C_WCURE_4 (its copies of 0x005939EE and 0x005931B5). In 0x0058301A the list iterator also gets its second template argument, so that the calls have the names of their homes. The later kit drops the row.
- **0x0051CDF0 joins for one name.** The row grades the 8-byte adjustor of the deleting destructor of `CWorldMap`; the rest of its file is an older text of the constructor 0x005066E0. That text called 0x00515AD0 as the constructor of `CArray<CMapInfo>`; it calls the constructor of `vector<CMapInfo>` now, as 0x005066E0 does, so the address has one name. Nothing else changes in it: its local classes, its three bodies of STLport tree constructors that 0x005066E0 has too, and its landed test (a model that does not link the row) stay. A thin row of 0x005066E0 can replace the text later.
- **New mode and inline controls.** 0x005d92d0 has `#pragma optimize("s", on)` at the end of the file: the copies of the `CDefPointer` functions 0x004D69BC and 0x004D998F have 24 bytes with it, as Fable.exe has them, and 27 without. The row's own function stays in the mode of the command line, so its section keeps the alignment 16 of HEAD.
- `stlport/fable_containers.h` gets one `FABLE_FORCEINLINE` (forceinline, header fable_containers) behind a switch that is off by default, for `copy_backward` in 0x00594946; the reason stands in the table of section 1.
- **Old debt: two unused copies outside the kit differ from a home that gets its real name here.** 0x004DB4D7 and 0x007F3FB0 hold the destructor of `CCountedPointer<NBBBMaths::CLinearSpline>` with 53 bytes; the home 0x004D76B8 has the 44 bytes of Fable.exe. Both copies are the same at HEAD, nothing in their objects calls them, and `DIFFCOPY_OK.txt` lists exactly these two. Copy and home did the same in 16 cases (`logs/dtor_behaviour.txt`). The list goes when the two rows are cured.
- **Account A: four lines that the builder tool predicts are not in `EXPECTED_MOVES.tsv`:** 0x0059AC9F, 0x00655516, 0x0066124B and 0x00661287, `agree_descriptive` to `agree_std`. They keep their descriptive line, and the tracker measures no move for them. All 111 moves that it measures are listed.
- **Five calls have the right name while the home outside this kit still has a stand-in name:** 0x0051CDF0 to 0x0051D1E0 (`??_E` against `??_G` of the same destructor), 0x00580B2F to 0x0057FEB1 (`_M_lower_bound`), 0x00594946 and 0x00594C77 to 0x005928A8 (`CContextSensitivePriorityCompare::operator()`), 0x00932990 to 0x00661600 (`CTCPerceiveThing::IsThingPerceived`). The homes follow in their own kits.
- **Two catalog names outside the kit.** 0x0048C740 and 0x004A88F0 are `IS_THING_ALIVE<..>` in the PDBs and keep no other name after this kit; `ORACLE_EDITS.tsv` replaces their stand-in names.
- **0x0049D550 and 0x0049D6B0 join as hosts.** They are the overloads with three arguments of the two path functions. 0x0049DDD0 and 0x0049DEC0 expand them, so both stand in one unit now, on the shared headers, and 0x0049DDD0 and 0x0049DEC0 are thin rows.
- **Seven more rows join,** because a caller and its home must have the same name: 0x0056E5CA (see below), 0x005C14C4 (`NInventory::CPerItemData`), 0x00661287, 0x0066124B and 0x006611F7 (the iterator of `set<long>` has the traits argument that STLport gives it), 0x004C46C0 and 0x00496FD0. 0x004C46C0, `reserve` of `vector<CMeshInfo>`, calls the copy function 0x004C2AD0; it loses the switch that made it pass const pointers, so the function has one name for all its callers. **0x00496FD0 also stands in C_NTEXT_1;** the text here is that of C_NTEXT_1 with one more PDB name in it (`GetAsCharArray`); the later of the two kits has to drop it.
- **No row of the kit but 0x0051CDF0 defines a class any more that a shared header has.** HEAD's texts have 190 such classes of `engine/` in 71 rows and 144 parts of STLport in 36 rows. Where a header lacked a declaration, it has one now behind a switch that is off by default; section 1 lists them. One class without a header stays although a shared type stands near: `CNetErrorString` in 0x008F8CC0, with the measured length in section 3.
- **Bodies of STLport templates come from the shared headers, once each.** With the switch that gives the body (all start with `FABLE_RETAIL_STLP_`): `list::push_back` in 0x005939EE, 0x00593F00, 0x00593F1F and 0x005D86B2 without a switch; `__make_heap` in 0x00594706 and 0x00624880, `HEAP` with `MAKE_HEAP_BODY`; `__linear_insert` in 0x009B58B0 and 0x00594946, `SORT_INTERNALS`; `__copy_ptrs` in 0x0057F62D, 0x00592D22, 0x005C13F9 and 0x00D34FD0, `COPY_PTRS_FALSE_NOINLINE`; `uninitialized_fill_n` and `__uninitialized_fill_n` in 0x00478EBC, `UNINITIALIZED_FILL_N_NOINLINE` and `UNINIT_FILL_N_FORCEINLINE`, and in 0x005066E0, `PASS22_FLARE_ABI`; `_Construct` in 0x00478EBC, 0x004C2AD0 and 0x005066E0 without a switch. The helpers that took the address of `push_back` are gone. No source of the kit has a `noinline` or `auto_inline` of its own; the two that stood there (0x004940AC, 0x00594946) were not needed.
- **0x005F9E36 is `CVectorMap<long, EHeroAbility>::Insert`,** the name in FableWin.pdb and Ego_d.pdb; HEAD called it `Add` on a made-up class. The body is the one of `engine/CVectorMap.h`.
- **0x0057FED6 is `_M_upper_bound` of `map<void*, float>`,** no longer of `map<unsigned long, long>`: 0x00580B2F calls it for that map, and `reloc_bindings.tsv` has the name from 0x0078CD80. Home and callers have one name now. No PDB has it.
- **0x00625A20, the destructor of `CTCQuickAccessMenu`, joins too.** Its thin row 0x00628610 took over three copies from it, the same bytes as in the object of 0x00625A20 at HEAD, that nothing calls and that differ from their homes, `_List_base::clear` of `CList*` (0x004855A3), `vector::erase` (0x00485AA7) and `vector::clear` (0x00485D25) of `CComponent*`. The row takes `CTCQuickAccessMenu`, `NUISystem::CManager`, `NUISystem::CList`, `NUISystem::CComponent` and the STLport containers from the shared headers in place of its own copies, and `#pragma optimize("s", on)` stands at the end of the file, where the compiler writes the copies. Now both objects have the bytes of Fable.exe in all three. `FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW` makes `__copy_trivial` 0x00405BA0 `__fastcall`, as its landed row has it; the destructor still expands it.
- **Five other rows are thin rows now** (`OPTION_S.tsv`): the four deleting destructors 0x0044C030, 0x005EDA30, 0x005FA461 and 0x00628610 include the row whose object already holds them (0x0044A140, 0x005EC8A0, 0x005F3CFE, 0x00625A20; so each object also holds the function of its host, and step 6b finds no clash there), and 0x0056E5CA includes 0x0056ECCB. There Fable.exe calls `IncrementStatIndicator` at 0x0056ECD9 and does not load `this` again after it; the compiler does so only when it sees the body in the same file.
- **Two rows run along without an edit,** 0x0043E420 and 0x0051D1E0: they include a source of this kit.
- **27 rows turn from strong to pick-any.** 21 of them are STLport templates or members of STLport class templates, 0x005F9E36 is a member of `CVectorMap`, four are deleting destructors; the compiler makes both only as pick-any and `home_change.py` asks for no line for them. The last is 0x004936EC. List in section 2.
- **Three own names stay as at HEAD although they are not in `std`:** `__make_heap` 0x00497350, `__linear_insert` 0x00497500 and `__partial_sort` 0x00497620. Their callers 0x004975E0 and 0x00497740 are outside this kit. The names that they call are right.
- **33 new names stand in no PDB,** by a raw search of the three files for the exact symbols (`logs/pdbraw.tsv`). All are instances of STLport 4.6 templates; each has its line in `descriptive_names.tsv`.
- **Clean portable C++.** No assembler, no `volatile`. No compiler flag changes; 0x005931B5 had `/Os` in the prepared text and has `#pragma optimize("s", on)` instead.
- **Used copies that differ from their home:** 0 new. No new copy that nothing calls differs from its function in Fable.exe (`logs/nuc.log`). In 0x005066E0 the checker compares the constructor of `CArray<CMapInfo>` with 0x00515AD0, because `reloc_bindings.tsv` gives it that address; HEAD's text of this row bound it so. 0x00515AD0 is the constructor of `vector<CMapInfo>`. Fable.exe has one body with the 19 bytes of the copy and a call to 0x00515AD0: 0x0051A1B0. It has no row, and nothing in Fable.exe calls it. The constructor of `vector<CPlayerPositionInfo>` 0x00515720 in the same object is equal to its home now, 105 bytes; HEAD's object has it with 114. The object of 0x0051CDF0 gets the same 19-byte constructor of `CArray<CMapInfo>` as a new copy that nothing calls, and keeps the 114 bytes of HEAD in the other. 0x0051D1E0, a thin row of 0x005066E0, has the new copy too, and its other copy is equal now.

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

**Headers.** 28 shared headers change, and nothing changes for a reader that sets none of the new switches. The first six, as accepted: `CPlayer.h`, `CPlayerManager.h`, `CFrameRateSmoother.h`, `CDisplayEngine.h` and `NUISystem_CKeyRedefiner.h` one declaration each, `CUserProfileManager.h` six getters with the members they read. The names `IsVibrationEnabled`, `IsUsingHeadPhones`, `IsShowingBuddyNames`, `GetResolution` and `GetRefreshRate` stand in FableWin.pdb and Ego_d.pdb; `GetEffectsDetail` stands in all three PDBs. The other switches of that header have only padding where these members are, so none of them can carry the getters.

The others, so that a row can use the shared class (all switches start with `FABLE_RETAIL_`; the declared names stand in all three PDBs unless noted):

| Header | Switch | What it gives | Row |
|---|---|---|---|
| `NPlayerGui_CDrawHealth.h`, `NPlayerGui_CDrawStamina.h`, `NPlayerGui_CDrawQuickAccessIcons.h`, `NPlayerGui_CDrawMeleeActionButtonEffects.h` | `NPLAYERGUI_CLEAREFFECTS_DECL` | `ClearEffects`, declared only | 0x00438230 |
| `CPlayerGui.h`, `CSubtitleRenderer.h` | `CPLAYERGUI_PREPAREFORLOAD_DECL`, `CSUBTITLERENDERER_PREPAREFORLOAD_DECL` | `PrepareForLoad` | 0x00438460 |
| `CDrawMiniMap.h` | `NPLAYERGUI_CDRAWMINIMAP_SETASACTIVE_DECL` | `SetAsActive` | 0x00438460, 0x00643E2E, 0x0064401C |
| `CSoundThemeDef.h` | `CSOUNDTHEMEDEF_ALLOC_DECL` | constructor, `Alloc` and three overrides | 0x0045C5AB |
| `CTCLightningOrb.h` | `CTCLIGHTNINGORB_IMPLICIT_DTOR` | the destructor is left to the compiler | 0x004DCEDD |
| `CWorldMap.h` | `CWORLDMAP_PLAYERPOSITION_CTOR` | the constructor of `CPlayerPositionInfo` (FableWin.pdb, Ego_d.pdb) | 0x005066E0 |
| `CThingMapManager.h` | `CTHINGMAPMANAGER_CTOR_DTOR` | constructor and destructor; the text of C_NTEXT_1, word for word | 0x005066E0 |
| `NUISystem_CClickable.h` | `CHOVERABLE_ISANYALREADYHOVERED_DECL` | `GIsAnyAlreadyHovered` | 0x0055BB40, 0x0055BF10 |
| `CTCInventoryExperience.h` | `CTCINVENTORYEXPERIENCE_STATINDICATOR_DECL` | `IncrementStatIndicator`, `DecrementStatIndicator` | 0x0056EC8C, 0x0056ECCB |
| `CSystemRegistry.h` | `CSYSTEMREGISTRY_GETSTRING_DECL` | `GetString` and the two key names | 0x00594FDB |
| `NInventory_CTCInventoryBase.h` | `CTCINVENTORYBASE_PERITEMDATA_COPY_DECL` | the copy constructor of `CPerItemData` | 0x005BEC40, 0x005C14C4 |
| `CTCTavernGame.h` | `CTCTAVERNGAME_VECTORS`, `CTCTAVERNGAME_CLEARBOX_DECL` | the vectors with their types (the text of C_NCURE_6, word for word) and `ClearBox` | 0x005EC5C0 |
| `CPlayer.h` | `CPLAYER_INITMODES_DECL` | `InitModes` | 0x00636E50 |
| `CTCVillage.h` | `CTCVILLAGE_ONSERIALISE_DECL` | `OnSerialise` | 0x0065CE9B |
| `LSocket.h` | `LSOCKET_LISTEN_DECL` | `Listen` | 0x008F8CC0 |
| `CEngineWorldMap.h` | `CENGINEWORLDMAP_FRAMESTART` | `FrameStart`, `AutoBuildWorldMapGrid` and the members at +0x1A5 and +0x1B4 in place of padding | 0x00B424D0 |
| `CFireHeartPatternDef.h` | `CFIREHEARTPATTERNDEF_IMPLICIT_ASSIGN` | the assignment is left to the compiler | 0x00D34FD0 |
| `stlport/fable_deque.h` | `STLP_DEQUE_RESIZE_DECL` | `deque::resize` | 0x00A0E0A0 |
| `stlport/fable_containers.h` | `STLP_INPUT_TAG_CTOR` | the empty constructor of `input_iterator_tag`, as the other tags have it | 0x0066124B |
| `stlport/fable_containers.h` | `STLP_SORT_COPY_BACKWARD_FORCEINLINE` | `copy_backward` of the sort functions is expanded; with a plain `inline` 0x00594946 has 90 bytes, not 95 | 0x00594946 |

engine/CTCVillage.h stands on the text that C_NCURE_8 (32d9fa8267) and C_NMIX_17 (febc90b5e7) landed after this kit was built: exactly the five lines of `CTCVILLAGE_ONSERIALISE_DECL` are added to it. No source of this kit turns a switch of those two kits on, and no landed row turns this one on.

Six static asserts in `CSystemRegistry.h`, `CTCLightningOrb.h` and `NPlayerGui_CDrawStamina.h` get the line number of HEAD as their own (`FABLE_STATIC_ASSERT_AT`), so that the names in the objects of the readers do not move. No reader outside the kit gets another text. All 36,949 rows that reach one of the 28 headers were preprocessed, source and test, with the header texts of HEAD and of the kit (`logs/readers.txt`): 80 rows differ in the raw text. 79 of them differ only in the folder of the tree in a `__FILE__` text; the last, 0x0051D1E0, includes the source of 0x005066E0 and runs along.

## 2. Evidence

- All 117 rows are equal to Fable.exe.
- Checks before the gate, with the kit applied at a1661731a1: pre-check PASS; step 4: 122 of 122 rows; step 4c: 559 references, 0 BAD, 5 calls whose name is not that of the home (listed at the top); step 4d: 119 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 119 rows, 0 not PASS. Deliberate errors, one at a time in a copy of the row's object, so that its test has to fail: a displacement, a small constant or a condition of the row's own function is changed.
  - 96 rows, up to six places each (`logs/ctl.log`, `logs/ctl_again.log`): 360 of 380 are caught. 0x00625A20 and its thin row 0x00628610, up to twelve places each (`logs/ctl7.log`): 13 of 13.
  - The 41 rows with own tests that took shared classes on 29 December, again (`logs/ctl11.log`): 172 of 190. 0x0057FED6 once more with a better test, up to twelve places (`logs/ctl13.log`): 7 of 7.
  - 13 rows with a new or changed test: each store of the function that has no relocated field is replaced by NOPs once, and the numbers of `test` and `and` are changed (`logs/ctl12.log`): 68 of 80. These tests fill the stack with 0x5A directly before the call.
  - The five rows with the shared `push_back` and `__make_heap`, again (`logs/ctl14.log`): 12 of 12.
  - 0x005D92D0 with its new text, up to twelve places (`logs/ctl15.log`): 8 of 8.
  - Rows without a place to change only pass their arguments on; the tests check these.
- Class tables, gate step 6: 118 OK, 1 BETTER. 0x004DCEDD emits no class table any more, as its bytes in Fable.exe store none; the landed constructor 0x004DB4D7 emits both that HEAD's object had, `CTCLightningOrb` and `CIntelligentPointer<CThing>`, all slots right (`VT_GONE.tsv`). In 0x0050F380, 0x0065D7D6 and 0x00730360 slot 0 of `CIntelligentPointer<CThingBuilding>` had a wrong name at HEAD; it is the deleting destructor 0x0050F3A0 now.
- Strong to pick-any: 0x0044C030, 0x00478EBC, 0x004936EC, 0x00496FD0, 0x0051D2D0, 0x005659D0, 0x00579044, 0x005790E7, 0x0057F62D, 0x00592AD3, 0x00592D22, 0x005931B5, 0x005939EE, 0x00593F00, 0x00593F1F, 0x005949A5, 0x005BA146, 0x005C13F9, 0x005EDA30, 0x005F9E36, 0x005FA461, 0x00623F80, 0x00624800, 0x00624880, 0x00624FC0, 0x00628610, 0x009B58B0.
- Spellings that were measured: 0x00557940 needs two `if` lines (24 bytes; one `return` with `&&` gives 28). 0x005EC5C0 releases the handles through the typed member `BoxHandles` (`begin`, `end`, `clear`) without a cast; the assignment of the handle has to be expanded there, and `__copy` 0x00440260 stays a function, equal to its home. In 0x008F8CC0 the third error text is a `std::string` with its constructor out of line, the two others are not.

## 3. Not checked, and open work

- Classes of the rows' own that no shared header has: `CCaseInsensitiveStringCompare` in 0x00496FD0, 0x00497350, 0x00497500 and 0x00497620, `CIsStateSwapping` in 0x00547380, a new local helper, and this one:

| Row | Class that stays | Why |
|---|---|---|
| 0x008F8CC0 | `CNetErrorString` | `std::string` in its place at the first two sites: 347 bytes instead of 468 |

- The deliberate errors that no test catches: of the first run 0 of 380. Four change the rounding of a quotient in a way that needs a difference below zero or beyond any list (0x004C46C0, 0x0052B5E0, 0x00624800, 0x00624FC0), one adds a byte to a count that is rounded down (0x00624FC0). Four change the size that is asked from the allocator, which the tests do not look at (0x004C46C0, 0x005066E0, 0x0055BF10, 0x00592AD3). Three change an argument that the called copy function does not read (0x004940AC, 0x00579044, 0x00594946). One only loses a block of memory at the end (0x0065CE9B). One is a class table pointer that the next store replaces (0x005066E0). In 0x008F8CC0 two change an error text that nobody reads and one the unused last bytes of the address. In 0x00B424D0 three stand in an empty loop. Of the later runs: in 0x00A0E0A0 five displacements and ten stores of zeros, because `_M_initialize_map`, whose body is in the same object, writes all ten words again before anything reads them; in 0x005EC5C0 each of the two stores that clear the same pointer, because the other one still does it; in 0x00D34FD0 the rounding of a quotient that is never negative; the others are places of the first list.
- The local classes of 0x0051CDF0 (`C2DBoxI`, `CCharString`, `CWorldMap`, `CRegion`, the STLport containers and others), as at HEAD.
- LATER_ROWS: 0x004DB4D7 and 0x007F3FB0. The destructor of `CCountedPointer<NBBBMaths::CLinearSpline>` in size mode has the 44 bytes in both, but `optimize("s", on)` at the end of the file changes a used copy too: 0x007F4780 in 0x007F3FB0, 0x004A9710 in 0x004DB4D7. An explicit specialization of the destructor alone, as in `stlport/fable_cuistate_map_size.h`, is the next try.
- The order of functions in a linked image.

## Used copies that call a name without a home (`usedcopies.py`)

None after this kit. The checker reads the homes at HEAD and names one: the copy of `list<CEditBox*>::push_back` in 0x0058301A calls `list<CEditBox*>::insert` 0x005931B5. That home is a row of this kit and gets this name here.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 2 copies. Each stands in the object at HEAD with the same bytes; what it does differently was not run. Nothing in the objects refers to them.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??0?$vector@VCPlayerPositionInfo@CWorldMap@@V?$allocator@VCPlayerPositionInfo@CWorldMap@@@std@@@std@@QAE@I@Z` | 0x00515720 | 1: 0x0051CDF0 | none |
| `?allocate@?$allocator@PAPAVCComponent@NUISystem@@@std@@QAEPAPAPAVCComponent@NUISystem@@IPBX@Z` | 0x0059A9E0 | 1: 0x0059AC9F | none |

## Landing
- Queue subject: `land: 117 functions of the engine, its lists and its player classes use retail's names (C_NTEXT_8)`
- Body: `The functions stood under stand-in names or under a wrong class. They take the names of the PDBs or of the STLport templates that they are. 117 rows and 28 headers change; the headers only gain switches that are off by default. No function changes a byte.`
