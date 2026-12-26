# C_WORLDTAB_1: CWorld and its interface CIDrawWorld write their whole class tables, 6 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

6 rows. 2 functions take another name; the others keep theirs and only call by better names. Shared headers: 5 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_WORLDTAB_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0049E220 | `void CWorld_Methods::LoadWorldFromFile(CAFile *, long)` | `void CWorld::LoadWorldFromFile(CAFile &, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004AE8D0 | `void * CWorld::ScalarDeletingDestructor(unsigned int)` | `void * CWorld::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004ABD90 | `void std::__destroy_aux<CTestQuest *>(CTestQuest *, CTestQuest *, std::__false_type const &)` | 0x004A6AB0 |
| 0x004AC270 | `void std::_List_base<CAtmosCopyInfo>::clear(void)` | 0x004A6AB0 |

**Not a plain rename.** The class table of `CWorld` (0x012390F0) has 14 slots in Fable.exe and that of its base `CIDrawWorld` (0x01238B78) has four; the objects of these rows wrote one, or four with other functions. A call through a missing slot would read the bytes behind the table. The kit has 6 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01238B78 | `CIDrawWorld` | 4 | 1, 4 | 0, 1, 3 | 4 | 0 | 0x0049C920 0x004A67D0 0x004A6AB0 0x004AE8A0 0x004AE8D0 |
| 0x012390DC | `CWorld (for CIDrawWorld)` | 4 | 1, 4 | 1, 3 | 4 | 0 | 0x0049C920 0x004A67D0 0x004A6AB0 0x004AE8A0 0x004AE8D0 |
| 0x012390F0 | `CWorld (for CBaseClassNonCopyable)` | 14 | 1 | 0 | 14 | 0 | 0x0049C920 0x004A67D0 0x004A6AB0 0x004AE8A0 0x004AE8D0 |

**Renamed homes.** 2 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x0049E220 | `?LoadWorldFromFile@CWorld_Methods@@QAEXPAVCAFile@@J@Z` | `?LoadWorldFromFile@CWorld@@UAEXAAVCAFile@@J@Z` |
| 0x004AE8D0 | `?ScalarDeletingDestructor@CWorld@@QAEPAXI@Z` | `??_GCWorld@@UAEPAXI@Z` |

**Deleting destructors.** 1 home of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x004AE8D0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0049C920 | CIDrawWorld | none |
| 0x0049E220 | CAFile CWorldMap CWorldVtbl CWorld_Methods | none |
| 0x004A67D0 | CAtmosCopyInfo CAtmosCopyList CBaseClassNonCopyable CCharString CIDrawWorld CPackedVector CPtrVector CWideString CWorld CWorldInit SAtmosNode scoped_ptr | none |
| 0x004A6AB0 | C3DAnimationManager CAIGameCameraBase CAllocator CAtmosCopyInfo CAtmosCopyList CAtmosCopyNode CAtmosProcess CBaseClassNonCopyable CBulletTimeManager CCPPointerInfo CCharString CCharStringArray CCombatManager CCountedPointer CEnginePrimitiveHandle CEnvironment CFactionManager CFactionVectorMap CGameScriptInterface CGameTimeManager CIDrawWorld CManager CMeshBankManager CMeshDataBank CMessageEventManager CMusicManager CNavigatorManager COpinionReactionManager CScopedPtr CScriptConversationManager CScriptInfoManager CSystemManager CTestQuest CTestQuestVector CThingManager CThingSearchTools CVector CWideString CWorld CWorldMap | none |
| 0x004AE8A0 | C3DAnimationManager CAIGameCameraBase CAllocator CAtmosCopyInfo CAtmosCopyList CAtmosCopyNode CAtmosProcess CBaseClassNonCopyable CBulletTimeManager CCPPointerInfo CCharString CCharStringArray CCombatManager CCountedPointer CEnginePrimitiveHandle CEnvironment CFactionManager CFactionVectorMap CGameScriptInterface CGameTimeManager CIDrawWorld CManager CMeshBankManager CMeshDataBank CMessageEventManager CMusicManager CNavigatorManager COpinionReactionManager CScopedPtr CScriptConversationManager CScriptInfoManager CSystemManager CTestQuest CTestQuestVector CThingManager CThingSearchTools CVector CWideString CWorld CWorldMap | none |
| 0x004AE8D0 | CWorld | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| boost/scoped_ptr.h | FABLE_RETAIL_SCOPED_PTR_CHECKED_DELETE_FASTCALL_BODY | `boost::checked_delete` with its body and the calling convention of FableWin.pdb | 0x004A6AB0 |
| engine/CIDrawWorld.h | FABLE_RETAIL_CIDRAWWORLD_INLINE_DTOR | the written, empty destructor in the class | 0x004A67D0 0x004A6AB0 |
| engine/CMeshBankManager.h | FABLE_RETAIL_CMESHBANKMANAGER_FLUSHUNUSEDBANKS | `FlushUnusedBanks` 0x00A09E70 (all three PDBs) | 0x004A6AB0 |
| engine/CMeshBankManager.h | FABLE_RETAIL_CMESHBANKMANAGER_MESHDATABANK_POINTER_DTOR_SIZE_BODY | the destructor for `CMeshDataBank` in the form of its own row, `jmp ReleaseData` (0x00429BF9) | 0x004A67D0 0x004A6AB0 |
| engine/CSystemManager.h | FABLE_RETAIL_CSYSTEMMANAGER_GETMESHBANKMANAGER | `GetMeshBankManager`, in the class | 0x004A6AB0 |
| engine/CWorld.h | FABLE_RETAIL_CWORLD_ATMOSBANKLIST | `AtmosBanksWaitingToCopy` as `std::list<CAtmosCopyInfo>` (Ego_r.pdb), same offset and size | 0x004A67D0 0x004A6AB0 |

**The rows change from local classes to the shared headers (not a plain rename).** 0x004A67D0 and 0x004A6AB0 wrote stand-ins for `CWorld`, `CWorldInit`, `CIDrawWorld`, `CBaseClassNonCopyable`, the managers that `CWorld` owns, `CScopedPtr`, `CCountedPointer`, the containers and the strings. All of them had shared headers already; six small declarations are new, each behind a switch.

**Order of `CIDrawWorld`'s slots.** engine/CWorld.h has a declaration of its own of `CIDrawWorld` with slots 1 and 2 exchanged, engine/CIDrawWorld.h has the order of Fable.exe (0x012390DC: 0x004AE890, 0x0049E350, 0x0049E1A0) and of Ego_r.pdb. The rows include engine/CIDrawWorld.h first, whose guard switches the other one off.

**`~CIDrawWorld`** is marked written in both PDBs (as a member; the decorated name `??1CIDrawWorld@@UAE@XZ` stands in one PDB name set only) and is expanded in `~CWorld` and in its own deleting destructor 0x0049C920, so it stands empty in the class.

**0x0049E220 `LoadWorldFromFile`** is slot 2 of `CWorld`'s table. Its landed name was that of a made-up class with a file pointer; both PDBs have `(CAFile&, long)`. The calls through the file and the world map take the names of the shared classes: `GetPosition`, `LoadFromFile`, `SetPosition`, `PostLoadInit`.

**The three deleting destructors** 0x0049C920, 0x004AE8D0 and the thunk 0x004AE8A0 are thin rows of `~CWorld`, whose object writes both class tables. 0x004AE8A0 held a copy of the destructor's old text.

**`PMainMeshBank.Reset(0)`** in `~CWorld`: Fable.exe stores the info word before the data word (0x004A6B14, 0x004A6B17). `ReleaseData` alone stores them the other way round (home 0x0042918C); `Reset` (0x0042FC86) stores the data last.

**`boost::checked_delete`** is a function template that 12 members of `CWorld` use. Fable.exe has three of them as functions, 0x004ADD30 (`CGameTimeManager`), 0x004AE080 (`CBulletTimeManager`) and 0x004AE810 (`CScriptConversationManager`), and `~CWorld` calls them with the pointer in ecx. The object of `~CWorld` holds pick-any copies, as the compiler makes them for a template; no strong home stands beside one of them (step 6b: 0 clashes), and every used copy equals its home. boost/scoped_ptr.h keeps its text for every file that does not set the switch.

**engine/CSystemManager.h** is also changed by C_OTHTAB_1, another switch at another place. This kit comes first; C_OTHTAB_1 is built on the head that has it.

**Tests.** No test changes. The test of every row was run with the new text and passes.

**Comments.** The rows have new head comments; notes on the local classes are gone.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0049C920, 0x004A67D0, 0x004A6AB0, 0x004AE8A0.
- Slot names against the homes: all 110 slots of the 3 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 6 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

- engine/CWorld.h keeps its own declaration of `CIDrawWorld` with slots 1 and 2 exchanged for the rows that do not include engine/CIDrawWorld.h; none of them writes the class table. It goes when those rows are read.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 6.
- Behaviour tests (`logs/kit_tests.log`): 6 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 6 rows pass, 0 stop.
- Call targets (step 4c): C_WORLDTAB_1: 55 references, 0 BAD, 0 BAD VALUE, 1 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_WORLDTAB_1: 6 rows read, 3 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 6 row objects, 0 clashes; 2 new self names, 1 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_WORLDTAB_1 renamed homes 2 call sites 1 groups to look at 0
- Local classes (`local_models.py`): 6 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 273 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- The whole pre-check was run again on FullDecomp-C at fa74980ed6 and passed. The objects of all 6 rows, compiled at 3d7912e755 (the same sources and headers), equal those of the build.
- Header text (`hdreq.py`): 4,113 landed rows can reach the five headers, 0 of them change.
- The rows built are the rows claimed: 6.
- **Selection change (step 7d).** 1 home, 0x004AE8D0, goes from strong to pick-any: 1 deleting destructor.
- Full gate, all steps, on this stage: GATES_PASS on d5351ad5c3 (`logs/land_check.log`).

## Landing

- Queue subject: land: CWorld and its interface CIDrawWorld write their whole class tables, 6 rows
- Body: The constructor and the destructor of CWorld had local copies of the class and of some thirty others, so their objects wrote class tables of one slot where Fable.exe has 14 and 4. The rows use the shared headers now, and every slot has the name of the PDBs.
