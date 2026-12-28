# C_TESTS_3: tests that watch a function of the C library, 26 rows

Account C link-first kit: tests that watch a function of the C library really watch it now. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

26 rows get another test. No source, header or name changes. The tables take the names of ten rows that had no line in self_symbols.tsv: ten self lines, and six binding lines in TABLE_CHANGES.tsv, each with the name that the row has in its text at HEAD.


**Why.** The 26 tests wanted to stop when the row calls a certain function of the C library. They did it with `/alternatename:_malloc=_Unexpected` and the like. The linker uses an alternate name only for a symbol that nobody defines, and the C library defines all of these, so the line did nothing: a row that called the function would have passed the test. The kit has 26 rows.

**The tests by watched function.**

| Rows | Watched | What the test does now |
|---|---|---|
| 0x00437500, 0x00438020, 0x00438570, 0x00438770, 0x004387F0, 0x00438990, 0x00438A20, 0x0043A080, 0x0043A380 | malloc, strncmp, _ftol2 | defines all three as traps |
| 0x004381B0 | malloc, _ftol2 | defines both as traps |
| 0x00438AA0 | strncmp | defines it as a trap; the test had its own malloc already |
| 0x004D483F, 0x004D486F, 0x007876D0, 0x00900241, 0x009E99C0, 0x00F2D6E0, 0x00DE8370, 0x00E54E90, 0x00E72630, 0x00E7C010, 0x00E97070, 0x00E9E420, 0x00ECE7F0 | _purecall | defines it; it goes to the trap that the test has already |
| 0x0070E8B0 | operator delete | defines it as a trap: only two deleting destructors in the row's object call it, and nothing calls those |
| 0x00B94540 | operator new, operator delete | defines both; they count the live blocks, as the stand-ins of the test were meant to |

**malloc in the C_PGUI_1 tests.** The start of the program and printf use malloc themselves. So the trap is set from the first line of `main` on, and printf gets a buffer of its own; before that the test's malloc hands out memory.

**What a pure call does at HEAD.** It was tried in all thirteen rows, with a call of `_purecall` put into the function under test. The library's own `_purecall` crashes in our test programs, with a read of address 0. In six rows the program ended with the crash report of wine (five) or did not end within 25 seconds (0x004D483F); in the seven quest scripts the test's own exception filter printed "FAIL crash". So no such row passed, but nothing said why. Now the test prints that the call was not expected.

**Tests.** Every test passes against its landed row. 45 controls were run, one for each watched name of each row: the function under test calls the watched function once, and the test has to fail. All of them failed. For 0x00B94540 there is one more, a delete of a block that was never handed out.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. The row texts are those of HEAD.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; wrong as at HEAD in 0x00DE8370, 0x00E54E90, 0x00E72630, 0x00E97070, 0x00ECE7F0.
- Slot names against the homes: all 799 slots of the 25 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00B94540: `??1CEngineSceneGrid@@UAE@XZ` (home 0x00B93E40, 27 bytes)
  - 0x00DE8370: `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` (home 0x006E7B80, 25 bytes)
  - 0x00DE8370: `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` (home 0x006E7BD0, 46 bytes)
  - 0x00E54E90: `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` (home 0x006E7B80, 25 bytes)
  - 0x00E54E90: `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` (home 0x006E7BD0, 46 bytes)
  - 0x00E72630: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` (home 0x00CDF160, 30 bytes)
  - 0x00E72630: `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` (home 0x006E7B80, 25 bytes)
  - 0x00E72630: `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` (home 0x006E7BD0, 46 bytes)
  - 0x00E7C010: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` (home 0x00CDF160, 30 bytes)
  - 0x00E97070: `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` (home 0x006E7B80, 25 bytes)
  - 0x00E97070: `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` (home 0x006E7BD0, 46 bytes)
  - 0x00E9E420: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` (home 0x00CDF160, 30 bytes)
  - 0x00E9E420: `??1?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@XZ` (home 0x00CD27B4, 78 bytes)
  - 0x00E9E420: `?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVC` (home 0x00CD344A, 125 bytes)
  - 0x00E9E420: `??A?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScr` (home 0x00CD3D2E, 257 bytes)
  - 0x00ECE7F0: `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` (home 0x006E7B80, 25 bytes)
  - 0x00ECE7F0: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` (home 0x00CDF160, 30 bytes)
  - 0x00ECE7F0: `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` (home 0x006E7BD0, 46 bytes)
  - 0x00F2D6E0: `?erase@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAVCCharString@@PAV3@0@Z` (home 0x0043336A, 104 bytes)
  - 0x00F2D6E0: `??$TransferVector@M@CPersistContext@@QAEXPBDAAV?$vector@MV?$allocator@M@std@@@std@@@Z` (home 0x00569FE0, 188 bytes)
  - 0x00F2D6E0: `??$TransferVector@J@CPersistContext@@QAEXPBDAAV?$vector@JV?$allocator@J@std@@@std@@@Z` (home 0x005815D6, 188 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??1CIsThingAlive@NScript@@UAE@XZ` (home 0x00E241B0) in 0x00DE8370
  - `??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z` (home 0x0042AAB3) in 0x00E9E420
  - `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ` (home 0x007E70E0) in 0x00E9E420
  - `?insert@?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@` (home 0x00CD3CAE) in 0x00E9E420
  - `??0?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@ABVCCharString@@ABVCScriptGameResourceObjectScriptedThing` (home 0x00CD27C7) in 0x00E9E420
  - `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCha` (home 0x00CD3699) in 0x00E9E420
  - `??BCDefString@@QBE?AVCCharString@@XZ` (home 0x00415DD0) in 0x00ECE7F0
  - `?clear@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXXZ` (home 0x00485FE8) in 0x00F2D6E0
  - `??0CScriptDef@@QAE@XZ` (home 0x00F28F90) in 0x00F2D6E0

## 3. Open work

- 0x007DB280, 0x008F1CD0, 0x008BEB40 and 0x0046642A have a dead line of the same kind for a function that their test does not need to watch. They stay as they are; the lines go when the rows get their next test.
- 0x0070E8B0 has two names, as at HEAD: CAnimateThing::Update in its own row, UpdateFrameLogic in the calls of 0x0077D190 and 0x007F8E20. This kit does not touch those two rows.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 26.
- Behaviour tests (`logs/kit_tests.log`): 26 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 26 rows pass, 0 stop.
- Call targets (step 4c): C_TESTS_3: 3753 references, 0 BAD, 0 BAD VALUE, 16 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_TESTS_3: 26 rows read, 1200 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 26 row objects, 0 clashes; 10 new self names, 1 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_TESTS_3 renamed homes 10 call sites 14 groups to look at 1
- Local classes (`local_models.py`): 0 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 1984 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** No home changes.
- Full gate, all steps, on this stage: GATES_PASS on 9585fb8450 (`logs/land_check.log`).

## Landing

- Queue subject: land: tests that watch malloc, strncmp, _ftol2, _purecall, operator new or operator delete now define them (26 rows, tests only)
- Body: Tests only: no source, header or name changes. The tests sent a function of the C library to a trap with an alternate linker name. The linker takes such a name only when nobody defines the function, and the C library does, so the traps never worked. The tests define the functions now.
