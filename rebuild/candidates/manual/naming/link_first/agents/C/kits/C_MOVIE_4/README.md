# C_MOVIE_4: two more script functions on the real movie handle, 2 rows

Account C link-first kit, from the movie handle family of the open tables. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **The device `if (false) ...` in both rows**: accepted by the coordinator; the reason is below and beside the line.
- **One shared header changes**, behind a new switch: engine/CQS_MeetSisterScript.h. No row outside the kit gets another text by it.

## 1. What changes

2 rows. 0 functions take another name; the others keep theirs and only call by better names. Shared headers: 1 edited, 0 new; see below.


**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe :

| Target | Name | Rows |
|---|---|---|
| 0x006E7AB0 | `CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer<CScriptGameResourceObjectMovieBase>(void)` | 0x00D732F0, 0x00E292C0 |
| 0x0099A430 | `CBaseObject::~CBaseObject(void)` | 0x00D732F0, 0x00E292C0 |
| 0x00CD344A | `void std::_Rb_tree<CCharString, std::pair<CCharString const, CScriptGameResourceObjectScriptedThingBase>, std::_Selec...` | 0x00E292C0 |
| 0x00CD3D2E | `CScriptGameResourceObjectScriptedThingBase & std::map<CCharString, CScriptGameResourceObjectScriptedThingBase, std::l...` | 0x00E292C0 |
| 0x00CDBFB0 | `std::map<CCharString, CScriptGameResourceObjectScriptedThingBase, std::less<CCharString>>::~map<CCharString, CScriptG...` | 0x00E292C0 |
| 0x0126008C | `const CScriptGameResourceObjectBase::`vftable'` | 0x00D732F0, 0x00E292C0 |

**Not a plain rename.** The classes of their own gave each object wrong tables and copies: the movie handle was split into views that the row destroyed by hand, and the tables of the handles carried the names of these views. The kit has 2 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0126008C | `CScriptGameResourceObjectBase` | 2 | 1 | 1 | 2 | 0 | 0x00D732F0 0x00E292C0 |
| 0x01260EF4 | `CScriptGameResourceObjectMovieBase` | 2 | 2 | 2 | 2 | 0 | 0x00D732F0 0x00E292C0 |
| 0x0127094C | `CScriptGameResourceObjectScriptedThingBase` | 30 | 2 | 2 | 30 | 0 | 0x00E292C0 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00D732F0 | CBaseObject CBaseObjectDtor CCharString CMovieImpPointer CMovieImpWords CQ_HangingTreeGoodScript CRGBColour CScriptGameResourceObjectBaseDtor CScriptGameResourceObjectMovieBase allocator vector | none |
| 0x00E292C0 | CBaseObject CBaseObjectDtor CCharString CCutsceneCastMap CEntityScriptBase CHandlePImp CMovieImpPointer CMovieImpWords CQS_MeetSisterScript CRGBColour CScriptGameResourceObjectBaseDtor CScriptGameResourceObjectMovieBase CScriptGameResourceObjectScriptedThingBase node | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CQS_MeetSisterScript.h | FABLE_RETAIL_CQS_MEETSISTERSCRIPT_MESSENGER | engine/CQS_MeetSisterScript.h: the nested class CMeetSisterMessenger (Ego_r.pdb layout, names of both PDBs), declarations only | 0x00E292C0 |

**Why not the budget inliner.** The landed 0x00D0FE80 and the rows of C_MOVIE_1 use `/Og-` with `#pragma optimize("g", on)` and `/d2vol8`. In these two rows Fable.exe expands early and calls late (0x00E292C0: the cast map is ended in place at the first return and by a call at the later ones), which is the plain inliner; the budget form gives the opposite. So the flags stay /O2 /Oy /W3.

**The end of the movie.** The real CScriptGameResourceObjectMovieBase stands in storage of its own and is ended by hand: its counted release under `#pragma inline_depth(0)`, then ~CScriptGameResourceObjectBase. That is the logic these rows had already, now on the real class. Both rows have an Inline-budget line. The pause object is written out as its two calls, because its end stands before the end of the movie.

**`if (false) speech_movie.CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase();` is a device.** It writes no byte in the function. It names the whole destructor, so that VC7.1 compiles it, and the deleting destructor 0x006E7BD0 comes out with the 87 bytes of Fable.exe; without the line it has 46. These forms were tried without it and give 46: a helper function, a reference to the release, sizeof, a wrapper structure, and the other text of ReleaseData.

**0x00E292C0** takes the landed switch FABLE_RETAIL_CAST_TREE_CLEAR_SIZE_PASS33 for the clear of the cast tree (0x00CD3699, 42 bytes, optimised for size in Fable.exe). **0x00D732F0** needs no pragma at its early returns.

**Tests.** Both tests are written anew and link their row; the old ones ran a copy of the body. The game interface, the things, the vector, the map and the cutscene call are stand-ins that note what they are given, and each run is compared as one line, with the end of every thing and handle in its order. Each run also asks that every counted block that ended is freed exactly once. The cases of the old tests are all there, and every early return besides. The test does not see that the head node of the map is freed, because that is the C library. 53 controls, each with one error in the row, all fail.

**Comments.** The head comments name the classes of the shared headers.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00D732F0, 0x00E292C0.
- Slot names against the homes: all 117 slots of the 4 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x006E7AB0: 34 rows; 0x0099A430: 0x00D22880, 0x00D29DB0, 0x00D2A180, 0x00E96660, 0x00EF3F00, 0x00EFC500; 0x00CD344A: 0x00E12F20, 0x00E1CD40, 0x00F01480, 0x00F02210, 0x00F0BB10; 0x00CD3D2E: 0x00E12F20, 0x00E1CD40, 0x00F01480, 0x00F02210, 0x00F0BB10; 0x00CDBFB0: 0x00D0F640, 0x00D45060, 0x00E12F20, 0x00E1CD40; 0x0126008C: 0x00D22880, 0x00D29DB0, 0x00D2A180, 0x00E96660, 0x00EF3F00, 0x00EFC500.
- The table 0x0126008C keeps the invented name `??_7CScriptGameResourceObjectBaseDtor@@6B@` in six other rows; Fable.exe's RTTI and the PDBs have `??_7CScriptGameResourceObjectBase@@6B@`, which these two rows use now. The six: 0x00D29DB0 and 0x00D2A180 (kit C_MOVIE_2), 0x00EFC500 (C_MOVIE_5), 0x00D22880 and 0x00E96660 (C_MOVIE_6), 0x00EF3F00 (a kit of its own). The sources of 0x00D907B0 and 0x00D90B30 (no kit yet) write the same local class, but their objects, compiled at HEAD, do not refer to its table.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 2.
- Behaviour tests (`logs/kit_tests.log`): 2 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 2 rows pass, 0 stop.
- Call targets (step 4c): C_MOVIE_4: 71 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_MOVIE_4: 2 rows read, 10 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 2 row objects, 0 clashes; 0 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_MOVIE_4 renamed homes 0 call sites 0 groups to look at 0
- Local classes (`local_models.py`): 2 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 189 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** No home changes.
- Full gate, all steps, on this stage: GATES_PASS on 6041061840 (`logs/land_check.log`).

## Landing

- Queue subject: land: two more script functions end their movie sequence with the real movie handle (2 rows)
- Body: CQ_HangingTreeGoodScript::RemoveParty and CMeetSisterMessenger::Main each had handles and script classes of their own, because the real movie handle came out expanded in full where Fable.exe calls its counted release 0x006E7AB0. Both stand on the shared headers now, with the plain flags. Every copy that the two objects emit is the one of Fable.exe.
