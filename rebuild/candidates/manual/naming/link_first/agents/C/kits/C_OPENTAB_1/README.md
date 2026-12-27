# C_OPENTAB_1: 35 class tables come from the shared headers

Account C link-first kit, 55 rows: 52 edited and three that join without a change (0x00437070 includes the file of 0x004354C0, 0x00433D19 that of 0x00433693, 0x00690E10 that of 0x00690E30). The build got the three on its --model list: their own text and name stay, but the file behind them changes, so leafeq.py proves them with the unchanged name. Part one of two; the rows that wait are under "Open work".

## What was wrong

- The rows declared their classes in the file, 192 class definitions in all (counted in the sources of HEAD, nested ones included). Most of them had only the slots that the row needed, so the class table in the object was shorter than the one in Fable.exe, or had wrong functions in its slots. A linker that takes such a table gives the class a wrong table.
- Ten rows had a name that is not the function's: see "Names".

## What changes

- **Shared classes.** No row declares a class of its own any more, except the scaffolding pair `TwoFiles` in 0x005177E0. All 35 class tables in the objects have the length of Fable.exe and the right function in every slot, the pure slots included (tabchk.py; the list is under "Tables").
- **Three headers are new:**

| header | what it holds |
|---|---|
| engine/CDisplayEngineInit.h | the parameters of the CDisplayEngine constructor, 0x24 bytes; members, order and access from the class records of Ego_r.pdb and FableWin.pdb |
| engine/CScriptGameResourceObjectMovie.h | what a script holds while its movie sequence runs, 0x18 bytes; base from the RTTI of Fable.exe, members and access from both PDBs |
| engine/CCombatAction_GenericBreakOffDrain.h | the reaction to a drain spell that is broken off; the class has no members of its own |

  engine/_quarantine/CCombatAction_GenericBreakOffDrain.h stays where it is. 0x00690E30 was the only row that included it, and it includes the new header now; the old file has no user after this kit and can go.
- **These headers get opt-ins,** all off by default:

| header | opt-in | what it adds |
|---|---|---|
| engine/C3DPositionInterpolator.h | FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_CTOR_INLINE | the body of the constructor of two positions (home 0x006AF570), which 0x006E0500 expands |
| engine/CCombatAction_GenericResponseToDecapitation.h | ..._CTOR | the constructor 0x0066A560 |
| engine/CDisplayEngine.h | FABLE_RETAIL_CDISPLAYENGINE_VTABLE | base, constructor, destructor, the protected virtual functions InitEngine and UninitEngine; camera, letter box, screen fade and view manager under their types |
| engine/CGameCameraBase.h | FABLE_RETAIL_CGAMECAMERABASE_DTOR | the destructor 0x006FD9F0 |
| engine/CGameScriptInterface.h | FABLE_RETAIL_CGAMESCRIPTINTERFACE_ENDMOVIE | `InternalEndMovieSequence` 0x0089B210, declared, and `GetCurrentPlayer` with its body |
| engine/CReactionFrequencyTraits.h and the headers of its three derived classes | FABLE_RETAIL_CREACTIONFREQUENCYTRAITS_CREATEFROMTYPE | static `CreateFromType` 0x006FF930, declared, and the three constructors without arguments, with their bodies |
| engine/CStartupDefinitionManager.h | FABLE_RETAIL_CSTARTUPDEFINITIONMANAGER_VTABLE | the constructor 0x00433693 and slot 2, `InitAndCompile` 0x0043368B |
| engine/CTCPhotojournalCapture.h | FABLE_RETAIL_CTCPHOTOJOURNALCAPTURE_VTABLE | constructor, destructor, the virtual functions, `TakeQuickScreenshot` 0x0055D180 |
| engine/CTCRegionDisplay.h | FABLE_RETAIL_CTCREGIONDISPLAY_VTABLE | constructor, destructor, the virtual functions, the members |
| engine/CThingManager.h | FABLE_RETAIL_CTHINGMANAGER_DELETEALLTHINGS | `DeleteAllThings` 0x0051FBA0, declared |

- **CreateFromType and the three constructors.** Both PDBs have `CreateFromType` as a public static member of CReactionFrequencyTraits (`SIPAV1@`). 0x006FF930 is its row and is in this kit; the base header only declares it. Its one caller is 0x006778A0, call at 0x0067792A. The three constructors without arguments are public and written in both PDBs, one in each derived class. Fable.exe has none of them as a function of its own; 0x006FF930 expands all three:

| class | access | class table stored | at |
|---|---|---|---|
| CReactionFrequencyTraits_LinearTime | public | 0x01264B64 | 0x006FF989 |
| CReactionFrequencyTraits_PeriodicFrequency | public | 0x01264B7C | 0x006FF96C |
| CReactionFrequencyTraits_ControlledCount | public | 0x01264B94 | 0x006FF949 |

- **CGameScriptInterface.** Both members are public in the class records of Ego_r.pdb and FableWin.pdb. `GetCurrentPlayer` has a function symbol in FableWin.pdb and Ego_d.pdb only; it is inline in the release build and expanded in 0x006E7550. `InternalEndMovieSequence` 0x0089B210 is a landed row.
- **`TakeQuickScreenshot` 0x0055D180** is a landed row too. Fable.exe calls it at 0x0055D4C0, 0x0055D4E4 (in 0x0055D4D0, this kit), 0x0055D510 and 0x006880AE.
- **One file for a class.** A constructor, destructor and deleting destructor that belong together stand in one file, and the other rows are thin:

| file | thin rows |
|---|---|
| 0x0055D520 constructor and destructor of CTCPhotojournalCapture | 0x0055D590 0x0055DE40 |
| 0x006398B0 the same of CTCRegionDisplay | 0x00639900 0x0063A230 |
| 0x006FD8C0 the same of CGameCameraBase | 0x006FD9F0 0x006FE780, and 0x006971A0 of its base class |
| 0x006DDAE0 constructor of CTCTrophy | 0x006DFB40 |
| 0x006E7550 destructor of CScriptGameResourceObjectMovie | 0x006E7C90 |
| 0x00687A30 constructor of CInputProcessGameBase | 0x00687DF0 |
| 0x0040A740 CUserProfileManager::Save | 0x00405D30 |
| 0x00687730 CMessageEventManager::AddMessage | 0x00687310 |
| 0x006EC4F0 CCombatManager::FillCombatSequenceList, a landed row, not in this kit | 0x006F1750 0x006F1770 |

- **Three functions become pick-any** (HOME_CHANGE.tsv). Another row has a copy of them, and all three were strong at HEAD:

| function | why |
|---|---|
| 0x00405D30 `CMemoryFile::IsOpen` | It is written in the class: Ego_r.pdb and FableWin.pdb list it in user_profile_manager.obj, not in lib_memory_file.obj, where `Read` and `Write` are. 0x0040A740 has it inline: 0x0040A787 reads the byte +0x1C of the file and there is no call. The body stands in engine/CMemoryFile.h already, under FABLE_RETAIL_PROFILE_SAVE_PASS33. |
| 0x005177E0 `CMemoryFile::CMemoryFile()` | It is written in the class: engine/CMemoryFile.h has the body, and 0x004FE2A0, 0x00500230, 0x009A8170 and 0x009CF3A0 hold a copy of it at HEAD. FableWin.pdb lists `??0CMemoryFile@@QAE@XZ` in world_map.obj, and the two other constructors in lib_memory_file.obj (ghidra_out/fablewin_obj_functions.tsv). 0x005177E0 stands among the template copies of world_map. Nothing in Fable.exe calls it. The switch FABLE_RETAIL_MEMFILE_DEFAULT_PASS33, which only declares this constructor, has no user: no row source and no other header defines it. |
| 0x00687310 copy constructor of CMessageEvent | The compiler makes it, by the class records of both PDBs. 0x00687730 calls it at 0x006878CE. |

  Fable.exe has six calls to the constructor: 0x006874A5, 0x006876E7, 0x006878CE, 0x00687949, 0x00687979 and 0x006879BE. Two of them stand in functions that have a row. 0x00687540 only calls it: its object has no copy, and the kit changes neither that row nor a header that it includes. 0x00687730 has the pick-any copy, 189 bytes, equal to Fable.exe; at HEAD it only called it. The other four stand in functions without a source (0x006874A0, 0x00687930, 0x00687960, 0x006879A0).

- **0x00485D30**, the constructor of a vector of n primitive handles, is in the kit because it calls 0x0043F6C0. Its object held a size-optimised copy of that function, which differs from Fable.exe. The row stands on the shared containers now and only declares 0x0043F6C0.
- **Scaffolding for the handle's copies.** 0x0043F6C0, 0x004400C0, 0x00440180 and 0x004413C0 each get a function `UseHandle`, which builds and destroys one CEnginePrimitiveHandle, as 0x0041BE50 has it at HEAD. It is never called and is marked as scaffolding, not retail. With it the copies of `CEnginePrimitiveHandle::Clear` 0x0041BE70 and of the deleting destructor in these four objects equal Fable.exe; without it they differ, and the packer leaves the four rows out. The helper functions of 0x004455D0, 0x00447AB0, 0x0048D390 and 0x00677520, which make the compiler write a class table, are scaffolding too; their comments say what they are for, but not yet the words "scaffolding, not retail". The next kit that edits these rows adds them.
- **Deleting destructors of abstract classes.** 0x004455D0, 0x004FA550, 0x0052E360 and 0x00677520 belong to classes with pure slots, and nothing in Fable.exe makes an object of them. The compiler writes such a class table only where a derived class is constructed or destroyed. Each file has a small helper in an anonymous namespace that does so; it is marked "Fidelity: scaffolding, not retail" and does not stand in Fable.exe.

## Names

- **Ten names change:**

| address | before | now |
|---|---|---|
| 0x0043368B | `CStartupDefinitionManager_Methods::InitAndCompile`, public, not virtual | the member of CStartupDefinitionManager, virtual (slot 2) |
| 0x004354A0 | `CDisplayEngine_Methods::UninitEngine`, public, not virtual | the member of CDisplayEngine, protected, virtual (slot 2) |
| 0x00440180 | `UninitializedFillN_CEnginePrimitiveHandle_00440180` | `std::uninitialized_fill_n<CEnginePrimitiveHandle*, unsigned int, CEnginePrimitiveHandle>` |
| 0x004413C0 | `vector<CEnginePrimitiveHandle>::_M_insert_overflow` without the allocator, public | with the allocator, protected, as STLport has it |
| 0x00442350 | `vector<CEnginePrimitiveHandle>::_M_fill_insert` without the allocator | with the allocator, as its caller 0x00443F90 has it |
| 0x00447AB0 | deleting destructor of CInputTypeBase, a second one besides 0x004455D0 | that of CInputTypeMouseButtonEvent: its only reference is slot 0 of the table 0x012318C8, whose RTTI names this class |
| 0x0052E360 | `CUIInterface` | `NUISystem::CUIInterface` (RTTI and PDBs) |
| 0x0055D4D0 | `GlobalUpdate(long)`, not virtual | `GlobalUpdate(bool)`, virtual (slot 26) |
| 0x00687DF0 | a free function | the deleting destructor of CInputProcessGameBase |
| 0x006F1750 | a free function | the deleting destructor of CCombatSequenceGeneric |

- **Search.** Every name was searched in the raw bytes of the three PDB files. 43 of the 52 edited rows stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Four stand in FableWin.pdb and Ego_d.pdb: 0x00485D30, 0x005177E0, 0x00690DB0 and 0x006F1770. The other five are instances of STLport templates (0x0043F6C0, 0x004400C0, 0x00440180, 0x00442350, 0x004413C0); the PDB builds use another STL. 0x00440180, 0x00442350 and 0x004413C0 get a line in DESCRIPTIVE.tsv, because their spelling changes; the names are those of STLport 4.6 for the element that the code copies. The head of each row names the files that have its name.
- **Calls by a wrong name.** 0x004354C0 called two functions by made-up names; they are `CTBaseSingleton<CEngineManager>::Get` 0x00436FB0 and `CEngineManager::RemoveEngine` 0x006404B0. 0x005177E0 called the base constructor by the name of 0x0099A2F0's stand-in.
- **`g_NextMessageID` 0x0137EDB8** in 0x00687730 is a descriptive name, as at HEAD. No PDB has a name for this counter.

## Tables

The class tables in the objects of the edited rows. "Slots" is the length in Fable.exe and in the object. The table goes with the class name through its RTTI.

| table | class | slots | rows |
|---|---|---|---|
| 0x0122E0FC | CMemoryFile | 16 | 0x00405D30 0x0040A740 0x005177E0 |
| 0x0122ECCC | CAFile | 16 | 0x005177E0 |
| 0x0122F598 | CEnginePrimitiveHandle | 1 | 0x0043F6C0 0x004400C0 0x00440180 0x00442350 0x004413C0 0x00485D30 |
| 0x0123117C | CStartupDefinitionManager | 3 | 0x00433693 |
| 0x01231574 | CDisplayEngine | 3 | 0x00434E10 0x004354C0 |
| 0x01231710 | CBaseClass | 1 | 0x0043F6C0 0x004400C0 0x00440180 0x00442350 0x004413C0 |
| 0x01231784 | CInputTypeBase | 8 | 0x004455D0 0x00447AB0 |
| 0x012318A4 | CInputTypeKeyboardKeyEvent | 8 | 0x004455D0 |
| 0x012318C8 | CInputTypeMouseButtonEvent | 8 | 0x00447AB0 |
| 0x01238050 | CInputProcessJumpingAndRolling | 9 | 0x0048D390 |
| 0x01238C6C | CIntelligentPointer<CThing> | 1 | 0x00687310 0x00687730 |
| 0x0123981C | C3DPositionInterpolator | 1 | 0x006E0500 |
| 0x01244284 | CIDrawWorldMap | 12 | 0x004FA550 |
| 0x01245C44 | CThingManager | 4 | 0x00523440 |
| 0x01246044 | NUISystem::CUIInterface | 3 | 0x0052E360 |
| 0x0124C4B4 | CTCPhotojournalCapture | 29 | 0x0055D520 0x0055D590 0x0055DE40 |
| 0x0125A0EC | CTCRegionDisplay | 28 | 0x006398B0 0x00639900 0x0063A230 |
| 0x0125AD94 | CCombatAction_GenericResponseToDecapitation | 81 | 0x0066A560 |
| 0x0125B6D0 | CReactionMatch | 5 | 0x00677520 0x00677540 0x006775B0 |
| 0x0125B6E8 | CReactionMatch_SecondaryAxisMRShifted | 5 | 0x00677520 0x00677540 |
| 0x0125B700 | CReactionMatch_SecondaryAxisCentredMRShifted | 5 | 0x006775B0 |
| 0x0125BE8C | CMessageEvent | 2 | 0x00687310 0x00687730 |
| 0x0125BE98 | CInputProcessGameBase | 9 | 0x00687A30 0x00687DF0 |
| 0x0125BF6C | CCombatAction_GenericBreakOffDrain | 81 | 0x00690DB0 0x00690E30 |
| 0x0125C1F4 | CAIGameCameraBase | 25 | 0x006971A0 0x006FD8C0 0x006FD9F0 0x006FE780 |
| 0x0125FC54 | CTCTrophy | 28 | 0x006DDAE0 0x006DFB40 |
| 0x0126008C | CScriptGameResourceObjectBase | 2 | 0x006E7550 0x006E7630 0x006E7C90 |
| 0x01260EF4 | CScriptGameResourceObjectMovieBase | 2 | 0x006E7630 |
| 0x01260F00 | CScriptGameResourceObjectMovie | 2 | 0x006E7550 0x006E7630 0x006E7C90 |
| 0x01261D74 | CCombatSequenceGeneric | 20 | 0x006F1750 0x006F1770 |
| 0x01264A8C | CGameCameraBase | 25 | 0x006971A0 0x006FD8C0 0x006FD9F0 0x006FE780 |
| 0x01264B4C | CReactionFrequencyTraits | 5 | 0x006FED30 0x006FF930 |
| 0x01264B64 | CReactionFrequencyTraits_LinearTime | 5 | 0x006FF930 |
| 0x01264B7C | CReactionFrequencyTraits_PeriodicFrequency | 5 | 0x006FED30 0x006FF930 |
| 0x01264B94 | CReactionFrequencyTraits_ControlledCount | 5 | 0x006FF930 |

## Tests

- All tests are as at HEAD. Some of them supply a function of the row themselves (0x004354A0 for one) and so check a model, not the row's code.

## Proof

- **Bytes.** All 55 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 51 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 6 homes, 0x00405D30, 0x00440180, 0x005177E0, 0x00687310, 0x00687DF0, 0x006F1750, go from strong to pick-any. 2 of them are deleting destructors (0x00687DF0 0x006F1750), which VC7.1 always makes pick-any. One is a function template (0x00440180): the language rule makes it pick-any. 3 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x00405D30 0x005177E0 0x00687310). No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 55 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** 2367 landed rows outside the kit include one of the 13 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Call targets (step 4c).** 233 references to landed or bound functions, 0 to a wrong address or value. CB2's calltgt.py on the 55 built objects: 259 functions compared, 0 new differences.
- **Things (ROWDATA).** 55 rows read, 4 things compared, 0 differ.
- **Local models.** local_models.py: 52 sources, 1 new class, OK: `TwoFiles` in 0x005177E0, a pair of CMemoryFile in the scaffolding that makes VC7.1 write the constructor. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 11 addresses that got a name: 9 end as agree_pdb, 2 end as agree_descriptive.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): no name with another PDB signature.

**LEFT.tsv.** One line: 0x00415E50, which is not in the stage (see "Open work"). The build proved all 55 rows of the kit.

**Not checked.** The game was not run.

## Open work

- C_OPENTAB_2 takes the containers around the table 0x01230BA0 (0x004304A0 0x00472C2A 0x004EDFDC 0x00632FF0), 0x0046644C, CPlayer (0x0044BC10 0x00488020) and 0x006B2A70. 0x004F9DF8, 0x0067CC50 and the class CEnvironment (0x006B4900 0x006B7360) come later.
- **0x00415E50**, the constructor of CNetworkServer, is not in the kit and stays as at HEAD, with its local class. Its section has alignment 16 at HEAD and in Fable.exe's layout (the address is a multiple of 16). With the shared class table the deleting destructor comes into the unit, and no form was found that gives both functions the right bytes and the constructor alignment 16. Forms tried: `#pragma optimize("s", on)` around the class only (the deleting destructor keeps the speed form); from the class to the end of the file (the constructor's alignment becomes 1); the same with the speed setting back on at the end of the file (alignment 1 too).
- 0x006E0500 leaves an unused copy of the constructor 0x006AF570 in its object, as at HEAD. The copy equals 0x006AF570, which stays strong. Cures tried: the constructor only declared (0x006E0500 then calls it where Fable.exe has it inline) and FABLE_FORCEINLINE on it (the copy stays).
- 0x005ED940 calls 0x004413C0 by the name of a local class, `CEnginePrimitiveHandleVector::InsertOverflow`, as at HEAD.

**Gate.** The full gate passed on FullDecomp-C 73874b6dbc; stage sha 2b93de34837c93d7942914edd85b10fc063d3f91.

## Landing

- Queue subject: land: 35 class tables come from the shared headers, 55 rows
- Body: 55 rows. 192 local class definitions are gone. The class tables of the display engine, the game camera, the photo journal, the region display, the reaction traits, two combat actions and others equal Fable.exe slot for slot, and ten functions have their right names.
