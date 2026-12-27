# C_SPAWNEDPROC_1: the threads of 37 script rows run their function as Fable.exe does, on the shared thread classes

Account C kit, made on C's second machine. 37 rows and the includer 0x00EEEE40 (38 in the row list), 19 new tests, one shared header with two more declarations behind a switch that is off by default. No own function changes a byte, no compiler flag changes. Built with VC7.1 RTM (cl 13.10.3077) at c689aaf94e, gated at f4bd3c1c29.

**On top: what needs reading**

- **One home changes its selection: 0x00E1CAC0 becomes pick-any** (at HEAD: no duplicates, with a made-up class name). 0x00CE1C70 and 0x00CE3D70 are pick-any at HEAD already and stay so. All three are members of a class template, so no MAY line is needed.
- **Two landed rows get their real names.** 0x00EEED20 is `?TestForLampOff@CTestTheInventoryScript@NScript@@QAEXXZ` (its class stood outside `NScript`). 0x00E1CAC0 is `?SuspendableProcess@?$CSpawnedFunc1@VCQ_WizardBattleScript@NScript@@AAVCScriptThing@@@@UAEXXZ`; its line in descriptive_names.tsv goes. Both names stand in the PDBs.
- **`CSpawnedFunc0` was a made-up class name.** No PDB has it. The six rows with it use `CSpawnedFunc<T>` now, the class of the homes.
- **Two declared-only switches are scaffolding, not retail.** `CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY` as in C_SPAWNEDHDR_1 to _4. `CSPAWNEDFUNC1_CALL_PROCESS_PASS33` in eight rows only (table in section 1).
- **0x00DA6D50 and 0x00DA7830 specialise the shared constructor** for their one thread class (section 1). Scaffolding as well.
- **Five rows keep a wrong copy that a table uses, as at HEAD** (section 3).
- **Comment lines the build wrote:** `// Leaf:` is new in 0x00E1CAC0 and 0x00E8CB40, and has the full name now in 0x00CE1C70, 0x00CE3D70 and 0x00EEED20.
- **The kit corrects tables, copies and names; it cures no fault in behaviour.**

## 1. What changes, and why

**Problem.** A script starts a function in a thread of its own with an object of `CSpawnedFunc<T>`, `CSpawnedFunc1<T, A>` or `CSpawnedFunc2<T, A, B>`. Slot 4 of its class table is `SuspendableProcess`, which calls the function and then sets `StopRunning`. In these rows the copy of that function was wrong: it did not set the flag, or it called the copy constructor of the argument where Fable.exe has it expanded. Many rows had a thread template of their own, two under other names.

**Cure.**

- **The shared templates** (engine/CSpawnedFunc.h, CSpawnedFunc1.h, CSpawnedFunc2.h) replace the rows' own ones: 0x00CE1AF0 0x00CE1C70 0x00CE3D70 0x00CE6BE0 0x00D0EDB0 0x00D3AD60 0x00DA6D50 0x00DA7830 0x00E0E2E0 0x00E1C580 0x00E1CAC0 0x00E39540 0x00E76920 0x00E7BD60 0x00E7F030 0x00E8CB40 0x00EEEA90 0x00EEED20 0x00F05F30. No landed row has a local `CSpawnedFunc0`, `1` or `2` after this kit.
- **The natural form of the argument's copy** in 16 rows: 0x00D172E0 0x00D2D6D0 0x00DA8480 0x00E052D0 0x00E0E700 0x00E1F780 0x00E2EA60 0x00E374C0 0x00E54200 0x00E6B3A0 0x00E7BD60 0x00E7C830 0x00E8D240 0x00E9E0B0 0x00ED75C0 0x00EDD000. The copy constructor and the destructor of `CScriptThing` are visible (`CSCRIPTTHING_IMPLICIT_COPY` and `CSCRIPTTHING_INLINE_DTOR`; 0x00E7BD60 needs the second only). So `SuspendableProcess`, `??_GCScriptThing` (0x004AB170) and `~CScriptThing` all equal their homes.
- **Declared only** in eight rows, where the natural form changes the own function (0x00E07640, 0x00E2C100, 0x00E8CB40, 0x00ED5F50, 0x00E0E2E0) or the row has its own `CScriptThing` (0x00DA6D50, 0x00DA7830, 0x00F05F30). Each home is landed under exactly the name that stands in slot 4:

| Row | Class table in Fable.exe | Name in slot 4 | Address in slot 4 | Home row |
|---|---|---|---|---|
| 0x00DA6D50 | 0x012D771C | `?SuspendableProcess@?$CSpawnedFunc1@VCQ_MinionClifftopChaseScript@NScript@@VCScriptThing@@@@UAEXXZ` | 0x00DA77F0 | 0x00DA77F0, landed under this name |
| 0x00DA7830 | 0x012D771C | `?SuspendableProcess@?$CSpawnedFunc1@VCQ_MinionClifftopChaseScript@NScript@@VCScriptThing@@@@UAEXXZ` | 0x00DA77F0 | 0x00DA77F0, landed under this name |
| 0x00E07640 | 0x012DF764 | `?SuspendableProcess@?$CSpawnedFunc1@VCQ_TraderEscortScript@NScript@@VCScriptThing@@@@UAEXXZ` | 0x00E05130 | 0x00E05130, landed under this name |
| 0x00E0E2E0 | 0x012E0088 | `?SuspendableProcess@?$CSpawnedFunc1@VCQ_UndeadRisingScript@NScript@@VCScriptThing@@@@UAEXXZ` | 0x00E0DE50 | 0x00E0DE50, landed under this name |
| 0x00E2C100 | 0x012E2B00 | `?SuspendableProcess@?$CSpawnedFunc1@VCV_AmbushScamScript@NScript@@VCScriptThing@@@@UAEXXZ` | 0x00E2E8C0 | 0x00E2E8C0, landed under this name |
| 0x00E8CB40 | 0x012EBC50 | `?SuspendableProcess@?$CSpawnedFunc1@VCV_GhostGrannyNecklaceScript@NScript@@VCScriptThing@@@@UAEXXZ` | 0x00E8D0A0 | 0x00E8D0A0, landed under this name |
| 0x00ED5F50 | 0x012F3374 | `?SuspendableProcess@?$CSpawnedFunc1@VCV_SwordInTheStoneScript@NScript@@VCScriptThing@@@@UAEXXZ` | 0x00ED7580 | 0x00ED7580, landed under this name |
| 0x00F05F30 | 0x012F7EBC | `?SuspendableProcess@?$CSpawnedFunc1@VCQ_AmbushTradersScript@NScript@@VCScriptThing@@@@UAEXXZ` | 0x00F06370 | 0x00F06370, landed under this name |

- **0x00E1C580** passes its argument by reference: FableWin.pdb has `CSpawnedFunc1<CQ_WizardBattleScript, CScriptThing &>`. The row is on the shared classes completely; it needs `inline CScriptThing::CScriptThing() { }`, because Fable.exe has the default constructor (0x006E7B40) expanded for the local object `thing` in this function.
- **0x00DA6D50 and 0x00DA7830**: their own `CScriptThing` has a second, inline copy constructor for things that are not const. The plain shared template takes that one for the member copy, which Fable.exe calls (0x004ABE90); the functions become 9 and 5 bytes longer. An explicit specialisation of the shared constructor, its body word for word, has the by-value argument const. The landed 0x00ED5F50 specialises it too.
- **Other local classes** that a shared header has are gone as well in 0x00D3AD60 0x00E0E2E0 0x00E1C580 0x00E39540 0x00E76920 0x00E7BD60 0x00E7F030 0x00E8CB40 0x00EEEA90 0x00EEED20: strings, scripts, entities, handles. One entity class stays in its row because the script's header only declares it: `CEM_FlashLightPoint` (0x00E76920), from Ego_r.pdb.
- **0x00CE1AF0 keeps its own string, vector, pair and allocator.** On the shared containers its function has 363 or 461 bytes for 338; Fable.exe calls the constructor of the vector's end pointer (0x0074F4B0) and the vector's destructor (0x004E34B2).
- **engine/CTestTheInventoryScript.h**: `TestForLampOn` and `TestForLampOff` behind `FABLE_RETAIL_CTESTTHEINVENTORYSCRIPT_LAMP_THREADS`, declarations only (Ego_r.pdb, FableWin.pdb; public). One other row sees the header, 0x00EEEE40. With the switch off its text differs only in the line number inside the name of a size check (`fable_static_assert_N`); compiled with the new header its function equals its home as at HEAD. It stands in the kit's row list for that reason; its source does not change.

## 2. Evidence

- **Before the build, on 4b37a93047:** own functions equal in 37 of 37 rows. Calls and data targets of 263 functions compared with their homes: no new wrong name; one as at HEAD (0x00E07640, the map constructor under 0x00CDBF70, equal bytes). 560 symbols that stand in both objects keep their selection. Strong-definition check: 0 clashes. The kit adds no class model to a row (local_models.py: 0 new).
- **Used copies:** uc_count.py over all 37 objects gives section 3. No object writes a copy of the default constructor of `CScriptThing` that differs from its home 0x006E7B40; 0x00E1C580 writes one, and it is equal.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 37 of 37 missing none | names with another letter 0. The used copies are the same as above.
- **Tests.** 19 rows whose classes change have a new test that runs the row's own function from the row's object: every call of the game interface in its order, every byte written into script and entity, every thread run through the class table in the object, a scene without memory, and every way out with all strings, owners and blocks given back. The expected calls were taken from a run and then read against the source. The other 18 rows get switch lines only and keep their landed tests.
- **Control:** each of the 218 conditional jumps of these functions was turned round, one at a time; the tests notice 215. Not noticed, all in 0x00E1C580: 0x00E1C6F6 and 0x00E1C738 (release of two local objects that are always empty at that exit) and 0x00E1CA81 (a last question whose answer is not used).

## 3. Counts by list entry

- **32 rows have their class tables right**: every slot name right, and no used copy that differs from its home.
- **Five rows keep wrong used copies, as at HEAD:**
  - 0x00DA6D50, 0x00DA7830: `??_GCScriptThing` (home 0x004AB170) and `??_GCIsThingAlive` (home 0x00CDF160); the kit does not change these two copies
  - 0x00F05F30: `??_GCScriptThing` (home 0x004AB170)
  - 0x00E2C100: `??_GCIsThingAlive` (home 0x00CDF160) and `??_GCScriptGameResourceObjectScriptedThingBase` (home 0x007E7520)
  - 0x00ED5F50: `~pair` of the cast map (home 0x00CD27B4), its `_M_erase` (home 0x00CD344A) and `??_GCIsThingAlive` (home 0x00CDF160)

In 0x00DA6D50 and 0x00DA7830 the tables of `CScriptThing`, `CIsThingAlive` and `CPredicateBase` also keep stand-in names in their slots, as at HEAD.

Counted with uc_count.py over all objects.

## 4. Not checked, and left out

- The natural form in the eight switch rows beyond the tries above: 0x00ED5F50 has 5,040 bytes for 5,024 in all three forms tried, 0x00E0E2E0 787 for 698.
- The local base class `CSpawnedFuncBase` in other rows is not part of this kit.
- 0x00EEEF70, which C_SPAWNEDHDR_4 left with a wrong copy of `CScriptThing::IsAlive` (home 0x004AB130), is not in this kit. A trial with the shared body (`CSCRIPTTHING_INLINE_ISALIVE`) cures it: own function equal, no used copy wrong. It is in C_SCRIPTBASE_1.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 19 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 10 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 9.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 | 3: 0x00DA6D50 0x00DA7830 0x00E07640 | none |
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 4: 0x00DA6D50 0x00DA7830 0x00E2C100 0x00ED5F50 | 0x00DA6D50 0x00DA7830 0x00E2C100 0x00ED5F50 |
| `??_GCScriptThing@@UAEPAXI@Z` | 0x004AB170 | 3: 0x00DA6D50 0x00DA7830 0x00F05F30 | 0x00DA6D50 0x00DA7830 0x00F05F30 |
| `??8?$CBasicString@D@@QBE_NPBD@Z` | 0x004115A0 | 1: 0x00E07640 | none |
| `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ` | 0x007E70E0 | 1: 0x00E07640 | none |
| `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ` | 0x00CD3699 | 2: 0x00E07640 0x00ED5F50 | none |
| `??1CIsThingConscious@NScript@@UAE@XZ` | 0x00EF7AB0 | 1: 0x00E0E2E0 | none |
| `??BCDefString@@QBE?AVCCharString@@XZ` | 0x00415DD0 | 1: 0x00E2C100 | none |
| `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` | 0x007E7520 | 1: 0x00E2C100 | 0x00E2C100 |
| `??1?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@XZ` | 0x00CD27B4 | 1: 0x00ED5F50 | 0x00ED5F50 |
| `?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@Z` | 0x00CD344A | 1: 0x00ED5F50 | 0x00ED5F50 |

## Landing
- Queue subject: `land: 37 script rows on the shared thread classes, with retail's own SuspendableProcess (C_SPAWNEDPROC_1)`
- Body: `The thread objects of these rows wrote a wrong copy of SuspendableProcess. They use the shared CSpawnedFunc templates now; two rows get their PDB names.`
