# C_ACTPTR_1: scripted-control and talk actions with their whole class tables

Account C kit (second builder machine): the third kit from the list of open class tables between 0x00727000 and 0x00B10000. 58 rows, seven changed headers of `engine/`, two new ones. 21 of the rows are thin rows of 0x00903710 that change only because that file does. Built with `respell_batch.py prep / build` at BASESHA, gated at GATEDSHA.

**On top: what needs reading**

- **Six homes go from strong to pick-any (`HOME_CHANGE.tsv`):**
  - 0x00711FD0, `CTCScriptedControl::CActionBase::OnActivate`: pick-any. It is written in the class: FableWin.pdb has it in `tc_scripted_control.obj` directly behind the constructor of the same class (41, 42), which stands behind its first user (40, 0x00712DF0). Nothing in Fable.exe calls it; ten class tables point to it.
  - 0x00717E60, constructor of `NTCScriptedControl::CScriptConversation`: pick-any. Ego_r.pdb and FableWin.pdb mark it as the compiler's; Fable.exe expands it in 0x00714D30 and never calls it.
  - 0x00903610, constructor of `CActionWait`: pick-any. Written in the class; FableWin.pdb has it in `script_resource_object_scripted_thing.obj` (31). Fable.exe expands it and never calls it, like the next three.
  - 0x00903660, constructor of `CActionStopScripting`: pick-any. The same file, function 10.
  - 0x00905130, constructor of `CActionWaitForThingToFinishPerformingTasks`: pick-any. The same file, function 37.
  - 0x009036A0, constructor of `CActionDropGenericBox`: pick-any. The same file, function 65.
- **The last four constructors and their deleting destructors are thin rows of 0x00903710 now,** the file of `CScriptGameResourceObjectScriptedThing`, where retail has them too. HEAD had each function twice: with a strong home of its own, and as a copy in the objects of that file.
- **0x00711FD0 had an invented class and name (`CClass_00711fd0::vfunc_2`).** For this reason the tables of ten action classes could not be right in any object, also in files that this kit does not change. 
- **0x00717950, the constructor of `CActionTalkBase`, no longer needs `/Oa` (`CATALOG_EDITS.tsv`).** Its flag was a static member with a descriptive name. Ego_r.pdb has `FirstTimeInit`, a static of this function (`local_statics.tsv`). VC7.1 knows that no store through a pointer reaches such a variable, and orders the stores as Fable.exe does. The descriptive line of 0x01380FB9 is deleted.
- **Two new headers: `NTCScriptedControl_CActionTalkedTo.h` and `NTCScriptedControl_CActionOverheadTalkToThing.h`.** Functions, access and members from the class records of both PDBs, which agree; slots from Fable.exe. Sizes: 0x20, allocated at 0x00714DC2; 0x98 follows from the alignment of `CActionTalkBase`, nothing in Fable.exe allocates that class.
- **One switch for the family, `FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE`, off by default.** It takes out the destructors that the headers declared, because both PDBs mark them as the compiler's. 0x00903710, 0x00905360 and 0x00713140 set it too; that is their only change (0x00713140 also sets `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA`). Without it their copies of the deleting destructors call the base destructor by another name than the homes do.
- **Fourteen deleting destructors get their real names** and are pick-any by nature: 0x007185B0, 0x00718840, 0x007190C0, 0x007190F0, 0x0071A530, 0x0071A550, 0x0071A5A0, 0x00905070, 0x009050A0, 0x009050D0, 0x009050F0, 0x00905110, 0x00905470 and 0x009054A0.
- **20 new thin rows (`OPTION_S.tsv`),** and 23 that were thin before (21 on 0x00903710, two on 0x00905360). 0x0071A550 stands on 0x00717C50, a file that this kit does not change.
- **Unused copies that differ from a home:**
  - `~CActionBase` in the objects of twelve files, five bytes: a jump to 0x0099A300. Fable.exe has no such function, every user expands it. HEAD binds the name to 0x0099A300, and the object of 0x0099A300 has a copy with other bytes, at line 31802 of `link_order.txt`. No table and no function of this kit uses the copies.
  - `CThing::GetTC<CTCScriptedControl>` in 0x00714D30 and 0x00903710: the home 0x0066073C stands at line 13961 of `link_order.txt`, before both, so a link takes the home.
  - `CThing::GetTC<CTCCreatureModeManager>` and the constructor of `CActionBase` in 0x00903710: HEAD's object has the same copies.

## 1. What changes, and why

**Problem.** These rows had local classes that listed only the deleting destructor or an invented function. The compiler then writes a class table that is too short, and a link may take it for the right one. A table counts as right when the names of all its slots fit and no copy that it uses differs from its home; in this kit both hold for all tables.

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
- **Records (`VT_GONE.tsv`):** eight rows no longer write a table under an invented or unscoped class name, or that of `CActionBase`, which 0x00905360 writes.
- **Names with other arguments:** 0x00712DF0, 0x00717BC0, 0x00905130 and 0x00905180 take references as in the PDBs, 0x00905180 a `float` for the range.
- **Changed headers:** `CTCScriptedControl.h`, and of `NTCScriptedControl_`: `CActionDoCreatureAction.h`, `CActionDropGenericBox.h`, `CActionPlayAnimation.h`, `CActionPlayCombatAnimation.h`, `CActionTalkBase.h`, `CScriptConversation.h`.

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: STEP6.
- Names: all 26 new names of functions stand in Ego_d.pdb as text; `FirstTimeInit` is in Ego_r.pdb only.
- Access letters: `access_def.py`: ACCESSLINE
- Copies: every function that the objects reach was compared with Fable.exe by the addresses in its own code, without any name of HEAD: 199 functions, none differs. The unused copies above are the only ones that differ from a home.
- Header readers with the switch off: 103 rows can reach one of the changed headers. Their text and that of their tests after the preprocessor is the same before and after, values of `__LINE__` included. They were not compiled.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Behaviour tests, `logs/kit_tests.log`: TESTLINE. 33 rows have a new test. The other 25 (0x00903710, 0x00905360 and their old thin rows, 0x00711FA0 and 0x00905440 among them) keep the test of HEAD, which links the row's object; where the linker asks for `~CBaseClassNonCopyable` now, one stand-in line is added. 14 deliberate errors, each in a copy of a row: all 14 tests failed. The rows made by the compiler have none. The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked

- The order of functions in a linked image.
- 0x00718630, 0x00719150, 0x00719CB0 and 0x007E7E40, deleting destructors of four more actions with made-up names, are left out. Their real names come right only when the files of their constructors use the new switch too; otherwise they call `~CActionBase` by a name that is not that of 0x0099A300.

## Landing
- Queue subject: `land: scripted-control and talk actions with their whole class tables (C_ACTPTR_1)`
- Body: `The rows of twelve scripted-control and talk classes had local classes, and the class tables in their objects were short. They use the shared headers now, two of them new. Twenty-six functions get their real names, among them CActionBase::OnActivate, which stands in ten tables. One constructor no longer needs /Oa. No row's own function changes a byte.`
