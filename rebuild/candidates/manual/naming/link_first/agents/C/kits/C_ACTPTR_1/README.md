# C_ACTPTR_1: scripted-control and talk actions with their whole class tables, and nobody calls `~CActionBase` any more

Account C kit (second builder machine): the third kit from the list of open class tables between 0x00727000 and 0x00B10000. 83 rows, eight changed headers of `engine/`, two new ones. Built with `respell_batch.py prep / build` at 0a6d988277, gated at 6c83282829.

**On top: what needs reading**

- **Why it is one kit:** a name can leave an address only when every row that binds it there changes at once, and `~CActionBase` and `~CActionTurnToFacePosition` leave 0x0099A300 here. The kit was agreed as two, C_ACTPTR_1 (59 rows) and C_ACTBASE_1 (25 rows); 0x0071A550 stood in both. The two parts of section 1 are the two kits.
- **The two names at 0x0099A300.** Fable.exe has neither function: the compiler expands both destructors in every user. HEAD bound the names to 0x0099A300, the home of `~CBaseClassNonCopyable`. The kit deletes both binding lines (`TABLE_CHANGES.tsv`); every caller names `~CBaseClassNonCopyable` now, as Fable.exe does.
  - VC7.1 still writes an unused copy of five bytes, a jump to `~CBaseClassNonCopyable`, into the objects. Nothing refers to it, and the name has no address any more: in the 83 finished objects no relocation goes to `~CActionBase` (72 objects have the copy), to `~CActionTurnToFacePosition` (4) or to `~CActionDropGenericBox` (none).
  - **Account A takes two lines out of `fold_list.tsv` after the landing:** `0099a300 ??1CBaseClassNonCopyable@@MAE@XZ <- ??1CActionBase@CTCScriptedControl@@UAE@XZ` and the same with `??1CActionTurnToFacePosition@NTCScriptedControl@@UAE@XZ`. This kit does not carry them.
- **Six homes go from strong to pick-any (`HOME_CHANGE.tsv`):** FableWin.pdb gives five of them a source line in a header, `tc_scripted_control.hpp` (`srclines.py`): 0x00711FD0 line 36, 0x00903610 line 386, 0x00903660 line 454, 0x00905130 line 373, 0x009036A0 line 634. 0x00717E60 has no line, as a function made by the compiler.
  - 0x00711FD0, `CTCScriptedControl::CActionBase::OnActivate`: pick-any. It is written in the class: FableWin.pdb has it in `tc_scripted_control.obj` directly behind the constructor of the same class (41, 42), which stands behind its first user (40, 0x00712DF0). `OnActivate`, `OnAdd`, `OnCleanup` and the two destructors stand there as one block, 42 to 46, because the constructor uses the class table. `fwcallers.py` reads only direct calls and shows 54 as the first. Nothing in Fable.exe calls it; ten class tables point to it.
  - 0x00717E60, constructor of `NTCScriptedControl::CScriptConversation`: pick-any. Ego_r.pdb and FableWin.pdb mark it as the compiler's; Fable.exe expands it in 0x00714D30 and never calls it.
  - 0x00903610, constructor of `CActionWait`: pick-any. Written in the class; in `script_resource_object_scripted_thing.obj` of FableWin.pdb it is function 31, directly behind its first user, `Wait` (30). Fable.exe expands it and never calls it, like the next three.
  - 0x00903660, constructor of `CActionStopScripting`: pick-any. The same file, function 10, directly behind its user `~CScriptGameResourceObjectScriptedThing` (9).
  - 0x00905130, constructor of `CActionWaitForThingToFinishPerformingTasks`: pick-any. The same file, function 37, directly behind its user `WaitForEntityToFinishPerformingTasks` (36).
  - 0x009036A0, constructor of `CActionDropGenericBox`: pick-any. The same file, function 65, directly behind its user `DropGenericBox` (64).
- **The last four constructors and their deleting destructors are thin rows of 0x00903710 now,** the file of `CScriptGameResourceObjectScriptedThing`, where retail has them too. HEAD had each function twice: with a strong home of its own, and as a copy in the objects of that file.
- **0x00711FD0 had an invented class and name (`CClass_00711fd0::vfunc_2`).** For this reason the tables of ten action classes could not be right in any object, also in files that this kit does not change. 
- **0x00717950, the constructor of `CActionTalkBase`, no longer needs `/Oa` (`CATALOG_EDITS.tsv`).** Its flag was a static member with a descriptive name. It is `FirstTimeInit` at 0x01380FB9, a static of this constructor itself: Ego_r.pdb has it as a local static of `NTCScriptedControl::CActionTalkBase::CActionTalkBase` in `tc_scripted_control.obj` (`local_statics.tsv`); it is the only PDB with it. Fable.exe uses the address in two places, 0x007179C4 and 0x00717A06, both inside this one function (0x00717950, 198 bytes). VC7.1 knows that no store through a pointer reaches such a variable, and orders the stores as Fable.exe does. The descriptive line of 0x01380FB9 is deleted. The tracker calls this address `agree_unverified` after it (`EXPECTED_MOVES.tsv`). That is only its word for a name that its PDB list lacks: it does not read local statics. 0x01380104 in C_SHAPES_1 is the same case.
- **Two new headers: `NTCScriptedControl_CActionTalkedTo.h` and `NTCScriptedControl_CActionOverheadTalkToThing.h`.** Functions, access and members from the class records of both PDBs, which agree; slots from Fable.exe. Sizes: 0x20, allocated at 0x00714DC2; 0x98 follows from the alignment of `CActionTalkBase`, nothing in Fable.exe allocates that class.
- **One switch for the family, `FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE`, off by default.** It takes out the destructors that the headers declared, because both PDBs mark them as the compiler's. 0x00903710, 0x00905360 and 0x00713140 set it too (0x00713140 also `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA`; for 0x00903710 see the last point). Without it their copies of the deleting destructors call the base destructor by another name than the homes do.
- **Fifteen deleting destructors get their real names** and are pick-any by nature: 0x007185B0, 0x00718840, 0x007190C0, 0x007190F0, 0x0071A530, 0x0071A550, 0x0071A5A0, 0x00905070, 0x009050A0, 0x009050D0, 0x009050F0, 0x00905110, 0x00905470, 0x009054A0 and 0x009054D0.
- **0x009054D0, the deleting destructor of `CScriptGameResourceObjectScriptedThing`, came in last.** It is slot 0 of 0x0128D86C, a table that 0x00903710 and its thin rows write, and it was a free function on a local struct. 
- **One line of `CTCScriptedControl.h` changes for the constructor of `CActionBase`, 0x00711FA0 (29 bytes).** With `FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS` the header puts `__declspec(novtable)` on the class, and the compiler then leaves the store of the class table out of every copy of the constructor (23 bytes). With the switch of this kit the class no longer has it:
  - old: `#if defined(FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS) && defined(_MSC_VER)`
  - new: `#if defined(FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS) && defined(_MSC_VER) && !defined(FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE)`
  - All copies in the objects of this kit have the 29 bytes now. The files that set the first switch read the same text as before, compared after the preprocessor with the switch of this kit off: 89 files, 28 sources and 61 tests.
- **Three files wrote these destructors by hand; none does any more.** 0x00712000 (`CActionBase::OnCleanup`) and 0x007E7280 (`CActionMoveTo::GetActionName`) each had the line `inline CTCScriptedControl::CActionBase::~CActionBase() { }`; they set the switch instead, and their own functions stay equal. The third is 0x0099A300.
- **0x0099A300, the destructor of `CBaseClassNonCopyable`:** `~CActionBase`, `~CActionDropGenericBox` and `~CActionTurnToFacePosition` stood in its file only to give the address more names. They go, with the headers and switches of the action classes. The file is the two base classes alone.
- **The same file defined `~CBaseClass` strongly, although its home 0x0099A2E0 is pick-any.** It uses the body in the shared header now, behind the switch that 0x0099A2E0 uses (`FABLE_RETAIL_CBASECLASS_INLINE_DESTRUCTOR_PASS32`). So `~CBaseClass` goes from strong to pick-any in this object, and no second strong definition is left beside the home: its selection is pick-any (2) in the built object, as at 0x0099A2E0. With that the class table of `CBaseClass`, 0x01231710, in its object is right too: the copy in slot 0 had other bytes than 0x004371F0.
- **Four homes go from strong to pick-any without a line in `HOME_CHANGE.tsv`,** because the compiler makes them now:
  - 0x00718630, deleting destructor of `CActionTurnToFacePosition`: pick-any.
  - 0x00719150, deleting destructor of `CActionPickUpGenericBox`: pick-any.
  - 0x00719CB0, deleting destructor of `CActionFireProjectileWeapon`: pick-any.
  - 0x007E7E40, deleting destructor of `CActionMoveTo`: pick-any.
- **0x00716790 also sets `FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY`.** 0x00719CB0 calls `std::_List_base<CCountedPointer<CCreatureActionBase> >::~_List_base` 0x0066A1C0, as in Fable.exe. Without the switch its object calls `~list`, a copy with the same bytes under a name that Fable.exe does not have.
- **0x00903710 and 0x00714D30 ask for the component with its number,** `GetTC(TCI_SCRIPTED_CONTROL, &control)` instead of `GetTC(&control)`, and 0x00903710 the same for `TCI_ENTITY_MODE_MANAGER`. The code is the same; without it their thin rows would gain copies of `CThing::GetTC<CTCScriptedControl>` (0x0066073C) and `CThing::GetTC<CTCCreatureModeManager>` (0x005CC447) that differ from the homes, which are compiled for size.
- **Thin rows (`OPTION_S.tsv`):** 58 of the 83 rows. 33 were thin rows of the same file at HEAD already. 25 are new: 0x00711FD0, 0x00717E60, 0x00903610, 0x00903660, 0x009036A0, 0x00905130 and nineteen deleting destructors.
- **One call keeps a name that is not that of its home:** 0x009039D0 calls 0x00712C20 `CTCScriptedControl::SetLocked` with `CScriptGameResourceObjectScriptedThingBase&` as argument, the home has `(CBaseObject*, long)`. It is so at HEAD, and the source of 0x009039D0 does not change here.
- **`// Leaf:` and `// Flags:` lines written by the build:** none.

## 1. What changes, and why

### 1a. The tables of the scripted-control and talk actions (59 rows)

**Problem.** These rows had local classes that listed only the deleting destructor or an invented function. The compiler then writes a class table that is too short, and a link may take it for the right one. A table counts as right when the names of all its slots fit and no copy that it uses differs from its home; in this part both hold for all tables.

**Change.** The rows use the shared headers, or they are thin rows of a file that has the whole class.

| Table | Class | Rows whose object had it wrong | Slots |
|---|---|---|---|
| 0x01265504 | `CTCScriptedControl::CActionBase` | 0x00903660, 0x00905130 | 6 |
| 0x01265520 | `NTCScriptedControl::CScriptConversation` | 0x00714D30, 0x00717E60 | 2 |
| 0x0126580C | `NTCScriptedControl::CActionTalkedTo` | 0x00712DF0 | 6 |
| 0x01265838 | `NTCScriptedControl::CActionDoCreatureAction` | 0x00713140: two names and the copy of slot 0 | 6 |
| 0x012659A8 | `NTCScriptedControl::CActionTalkBase` | 0x00717950 | 7 |
| 0x012659FC | `NTCScriptedControl::CActionOverheadTalkToThing` | 0x00717BC0 | 7 |
| 0x0128D6F4 | `NTCScriptedControl::CActionPlayAnimation` | 0x009034F0 | 6 |
| 0x0128D728 | `NTCScriptedControl::CActionPlayCombatAnimation` | 0x00903590 | 6 |
| 0x0128D760 | `NTCScriptedControl::CActionWait` | 0x00903610 | 6 |
| 0x0128D788 | `NTCScriptedControl::CActionStopScripting` | 0x00903660 | 6 |
| 0x0128D7BC | `NTCScriptedControl::CActionDropGenericBox` | 0x009036A0 | 6 |
| 0x0128D7F0 | `NTCScriptedControl::CActionWaitForThingToFinishPerformingTasks` | 0x00905130 | 6 |
| 0x0128D838 | `NTCScriptedControl::CActionFollowCreature` | 0x00905180 | 6 |

- **Why the neighbours come along:** they fill a slot of one of these tables and had a false name (0x00711FD0, 0x00712BB0, 0x00713240, 0x00718DB0, 0x0071A500 and the deleting destructors), or they are functions of the same classes with a local class (0x00718D90, 0x00717E60).
- **Records (`VT_GONE.tsv`):** six rows no longer write a table under an invented or unscoped class name.
- **Names with other arguments:** 0x00712DF0, 0x00717BC0, 0x00905130 and 0x00905180 take references as in the PDBs, 0x00905180 a `float` for the range.
- **Changed headers:** `CTCScriptedControl.h`, and of `NTCScriptedControl_`: `CActionDoCreatureAction.h`, `CActionDropGenericBox.h`, `CActionPlayAnimation.h`, `CActionPlayCombatAnimation.h`, `CActionTalkBase.h`, `CActionTurnToFacePosition.h`, `CScriptConversation.h`.

### 1b. The constructors that still declared a destructor by hand (25 rows, 0x0071A550 in both parts)

| Row | What it is | Change |
|---|---|---|
| 0x00713180 | constructor of `CActionSummonerLightningAttackTarget` | sets the switch |
| 0x00713200 | constructor of `CActionPickUpGenericBox` | sets the switch |
| 0x00716790 | constructor of `CActionFireProjectileWeapon` | sets the switch and that of the list |
| 0x00717C50 | constructor of `CActionTalkToThing` | sets the switch |
| 0x007E71D0, 0x009051F0, 0x00905290 | the three constructors of `CActionMoveTo` | set the switch |
| 0x00712000, 0x007E7280 | `CActionBase::OnCleanup`, `CActionMoveTo::GetActionName` | set the switch, lose the hand-written destructor |
| 0x00718630 | deleting destructor, slot 0 of 0x01265534 | thin row of 0x00713180, new name |
| 0x00719150 | deleting destructor, slot 0 of 0x012658B0 | thin row of 0x00713200, new name |
| 0x00719CB0 | deleting destructor, slot 0 of 0x01265960 | thin row of 0x00716790, new name |
| 0x007E7E40 | deleting destructor, slot 0 of 0x0127091C | thin row of 0x007E71D0, new name |
| 0x0099A300 | `~CBaseClassNonCopyable` | see the top |

- **Eleven thin rows change only because their file does:** 0x00719120 and 0x007185D0 on 0x00713180; 0x00717AA0, 0x00717D40, 0x00719470, 0x00719540, 0x00719B30, 0x00719E80, 0x0071A160, 0x0071A430 and 0x0071A550 on 0x00717C50. Their text is that of HEAD.
- **Names:** the four new ones stand in Ego_d.pdb as text, those of 0x00719CB0 and 0x007E7E40 in Ego_r.pdb too. Before, the rows were free functions on local structs or on `void*`. No landed row outside the kit uses one of the old names.
- **Bindings:** the lines for names that nothing uses any more are deleted (`TABLE_CHANGES.tsv`).

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 77 OK, 6 BETTER.
- Slot 0 of every table in the objects has a home row under its real name (`vtgate2.py` prints no HOME_NAME line).
- Names: all new names of functions stand in Ego_d.pdb as text; `FirstTimeInit` is in Ego_r.pdb only.
- Access letters: `access_def.py`, which compares the access and virtual letter of every name in the objects with the PDBs: 83 of 83 objects, 0 names with another letter, before and after the build.
- Copies: every function that the objects reach was compared with Fable.exe by the addresses in its own code, without any name of HEAD: 360 functions, none differs.
- Copies that a row gains: only the unused copies of `~CActionBase` and `~CActionTurnToFacePosition` described on top. The builder accepts them, because this kit takes both names from their address.
- Editors' plan: it lists 44 names in these rows; 27 are done. The other 17 are the unused copies of `~CActionBase` and `~CActionTurnToFacePosition`, a name that no object refers to.
- Header readers with the switch off: 104 rows of HEAD can reach one of the changed headers (46 of them are rows of this kit, read with HEAD's source). Their text and that of their tests after the preprocessor is the same before and after, values of `__LINE__` included (0x00593666 only by its test). They were not compiled.
- Checks before the gate, with the kit applied at 0a6d988277: pre-check PASS; step 4: 97 of 97 rows; step 4c: 434 references, 0 BAD, 1 calls whose name is not that of the home (listed at the top); step 4d: 83 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 83 rows, 0 not PASS.
  - 38 rows have a new test. The other 45 keep the test of HEAD, which links the row's object. 11 of these are unchanged. In 34 a few lines change: 0x0099A300 no longer includes the headers of the action classes; in 29 the stand-in for `~CActionBase` becomes, or is joined by, one for `~CBaseClassNonCopyable`, which the objects call now; 0x00719120 also checks the order of its two calls by the address of the object; 0x00716790, 0x007E71D0, 0x009051F0 and 0x00905290 get a stand-in for a function that only a class table names (`OnAdd`, `OnCleanup`), 0x00716790 also one for `~_List_base`.
  - 14 deliberate errors, each in a copy of a row: all 14 tests failed. The functions made by the compiler have none.
  - All tests were run once more with every freed block filled with 0xDD: all 83 pass, so none of them reads freed memory.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked

- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 2 copies. Each stands in the object at HEAD with the same bytes; what it does differently was not run. Nothing in the objects refers to them.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1CActionBase@CTCScriptedControl@@UAE@XZ` | 0x0099A300 | 2: 0x00903660 0x00905130 | none |

## Landing
- Queue subject: `land: scripted-control and talk actions with their whole class tables (C_ACTPTR_1)`
- Body: `The rows of twelve scripted-control and talk classes had local classes, and the class tables in their objects were short. They use the shared headers now, two of them new. Seven constructors no longer call ~CActionBase, a function that Fable.exe does not have, and its name leaves 0x0099A300. Thirty-one functions get their real names, among them CActionBase::OnActivate, which stands in ten tables. One constructor no longer needs /Oa. No row's own function changes a byte.`
- The line of 0x01380FB9 in `descriptive_names.tsv` goes with the kit (`DESCRIPTIVE.tsv`), because the address has its real name.
