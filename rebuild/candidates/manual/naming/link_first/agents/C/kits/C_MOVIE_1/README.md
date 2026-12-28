# C_MOVIE_1: two script functions on the real movie handle, 2 rows

Account C link-first kit, from the movie handle family of the open tables. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Two rows take the flags /O2 /Oy /W3 /Og- /d2vol8** (CATALOG_EDITS.tsv), each with its Inline-budget line.
- **Two shared headers change**, each behind a new switch: engine/CQ_TentacleKrakenBossFightScript.h and engine/CScriptGameResourceObjectMovieBase.h. No row outside the kit gets another text by them.

## 1. What changes

2 rows. 0 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.


**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe :

| Target | Name | Rows |
|---|---|---|
| 0x006E7AB0 | `CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer<CScriptGameResourceObjectMovieBase>(void)` | 0x00CE15E0, 0x00DF4BE0 |
| 0x008AB1E0 | `CCountedPointer<CScriptGameResourceObjectScriptedThingBase> & CCountedPointer<CScriptGameResourceObjectScriptedThingB...` | 0x00CE15E0 |
| 0x0099A430 | `CBaseObject::~CBaseObject(void)` | 0x00CE15E0, 0x00DF4BE0 |
| 0x0126008C | `const CScriptGameResourceObjectBase::`vftable'` | 0x00CE15E0, 0x00DF4BE0 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00CE15E0 - -> /O2 /Oy /W3 /Og- /d2vol8, 0x00DF4BE0 - -> /O2 /Oy /W3 /Og- /d2vol8.

**Not a plain rename.** The classes of their own gave each object wrong tables and copies: the deleting destructor of the scripted-thing handle (0x007E7520) had 30 bytes for the 87 of Fable.exe, and the movie handle was split into views that the row destroyed by hand. The kit has 2 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0126008C | `CScriptGameResourceObjectBase` | 2 | 1 | 1 | 2 | 0 | 0x00CE15E0 0x00DF4BE0 |
| 0x01260EF4 | `CScriptGameResourceObjectMovieBase` | 2 | 2 | 2 | 2 | 0 | 0x00CE15E0 0x00DF4BE0 |
| 0x0127094C | `CScriptGameResourceObjectScriptedThingBase` | 30 | 2, 3 | 2, 3 | 30 | 0 | 0x00CE15E0 0x00DF4BE0 |
| 0x012C2FE8 | `NScript::CIsThingConscious` | 3 | 1 | 1 | 3 | 0 | 0x00DF4BE0 |
| 0x012C2FF4 | `NScript::CPredicateBase` | 3 | 1 | 1 | 3 | 0 | 0x00CE15E0 0x00DF4BE0 |
| 0x012C32F0 | `NScript::CIsThingAlive` | 3 | 2 | 2 | 3 | 0 | 0x00CE15E0 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00CE15E0 | CBaseObject CBaseObjectDtor CCPPointerInfo CCharString CEntityScriptBase CHandlePImp CIsThingAlive CMovieImpPointer CMovieImpWords CPersonalScript_GlobalThingsScript CPredicateBase CScriptGameResourceObjectBaseDtor CScriptGameResourceObjectMovieBase CScriptGameResourceObjectScriptedThingBase CScriptThing CScriptThingImpl | none |
| 0x00DF4BE0 | CBaseObject CBaseObjectDtor CCharString CCountedPointerWords CEntityScriptBase CIsThingConscious CMovieImpPointer CMovieImpWords CPredicateBase CQ_TentacleKrakenBossFightScript CScriptGameResourceObjectBaseDtor CScriptGameResourceObjectMovieBase CScriptGameResourceObjectScriptedThingBase | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CQ_TentacleKrakenBossFightScript.h | FABLE_RETAIL_CQ_TENTACLEKRAKENBOSSFIGHTSCRIPT_CTHEKRAKEN | engine/CQ_TentacleKrakenBossFightScript.h: the nested class CTheKraken in full (Ego_r.pdb layout, FableWin.pdb names), declarations only; without the switch the forward declaration stays | 0x00DF4BE0 |
| engine/CScriptGameResourceObjectMovieBase.h | FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_SPEECH_SCOPE | engine/CScriptGameResourceObjectMovieBase.h: the one-member scope SpeechMovie | 0x00CE15E0 0x00DF4BE0 |

**The budget inliner.** `/Og-` on the command line with `#pragma optimize("g", on)` as the first line of the code, and `/d2vol8` (docs/pipeline/GOTCHAS.md; landed 0x00D0FE80, 0x00D0EE70, 0x00D109F0, 0x00D246C0, 0x00E19560). With it ~CScriptGameResourceObjectMovieBase is expanded at the end of the movie and its counted release stays a call, while the copies keep their bytes: the deleting destructor of the movie handle has its 87 and the release its 53. Each row has its Inline-budget line.

**0x00CE15E0** needs nothing more. **0x00DF4BE0** has `#pragma inline_depth(0)` round its two cancellation returns in and after the health wait, where Fable.exe calls the destructor of the scripted-thing handle 0x007E74D0, as 0x00D0FE80 has it.

**The movie scope.** Both rows hold the movie handle as the one member of a scope, `SpeechMovie`; with the plain local VC7.1 calls the whole destructor instead (937 and 515 bytes for 954 and 531). The scope stands behind a switch in engine/CScriptGameResourceObjectMovieBase.h, because two rows use it. It is inferred from the order in which Fable.exe ends the locals, as in the landed 0x00D0FE80 and 0x00D0EE70, which have it in the function; FableWin.pdb has the plain local speech_movie, so the name is descriptive.

**Two inline bodies in the rows.** 0x00CE15E0 gives CScriptThing::SetDataString the body of its home 0x004AA930 and ~CIsThingAlive its empty one, 0x00DF4BE0 the constructor and the destructor of CIsThingConscious; Fable.exe expands them there, and the shared headers leave these bodies to the row.

**Tests.** Both tests are written anew and link their row; the old ones ran a copy of the body. The game interface, the things, the map and the cutscene call are stand-ins that note what they are given, and each run is compared as one line: the predicate and its class, the waits, the cast, the movie, the pause, the cutscene, and the end of every local in its order. Each run also asks that both counted blocks are freed exactly once and that nothing is left over. The cases of the old tests are all there: every point where the thread can end, the health wait with 0, 0.25 and less than 0, the quest and the done flag. 46 controls, each with one error in the row, all fail.

**Comments.** The head comments name the classes of the shared headers.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00CE15E0, 0x00DF4BE0.
- Slot names against the homes: all 80 slots of the 6 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x006E7AB0: 43 rows; 0x008AB1E0: 0x00D22880, 0x00D29DB0, 0x00D2A180; 0x0099A430: 15 rows; 0x0126008C: 15 rows.
- The movie rows 0x00D732F0 and 0x00E292C0 follow in a kit of their own.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 2.
- Behaviour tests (`logs/kit_tests.log`): 2 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 2 rows pass, 0 stop.
- Call targets (step 4c): C_MOVIE_1: 93 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_MOVIE_1: 2 rows read, 16 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 2 row objects, 0 clashes; 2 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_MOVIE_1 renamed homes 2 call sites 0 groups to look at 0
- Local classes (`local_models.py`): 2 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 80 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** No home changes.
- Full gate, all steps, on this stage: GATES_PASS on 0889de9230 (`logs/land_check.log`).

## Landing

- Queue subject: land: two script functions end their movie sequence with the real movie handle (2 rows)
- Body: CTargetForKey::Main and CTheKraken::Main each had handles, thing, map and script classes of their own, because the real movie handle came out expanded in full where Fable.exe calls its counted release 0x006E7AB0. Both stand on the shared headers now, and VC7.1 gives that call by itself with its budget inliner, as in the landed 0x00D0FE80. Every copy that the two objects emit is the one of Fable.exe.
