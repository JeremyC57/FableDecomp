# C_ONEFILE_1: four strong copies of other rows go out: CSlider in one file, a private combat function by its real name, and the list of actions, 13 rows

Account C link-first kit, from A's list of double definitions. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Every copy was looked up before it was called wrong** (owner's rule: does the name have more than one function in Fable.exe?). The call was read in Fable.exe at the row's own place, the overloads in the PDBs, the homes in the list of rows:

| Row | Copy at HEAD | What Fable.exe calls there | Overloads in the PDBs | Homes of the name | Verdict |
|---|---|---|---|---|---|
| 0x0047A9F0 | `~CWideString` | 0x0099B510 | none | one | a second strong definition; goes |
| 0x006ED8C0 | `CCombatManager::DeregisterAttackingCombatant`, a stand-in of 17 bytes | 0x006ED510 | none | one | wrong function; goes |
| 0x00B2A010 | `NProgressDisplay::DisplayProgress`, a stand-in of 18 bytes | 0x009E9F40 | none | one | wrong function; goes |
| 0x0054C1B0 | `~CSlider` | 0x0054B360 | none | one | the right body a second time; the row is built from the file of 0x0054B360 |
| 0x0054C140, 0x0054C150 | `~CSlider` | 0x0054B360, by way of the deleting destructor 0x0054C1B0 | none | one | the same |

- **0x006ED8C0 gets another name.** HEAD had `DeregisterAttackedCombatant(CThingCreatureBase *)`, public. The three PDBs have `?DeregisterAttackedCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@@Z`: private, by reference, no overload. Fable.exe calls it from two places, 0x006ED707 in 0x006ED510 and 0x006EDA67 in 0x006ED9E0. Those two rows are in the kit for their declaration and their call; their bytes do not change.
- **0x006ED9C0 and 0x006EDA80 stay out.** They call DeregisterAttackingCombatant 0x006ED510 too, but its name does not change.
- **0x005356A0 gets a name from its callers, not from a PDB.** It was landed as `?clear@CRetailList_CountedPointer@@QAEXXZ`, a local class. It is `std::_List_base<CCountedPointer<NUISystem::CAction> >::clear`; in that class STLport 4.6 has it (stl/_list.h). The PDBs spell the function of the debug list, `list<..>::clear`. So the name has one source, and a line in DESCRIPTIVE.tsv, as 0x00719280 has. The row is now an instantiation of the shared template and becomes pick-any.
- **One element type at 0x005356A0** (owner's rule; fourteen bodies in Fable.exe have this shape). All its 29 calls were read in Fable.exe. They stand in 14 rows, and by the census every row binds a list of CCountedPointer<NUISystem::CAction>:

| Rows | Calls | Name at HEAD |
|---|---|---|
| 0x00532D90 `~CComponent`, 0x005408F0 `~CEditBox`, 0x00549A00 `~CTextSlider`, 0x0054B360 `~CSlider`, 0x00559520 `~CScrollBarOutside`, 0x00559A10 `~CScrollBar`, 0x0055ABA0 `~CDraggable` | 2 each | the right one |
| 0x0053E4E0 `~CMenuEntry` | 6 | the right one |
| 0x0055B760 `~CClickable` | 4 | the right one |
| 0x005357E0 `~_List_base`, 0x00535950 (a list destructor), 0x00558FD0 `~CDraggableInto`, 0x00559040 its deleting destructor | 1 each | the right one |
| 0x005359A0, the deleting destructor of the list | 1 | `CActionList::clear`, a local class for the same list; cured here |

- **0x005359A0 is `??_G` of that list.** The three PDBs have the name. HEAD had `??_GCActionList@@`. As a function of a class template it becomes pick-any too.
- **0x0053848F and 0x005384DD come along.** They wrote a used copy of clear, 51 bytes where Fable.exe's has 89, and with the right name of 0x005356A0 that shows. One switch that the header has already only declares it; their own bytes do not change.
- **engine/CCountedPointer.h gets one switch**, FABLE_RETAIL_CCOUNTEDPOINTER_CACTION_DTOR_SIZE_BODY, for 0x005356A0 alone. The row expands `~CCountedPointer` and `ReleaseData` and still writes a copy of each; Fable.exe has those two, 0x00429B72 and 0x00429160, from a file built for size. The switch writes them as such, in the way that the header has for other types.
- **The three CSlider rows get /Gr** (CATALOG_EDITS.tsv). They are built from the file of 0x0054B360, and that file needs it; a source file has one set of flags. Their own bytes are the same with it and without it.

## 1. What changes

13 rows. 3 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ONEFILE_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x005356A0 | `void CRetailList_CountedPointer::clear(void)` | `void std::_List_base<CCountedPointer<NUISystem::CAction>>::clear(void)` | descriptive: one-source:caller-binding |
| 0x005359A0 | `void * CActionList::`scalar deleting dtor'(unsigned int)` | `void * std::list<CCountedPointer<NUISystem::CAction>>::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006ED8C0 | `void CCombatManager::DeregisterAttackedCombatant(CThingCreatureBase *)` | `void CCombatManager::DeregisterAttackedCombatant(CThingCreatureBase &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x0054C140, 0x0054C150 and 0x0054C1B0 had none and get /O2 /Oy /W3 /Gr.

**Other fields of the catalog.** The PassPattern of 0x0054C1B0 is `0054c1b0_TEST PASS` (was CLandscapeBackgroundPatch_0054c1b0_TEST PASS). The Module of 0x005356A0 is `std::_List_base<CCountedPointer<NUISystem::CAction> >` (was CRetailList_CountedPointer).

**Not a plain rename.** Four functions had more than one strong definition: ~CSlider four, ~CWideString, DisplayProgress and DeregisterAttackingCombatant two each. Where the second body was a stand-in, a linker that takes it runs the wrong function. The kit has 13 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01248D04 | `6BCUIInterfac::::NUISystem::CSlider` | 151 | 151 | 1 | 151 | 1 | 0x0054B360 0x0054C140 0x0054C150 0x0054C1B0 |

**Renamed homes.** 3 homes change their name. 2 of the new names are in the PDBs. Not in this spelling in a PDB: 0x005356A0; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x006ED8C0 | `?DeregisterAttackedCombatant@CCombatManager@@QAEXPAVCThingCreatureBase@@@Z` | `?DeregisterAttackedCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@@Z` |
| 0x005356A0 | `?clear@CRetailList_CountedPointer@@QAEXXZ` | `?clear@?$_List_base@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAEXXZ` |
| 0x005359A0 | `??_GCActionList@@QAEPAXI@Z` | `??_G?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAEPAXI@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x005356A0 | CCountedPointer CRetailList_CountedPointer SCountBlock node | none |
| 0x005359A0 | CActionList | none |
| 0x006ED8C0 | CAttackPatternDef CAttackerMap CBaseIntelligentPointer CCombatManager CCombatantInfo CDefPointer CDefVirtual CDefendingCombatantInfo CIntelligentPointer CThingCreatureBase SAttackerNode _Rb_tree _Rb_tree_node _Select1st allocator iterator less pair | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCombatManager.h | FABLE_RETAIL_CCOMBATMANAGER_DEREGISTERATTACKCOMBATANT | CCombatManager.h: the private functions DeregisterAttackingCombatant and DeregisterAttackedCombatant, declared only | 0x006ED8C0 |
| engine/CCountedPointer.h | FABLE_RETAIL_CCOUNTEDPOINTER_CACTION_DTOR_SIZE_BODY | CCountedPointer.h: ~CCountedPointer<NUISystem::CAction> and its ReleaseData, built for size as in their rows 0x00429B72 and 0x00429160 | 0x005356A0 |

**0x006ED8C0 on the shared headers.** Its local classes, CCombatManager and CIntelligentPointer among them, are gone. The body is written as FableWin.pdb's: look up the record, walk the attackers while there are some, else clear the last attacker, the attack pattern and its index. With the shared tree the file no longer has its own stand-ins of `_M_find` 0x006F0250 and `erase` 0x006F50B0: `_M_find` has the bytes of its row, and `erase` is called at 0x006F50B0.

**The compiler did not need the stand-in bodies.** The comment in 0x00B2A010 said that the body has to be in view so that the compiler knows that the text does not escape. The row is equal with a declaration only. The same holds for 0x006ED8C0.

**0x00B2A010 keeps its local classes** CCharString, CEngine, CEngineComponent and CEnginePrimitiveRenderer. It is one of twenty functions of the same template, 0x00B29930 to 0x00B2A980, and all of them stand on this model. engine/CEngineComponent.h has no declaration of SetupEnableConsoleVariable yet. The twenty belong into one kit.

**0x006ED510 and 0x006ED9E0 keep their local classes too.** Only the spelling of DeregisterAttackedCombatant changes in them.

**One old line in reloc_audit.tsv names 0x005356A0's old name.** Line 21922 says that 0x00A84110 calls `?clear@CRetailList_CountedPointer@@QAEXXZ`. It is out of date: the coordinator compiled that row at HEAD and read its object. It names the list of CNavRegionConnection and not the old name, and Fable.exe calls 0x00A80A20 there, at 0x00A84129. The row is not changed and the file is not edited here.

**Tests.** Eight rows get a new test: 0x005356A0, 0x005359A0, 0x006ED8C0, 0x00B2A010, 0x0054B360, 0x0054C140, 0x0054C150 and 0x0054C1B0. Each links the object of its row and runs the function; what the row calls is a stub that writes down its arguments and the order. 69 controls were run, each with one error in the function, and the tests failed on every one of them. The catalog had the test of 0x0054C1B0 under the name of another class; CATALOG_EDITS.tsv puts that right. The tests of 0x0047A9F0, 0x006ED510, 0x006ED9E0, 0x0053848F and 0x005384DD stay as they are.

**Comments.** The head comments of 0x005356A0, 0x005359A0, 0x006ED8C0 and of the four CSlider rows are written anew.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 1, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; wrong as at HEAD in 0x0054B360, 0x0054C140, 0x0054C150, 0x0054C1B0.
- Slot names against the homes: all 642 slots of the 4 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (1 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x0053848F: `??0?$_List_base@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAE@ABV?$allocato` (home 0x00535140, 27 bytes)
  - 0x0053848F: `?push_back@?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAEXABV?$CCount` (home 0x00535710, 26 bytes)
  - 0x005384DD: `??0?$_List_base@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAE@ABV?$allocato` (home 0x00535140, 27 bytes)
  - 0x005384DD: `?push_back@?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAEXABV?$CCount` (home 0x00535710, 26 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??1?$CCountedPointer@VCAction@NUISystem@@@@QAE@XZ` (home 0x00429B72) in 0x0054B360, 0x0054C140, 0x0054C150, 0x0054C1B0
  - `?GetPItem@?$CIntelligentPointer@VCThing@@@@QBEPAVCThing@@XZ` (home 0x00A01B50) in 0x006ED510
  - `??2@YAPAXIPAX@Z` (home 0x00405C10) in 0x0053848F, 0x005384DD
  - `??0_List_iterator_base@std@@QAE@PAU_List_node_base@1@@Z` (home 0x0041C780) in 0x0053848F, 0x005384DD
  - `??1?$_List_base@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAE@XZ` (home 0x005357E0) in 0x0053848F, 0x005384DD

## 3. Open work

- **0x005359A0 still holds a strong helper that Fable.exe does not have**, `DeleteActionList`, 42 bytes: a `delete` that makes the compiler write the deleting destructor. HEAD's row has the same helper; only its parameter type has the real name now, so its spelling is `?DeleteActionList@@YAXPAV?$list@...`. foreignsel.py names it; it has no home.
- The tests of 0x0047A9F0, 0x006ED510, 0x006ED9E0, 0x0053848F and 0x005384DD run a copy of the text, not the object of the row.
- 0x00535950 calls clear by its right name but has a made-up name itself, `list_T_00535950`.
- 0x0047A9F0 still writes pick-any copies of functions that have a strong home; they are the same as at HEAD.
- 0x0054BBB0, slot 150 of the class table of CSlider, has the name `?GetValueFromProfile@CSlider@@QAEXXZ` in its own row. The table has `?GetValueFromProfile@CSlider@NUISystem@@MAEXXZ`, here and at HEAD. The row is not in the kit.
- The twenty AddEngineComponent rows on the shared headers (0x00B29930 to 0x00B2A980).

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 13.
- Behaviour tests (`logs/kit_tests.log`): 13 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 13 rows pass, 0 stop.
- Call targets (step 4c): C_ONEFILE_1: 159 references, 0 BAD, 0 BAD VALUE, 6 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ONEFILE_1: 13 rows read, 9 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 13 row objects, 0 clashes; 9 new self names, 57 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ONEFILE_1 renamed homes 9 call sites 34 groups to look at 0
- Local classes (`local_models.py`): 13 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 472 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 1 homes, 0x005356A0, go from strong to pick-any: 1 template function or member of a class template (0x005356A0).
- Full gate, all steps, on this stage: GATES_PASS on a25ba132f0 (`logs/land_check.log`).

## Landing

- Queue subject: land: ~CSlider stands in one file with its deleting destructor and its two thunks, and three more rows call the real function where they had a copy of it; DeregisterAttackedCombatant gets its PDB name (13 rows)
- Body: Seven rows defined a function a second time that has a row of its own, strong, so a linker stops on it. ~CSlider 0x0054B360 stood in four files; the deleting destructor and the two thunks that the compiler writes beside it are built from its file now. 0x0047A9F0 had a second ~CWideString, 0x00B2A010 a stand-in body of DisplayProgress and 0x006ED8C0 one of DeregisterAttackingCombatant; the three call the real function now, as Fable.exe does. 0x006ED8C0 stands on engine/CCombatManager.h and has its PDB name, private and by reference; its two callers declare it so. The list function clear 0x005356A0, which ~CSlider calls, gets the name that its callers use, and the deleting destructor of that list, 0x005359A0, its PDB name; two more rows that wrote a wrong copy of clear only call it now. Eight rows get a new test that links the object of the row.
