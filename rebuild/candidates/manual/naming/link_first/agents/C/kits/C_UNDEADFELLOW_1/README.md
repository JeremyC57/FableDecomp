# C_UNDEADFELLOW_1: the undead fellow of the empty personal script on the shared classes, 1 row

Account C link-first kit, from the open tables. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Two used copies that differ from their homes stay OPEN WORK**: 0x00CDF160 and 0x00EF5B80. HEAD has the same two.
- **Flags**: `/Og- /d2vol8` with `#pragma optimize("g", on)`, the landed form of 0x00CE15E0. Pragmas on inline_depth at five places of the row; no header change.

## 1. What changes

1 row. No function and no call takes another name. No shared header is edited.


**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00EF87D0 - -> /O2 /Oy /W3 /Og- /d2vol8.

**Not a plain rename.** The row wrote the entity script, the script thing, the two predicates and the empty script as classes of its own, and the copies and tables it emitted were those of these classes. The kit has 1 row.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x012C2FF4 | `NScript::CPredicateBase` | 3 | 2 | 1 | 3 | 0 | 0x00EF87D0 |
| 0x012C32F0 | `NScript::CIsThingAlive` | 3 | 2 | 2 | 3 | 0 | 0x00EF87D0 |
| 0x012E1B70 | `?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript` | 3 | 2 | 2 | 3 | 0 | 0x00EF87D0 |
| 0x012F6628 | `?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript` | 3 | 2 | 2 | 3 | 0 | 0x00EF87D0 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00EF87D0 | CCharString CEntityScriptBase CIsThingAlive CPersonalScript_EmptyScript CPredicateBase CPredicate_And CScriptThing CUndeadFellow | none |

**No header changes.** The class CUndeadFellow stands in engine/CPersonalScript_EmptyScript.h already, behind the landed switch FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES, with Init and Main private and the members of Ego_r.pdb. The row sets that switch.

**The devices, each measured alone.** Own function: 1003 bytes in Fable.exe. "Copies" are the other functions the object emits.

| Taken out | Own function | Copies |
|---|---|---|
| `/d2vol8` | 791 | 7 change |
| `#pragma optimize("g", on)` | 1679 | 14 change |
| both, and `/Og-` (plain /O2 /Oy /W3) | 1019 | 18 change |
| the forceinline ~CPredicate_And of two terms | 983 | one more: ~CPredicate_And |
| the specialised CSpawnedFunc1 constructor under inline_depth(0) | 1047 | ~CSpawnedFunc1 more, ~CSpawnedFuncBase gone, ??_GCSpawnedFunc1 30 instead of 40 |
| inline_depth(1) behind that constructor | 1003 | ??_GCSpawnedFunc1 30; the same with inline_depth(0) or inline_depth(2) there |
| the declaration between inline_depth(1) and the reset | 1003 | ??_GCSpawnedFunc1 30, ~CSpawnedFunc1 more |
| inline_depth(0) at the first, second or third return after the wait | 1148, 1159, 1150 | none |

The three switches CLEVELSCRIPTBASE, CDEFSTRINGTABLE and DEF_CLASS_BASE of the first draft changed nothing and are not in the row.

**The declaration between the two pragmas** is the forward declaration of CPersonalScript_EmptyScript. As measured, the deleting destructor of CSpawnedFunc1 is compiled with the inline_depth that holds at the first declaration behind the constructor; with a reset straight behind inline_depth(1) that state never counts. The kind of declaration does not matter (two forward declarations of other classes, one prototype and this one give the same object). Its home 0x00EF8D00 has the 40 bytes.

**Two copies stay as they are at HEAD: open work.** They are used by the class tables, differ from their homes, and the row at HEAD has them already with the same bytes. HEAD has five such copies, the kit two.

| Home | Function | Bytes, home and copy |
|---|---|---|
| 0x00CDF160 | deleting destructor of CIsThingAlive | 45, 30 |
| 0x00EF5B80 | deleting destructor of the three-term CPredicate_And | 53, 75 |

**Tests.** The test is written anew and links the row; the old one ran a copy of the body. The game, the texts, the predicates, the spawned function and the handle are stand-ins that note what they are given, and each run is compared as one line with the end of every object in its order. The copy and the end of a script thing are those of the row, so the reference counts are real: Me is held once more by the spawned function, and each counted block that ends is freed exactly once. Nine runs: every return, a handle that is valid at the start, no memory for the spawned function, and a missing marker. 36 controls, each with one error in the row or in a shared class, all fail.

**Comments.** The note "inline-depth, most likely never written by retail" is replaced by five Inline-budget lines that name each device, its place and the size without it.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00EF87D0.
- Slot names against the homes: all 131 slots of the 9 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others; the two pure slots of CPredicateBase hold __purecall).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00EF87D0: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` (home 0x00CDF160, 30 bytes)
  - 0x00EF87D0: `??_G?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UAEPAXI@Z` (home 0x00EF5B80, 75 bytes)

## 3. Open work

- The two used copies above.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 1.
- Behaviour tests (`logs/kit_tests.log`): 1 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 1 rows pass, 0 stop.
- Call targets (step 4c): C_UNDEADFELLOW_1: 63 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_UNDEADFELLOW_1: 1 rows read, 5 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 1 row objects, 0 clashes; 1 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_UNDEADFELLOW_1 renamed homes 1 call sites 0 groups to look at 0
- Local classes (`local_models.py`): 1 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 170 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** No home changes.
- Full gate, all steps, on this stage: GATES_PASS on ad8ec846ee (`logs/land_check.log`).

## Landing

- Queue subject: land: the undead fellow of the empty personal script stands on the real script classes (1 row)
- Body: CPersonalScript_EmptyScript::CUndeadFellow::Main had script, thing and predicate classes of its own, so that four class tables were short or had wrong slots. It stands on the shared headers now, with the budget inliner that other landed script functions use, and the deleting destructor of the spawned function comes out as Fable.exe has it.
