# C_NR407_4: seven functions around CIntelligentPointer under the names of their own classes, two more on the shared headers, 9 rows

Account C link-first kit, from the combined order (names and wrong copies), lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **The own names of seven rows are new against the prepared texts**, which called their classes "not proven":
  - In two PDBs (public symbols of FableWin.pdb and Ego_d.pdb; the notes in DESCRIPTIVE.tsv name only FableWin.pdb, because the repository's Ego_d list leaves out names that FableWin.pdb has): 0x0043E0A0 `~CMiniMapDisplay::CMarkerInfo`, 0x006A2900 (deleting destructor of `CScreenEffectPriorityStack::CThingGraphicArgPasser`), 0x00748370 (of `std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus>`), 0x006DD6C0 `~CCreatureAction_ShowToSheatheTrophy` (the row of 0x006DD690 holds the proof).
  - In no PDB, because the compiler makes them, best evidence by place: 0x0043F700 (`CMarkerInfo`), 0x004CB450 (`std::pair<CIntelligentPointer<CThing>, CTCBase*>`), 0x006E44E0 (`NSpeechGainManager::CActiveDialogueInfo`). FableWin.pdb has the destructor of each of these classes, in the object in whose tail the function stands. They have lines in DESCRIPTIVE.tsv. For 0x004CB450 the signature check names one rival, `std::pair<CIntelligentPointer<CThing>, long>`: FableWin.pdb has its deleting destructor in tc_register.obj (symbol 6702) and nothing of that class in thing.obj, and 0x004CB450 stands between functions of thing.obj.
- **0x0043E0A0 is not `~CIntelligentPointer<CThing>`**, as the order had it. That name belongs to one of the two 5-byte jumps 0x00437180 / 0x00437190 (global_console.obj), which have no rows. The closest rival is `~CIntelligentPointer<const CThing>`, symbol 889 of the same object (player_gui.obj) and the same five bytes. `~CMarkerInfo`, symbol 893, is the better name: the two functions behind 0x0043E0A0 destroy a wide string at +24h and at +10h, as symbols 894 and 895 do; symbols 890 to 892 behind the rival are destructors of list nodes and do not fit. Nothing in Fable.exe refers to 0x0043E0A0 (the same four bytes at 0x0055D46C are the middle of a call), so the name rests on its place.
- **Three rows outside this kit have a wrong or a made-up name by the same evidence** and are not touched: 0x0043F720 is the deleting destructor of `CEnginePrimitive2DText`, 0x0043F750 that of `NPlayerGui::CStatBar::CChangeText`, 0x006A2BD0 is most likely the copy constructor of `CThingGraphicArgPasser`.
- **0x006E1E60 keeps a class text of its own**, `CTCDParticleEmitter`, the only local class of the kit for which an engine header exists. It has the base (`CTCDriverBase`, from engine/CTCDriverBase.h; the row at HEAD had `CTCBase`) and all members of Ego_r.pdb. The header was tried: engine/CTCDParticleEmitter.h declares the destructor, and a declared one stores the class table (`mov [esi],offset vftable`), which Fable.exe does not do here: the destructor is an implicit one. The cure is a switch in that header, which this kit does not add.
- **The object of 0x006E1E60 holds one more copy, `??1CTCDriverBase@@UAE@XZ`** (5 bytes, a jump to ~CTCBase 0x00686830). Nothing calls it: in the built object only debug data refers to it, and usedcopies.py finds no copy, used or unused, that differs from its home in the nine built objects. Fable.exe has no function of that name that we know of: the deleting destructor of CTCDriverBase, 0x00771250, calls ~CTCBase itself. The same five-byte function, with the same target, stands at 0x0070B3E0 and 0x0071B7B0, between functions of CTCAnimationBase and of CTCAppearanceMorphBase.
- **Every row has a helper in an unnamed namespace that is never called.** It destroys an object, so that the compiler writes the function. It is scaffolding, not retail; the Fidelity line of the row says so.
- **0x0043E0A0, 0x006DD6C0 and 0x007E7ED0 go from a strong home to pick-any**, with lines in HOME_CHANGE.tsv: the type records of Ego_r.pdb and FableWin.pdb mark the destructors of the three classes as written by the compiler. (They mark that of CTCDParticleEmitter, 0x006E1E60, the same way.)
- **The check for two names (twoname.py) passes with a list of six lines, TWONAME_OK.txt**, for 0x0043E0A0, 0x0043F700, 0x004CB450, 0x006A2900, 0x006E44E0 and 0x00748370. At HEAD the binding table has one line with the old made-up name for each, used by the row itself only. TABLE_CHANGES.tsv deletes all six.
- 15 rows of the order's list are not here: they stand in C_NR407_2 and C_NR407_3 (0x006962C0, the copy loop of the action events, in C_NR407_3, whose row 0x00694020 calls it).

## 1. What changes

9 rows. 7 functions take another name; the others keep theirs and only call by better names. No shared header is edited.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NR407_4.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0043E0A0 | `_ForwardCall_0043e0a0` | `CMiniMapDisplay::CMarkerInfo::~CMarkerInfo(void)` | FableWin.pdb, Ego_d.pdb |
| 0x0043F700 | `void * T::ScalarDeletingDestructor_0043f700(unsigned int)` | `void * CMiniMapDisplay::CMarkerInfo::`scalar deleting dtor'(unsigned int)` | best evidence by place (DESCRIPTIVE.tsv) |
| 0x004CB450 | `void * T::ScalarDeletingDestructor_004cb450(unsigned int)` | `void * std::pair<CIntelligentPointer<CThing>, CTCBase *>::`scalar deleting dtor'(unsigned int)` | best evidence by place (DESCRIPTIVE.tsv) |
| 0x006A2900 | `void * T::ScalarDeletingDestructor_006a2900(unsigned int)` | `void * NScreenEffect::CScreenEffectPriorityStack::CThingGraphicArgPasser::`scalar deleting dtor'(unsigned int)` | FableWin.pdb, Ego_d.pdb |
| 0x006DD6C0 | `CAggregate_006dd6c0::~CAggregate_006dd6c0(void)` | `CCreatureAction_ShowToSheatheTrophy::~CCreatureAction_ShowToSheatheTrophy(void)` | FableWin.pdb, Ego_d.pdb |
| 0x006E44E0 | `void * T::ScalarDeletingDestructor_006e44e0(unsigned int)` | `void * NSpeechGainManager::CActiveDialogueInfo::`scalar deleting dtor'(unsigned int)` | best evidence by place (DESCRIPTIVE.tsv) |
| 0x00748370 | `void * T::ScalarDeletingDestructor_00748370(unsigned int)` | `void * std::pair<CIntelligentPointer<CThing const>, NStealth::CDangerStatus>::`scalar deleting dtor'(unsigned int)` | FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00686830 | `CTCBase::~CTCBase(void)` | 0x007E7ED0 |
| 0x00A01C10 | `CBaseIntelligentPointer::~CBaseIntelligentPointer(void)` | 0x0043E0A0, 0x0043F700, 0x004CB450, 0x006A2900, 0x006DD6C0, 0x006E1E60, 0x006E44E0, 0x00748370 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): (this kit changes only the field Module; no compiler flag changes) 0x0043E0A0 _gapscan -> CMiniMapDisplay::CMarkerInfo, 0x0043F700 _global -> CMiniMapDisplay::CMarkerInfo, 0x004CB450 _global -> std::pair<CIntelligentPointer<CThing>,CTCBase*>, 0x006A2900 _global -> NScreenEffect::CScreenEffectPriorityStack::CThingGraphicArgPasser, 0x006DD6C0 _unattributed -> CCreatureAction_ShowToSheatheTrophy, 0x006E44E0 _global -> NSpeechGainManager::CActiveDialogueInfo, 0x00748370 _global -> std::pair<CIntelligentPointer<const CThing>,NStealth::CDangerStatus>.

**Not a plain rename.** The rows had made-up names (`ScalarDeletingDestructor_<address>` of a class `T`, `_ForwardCall_0043e0a0`, `CAggregate_006dd6c0`) or classes of their own. The kit has 9 rows.

**Class tables.** One table stands in the objects of the kit, 0x0126008C (`CScriptGameResourceObjectBase`, 2 slots, in 0x007E7ED0): right at HEAD and now.

**Renamed homes.** 7 homes change their name. 4 of the new names are in the PDBs. The PDBs have no line for the deleting destructors 0x0043F700 0x004CB450 0x006E44E0: the class of each follows from its place in Fable.exe (see on top; DESCRIPTIVE.tsv), and `??_G...@@QAEPAXI@Z` is what the compiler writes for a class without a class table.

| Row | Name before | Name now |
|---|---|---|
| 0x0043E0A0 | `_ForwardCall_0043e0a0` | `??1CMarkerInfo@CMiniMapDisplay@@QAE@XZ` |
| 0x0043F700 | `?ScalarDeletingDestructor_0043f700@T@@QAEPAXI@Z` | `??_GCMarkerInfo@CMiniMapDisplay@@QAEPAXI@Z` |
| 0x004CB450 | `?ScalarDeletingDestructor_004cb450@T@@QAEPAXI@Z` | `??_G?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@QAEPAXI@Z` |
| 0x006A2900 | `?ScalarDeletingDestructor_006a2900@T@@QAEPAXI@Z` | `??_GCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@QAEPAXI@Z` |
| 0x006DD6C0 | `??1CAggregate_006dd6c0@@QAE@XZ` | `??1CCreatureAction_ShowToSheatheTrophy@@UAE@XZ` |
| 0x006E44E0 | `?ScalarDeletingDestructor_006e44e0@T@@QAEPAXI@Z` | `??_GCActiveDialogueInfo@NSpeechGainManager@@QAEPAXI@Z` |
| 0x00748370 | `?ScalarDeletingDestructor_00748370@T@@QAEPAXI@Z` | `??_G?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@std@@QAEPAXI@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0043F700 | T | none |
| 0x004CB450 | T | none |
| 0x006A2900 | T | none |
| 0x006DD6C0 | CAggregate_006dd6c0 CCreatureActionBase CMember_00a01c10 | none |
| 0x006E1E60 | CCharString CIntelligentPointer SCountedBlock | CTCDParticleEmitter |
| 0x006E44E0 | T | none |
| 0x00748370 | T | none |
| 0x007E7ED0 | CDefPointer CEnginePrimitiveHandle CFireheartMinigameDef CRetailVector CScriptThingImp CTCBase CTCFireheartMinigame | none |

**0x007E7ED0** stands on engine/CTCFireheartMinigame.h, engine/CEnginePrimitiveHandle.h and engine/CFireheartMinigameDef.h now. Its own class with `__declspec(novtable)` is gone: the implicit destructor stores no vtable by itself, as in Fable.exe. The function is called by 0x007E7EB0.

**0x006DD6C0** stands on engine/CCreatureAction_ShowToSheatheTrophy.h; its own class `CAggregate_006dd6c0` is gone. Nothing calls the function. It stands right behind `~CCreatureAction_ShowTrophy` 0x006DD690 and has the same code; the deleting destructor of its class, 0x006DF8C0, holds the same steps expanded.

**Tests.** All nine rows have a new test that links the object of the row; the old ones only printed the pass line or ran a copy of the function. 35 controls (one error at a time in the row or in the shared header that it is made from) all make the tests fail.

**Comments.** The head comments are written anew: name and evidence, callees, shape.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 2 slots of the 1 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00686830: 11 rows.
- The switch for an implicit destructor in engine/CTCDParticleEmitter.h (0x006E1E60).
- The names of 0x0043F720, 0x0043F750 and 0x006A2BD0.
- The comment of row 0x006DD690, outside this kit, still says that 0x006DD6C0 is landed as `CAggregate_006dd6c0`; that is out of date with this kit.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 9.
- Behaviour tests (`logs/kit_tests.log`): 9 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 9 rows pass, 0 stop.
- Call targets (step 4c): C_NR407_4: 25 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_NR407_4: 9 rows read, 0 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 9 row objects, 0 clashes; 8 new self names, 42 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NR407_4 renamed homes 7 call sites 0 groups to look at 0
- Local classes (`local_models.py`): 9 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 53 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 8 homes, 0x0043E0A0, 0x0043F700, 0x004CB450, 0x006A2900, 0x006DD6C0, 0x006E44E0, 0x00748370, 0x007E7ED0, go from strong to pick-any: 5 deleting destructors, 3 with the reason in HOME_CHANGE.tsv (0x0043E0A0, 0x006DD6C0, 0x007E7ED0).
- Full gate, all steps, on this stage: GATES_PASS on d1a62a65b5 (`logs/land_check.log`).

## Landing

- Queue subject: land: CMarkerInfo, CThingGraphicArgPasser, CActiveDialogueInfo and other classes around CIntelligentPointer have their own destructors by name (9 rows)
- Body: Work of the combined order (names and wrong copies). Five deleting destructors, a destructor of five bytes and the destructor of CCreatureAction_ShowToSheatheTrophy stood under made-up names; they have the names of the classes now that they belong to. The nine rows are written from the shared headers (one, 0x006E1E60, still with a class text of its own), so that the compiler makes the functions itself, and call ~CBaseIntelligentPointer and ~CTCBase by their PDB names. No function changes its bytes.
