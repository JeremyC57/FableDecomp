# C_EMPTYSCRIPT_1: three Main functions of the empty personal script without hidden compiler flags, 3 rows

Account C link-first kit, from the open tables. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Scaffolding, not retail:** helpers in an unnamed namespace, each constructing one class, so that the compiler writes its table and its Main: seven in the file of 0x00EF87D0, one in that of 0x00EF4320. Both places are marked. Nothing calls them.
- **CUndeadFellow's text stands twice in the header**, once at each place; the reason is below.
- **One used copy stays wrong as at HEAD (open work)**: the deleting destructor of CIsThingAlive 0x00CDF160 in 0x00EF4320.
- **Two catalog flag lines change**, both to the plain flags.
- **All three rows go from strong to pick-any** (HOME_CHANGE.tsv). Each Main stands in the class text. FableWin.pdb has them in jonathan_test_scripts.hpp: CMeanBandit on lines 1430-1448, CLookAtMe1 on 796-811, CUndeadFellow on 1521-1540.

## 1. What changes

3 rows. No function takes another name. Shared headers: 1 edited, 0 new; see below.


**Not a plain rename.** 0x00EF87D0 needed `/Og- /d2vol8`, `#pragma optimize("g", on)` and inline_depth at five places, 0x00EF4320 the hidden flag `/d2inlT28`, and the objects of all three held a wrong deleting destructor of CIsThingAlive.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01231710 | `CBaseClass` | 1 | 1 | 0 | 1 | 0 | 0x00EF4320 0x00EF5CB0 0x00EF87D0 |
| 0x01238C8C | `CScriptThing` | 79 | 79 | 0, 1 | 79 | 0 | 0x00EF4320 0x00EF5CB0 0x00EF87D0 |
| 0x0126008C | `CScriptGameResourceObjectBase` | 2 | 2 | 0 | 2 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x01260EF4 | `CScriptGameResourceObjectMovieBase` | 2 | - | - | 2 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x0127094C | `CScriptGameResourceObjectScriptedThingBase` | 30 | 30 | 0 | 30 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x012C2EEC | `?$CLevelScriptBase@VCQ_SunnyvaleMasterData@NScript@@` | 5 | - | - | 5 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x012C3224 | `CEntityScriptBase` | 7 | - | - | 7 | 0 | 0x00EF4320 0x00EF5CB0 0x00EF87D0 |
| 0x012E12E0 | `NScript::CQR_EscortTraderScript` | 5 | - | - | 5 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x012E151C | `NScript::CQR_EscortTraderScript::CTraderToEscort` | 7 | - | - | 7 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x012E1554 | `NScript::CQR_EscortTraderScript::CAttackingBandit` | 7 | - | - | 7 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x012F60F0 | `NScript::CPersonalScript_EmptyScript::CBanditWalker` | 7 | - | - | 7 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x012F610C | `NScript::CPersonalScript_EmptyScript::CLookAtMe1` | 7 | - | - | 7 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x012F6188 | `NScript::CPersonalScript_EmptyScript::CCinemaMan` | 7 | - | - | 7 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x012F6488 | `NScript::CPersonalScript_EmptyScript::CMeanBandit` | 7 | - | - | 7 | 0 | 0x00EF4320 |
| 0x012F64FC | `NScript::CPersonalScript_EmptyScript::CUndeadFellow` | 7 | - | - | 7 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x012F6628 | `?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript` | 3 | 3 | 0 | 3 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x012F6780 | `?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript` | 3 | - | - | 3 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x012F678C | `?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript` | 3 | - | - | 3 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x012F6798 | `?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript` | 3 | - | - | 3 | 0 | 0x00EF5CB0 0x00EF87D0 |
| 0x012F6888 | `?$CSpawnedFunc1@VCPersonalScript_EmptyScript@NScript@@VCScriptThing@@` | 7 | 7 | 0 | 7 | 0 | 0x00EF5CB0 0x00EF87D0 |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CPersonalScript_EmptyScript.h | FABLE_RETAIL_LOOKATME1_ORIGINAL_BODY | constructor and Main of CLookAtMe1 in the class | 0x00EF87D0 |
| engine/CPersonalScript_EmptyScript.h | FABLE_RETAIL_MEANBANDIT_ORIGINAL_BODY | constructor and Main of CMeanBandit in the class, OnInterrupted declared | 0x00EF4320 |
| engine/CPersonalScript_EmptyScript.h | FABLE_RETAIL_UNDEADFELLOW_ORIGINAL_BODY | constructor and Main of CUndeadFellow in the class, and the class behind CCinemaMan | 0x00EF87D0 |

**Flags.** Two catalog lines change (CATALOG_EDITS.tsv):

| Row | Flags at HEAD | Flags now |
|---|---|---|
| 0x00EF87D0 | `/O2 /Oy /W3 /Og- /d2vol8` | `/O2 /Oy /W3` |
| 0x00EF4320 | `/O2 /Oy /W3 /d2inlT28` | `/O2 /Oy /W3` |

The six Inline-budget lines and the pragmas of 0x00EF87D0 are gone too. 0x00EF5CB0 has no flags of its own.

**Header: engine/CPersonalScript_EmptyScript.h, only added lines.** Each of the three classes has a switch of its own (FABLE_RETAIL_UNDEADFELLOW_ORIGINAL_BODY, FABLE_RETAIL_LOOKATME1_ORIGINAL_BODY, FABLE_RETAIL_MEANBANDIT_ORIGINAL_BODY). With it the class has its constructor and its Main in the class text; without it every reader sees HEAD's text. The other 23 sources that read the header get the same text as before.

- CUndeadFellow's text stands twice in the header: without the switch at HEAD's place, with it behind CCinemaMan. Before CCinemaMan the compiler writes the shared predicate functions in another order, and this Main has 983 bytes instead of 1003. Moving HEAD's text would have changed what other rows read.
- GetParentScript is only declared in the three classes, as at HEAD. Its bodies stay in the rows 0x00EF42B0, 0x00EF1CF0 and 0x00EF4860, which define it strongly.
- CMeanBandit declares OnInterrupted under its switch: slot 6 of its table 0x012F6488 is 0x00EF42D0 in Fable.exe, and FableWin.pdb has the function on lines 1451-1456. HEAD's text without the switch does not have it; that is open work for the other readers.

**The unit of 0x00EF87D0.** FableWin.pdb has all these classes in register_scripts.obj. VC7.1 writes the shared predicate functions by who asks for them first, so the file has the classes that come before CUndeadFellow there. 0x00EF5CB0 is a thin row of this file.

**Each helper of 0x00EF87D0 is needed**, measured by leaving one out (goal: Main 1003 bytes, no wrong copy):

| Left out | What comes out |
|---|---|
| the escort script | CTraderToEscort::Main 14596 (home 14510) |
| CAttackingBandit | deleting destructor of CIsThingAlive 30 (45), CTraderToEscort::Main 14414 |
| CBanditWalker | deleting destructor of the three-term CPredicate_And 75 (53) |
| CCinemaMan | CUndeadFellow::Main 983 |

**Forms tried, in short.**

- 0x00EF87D0 in the file of 0x00EF5FF0, plain flags: Main 951 with the body in the class, 983 with the copy constructor of CScriptThing in sight, 1003 with the class behind CCinemaMan as well. There the five Alloc functions came out with 155 bytes for 145. In a file of its own with the helpers no Alloc is written, and nothing is wrong.
- 0x00EF4320: 464 without the `for` macro around the header, 431 with ~CIsThingAlive in sight (11 orders of helpers and 3 of classes make no difference), 420 with the destructor only declared (home 0x00E241B0).
- The `for` macro: FableWin.exe tests a constant and jumps over the loop at the head of CMeanBandit::Main (0x03AF3CA0) and of CLookAtMe1::Main (0x03AEB110).
- 0x00EF4B40 CTestPerson::Main does not come out without `/d2inlT36` (1368 and 1241 bytes): Fable.exe calls the constructor 0x007E72A0 for the handle of the hero, and here it is expanded. The row stays as it is and is not in the kit.

**One used copy differs from its home, the same as at HEAD (open work):** the deleting destructor of CIsThingAlive 0x00CDF160 in 0x00EF4320, 30 bytes for 45. The class table of CIsThingAlive in that object uses it. It calls ~CIsThingAlive instead of having it expanded, because the destructor must not be in sight in this file, see above. The other four wrong copies of HEAD's three objects are gone: this destructor in 0x00EF5CB0 and 0x00EF87D0, that of the three-term CPredicate_And 0x00EF5B80 in 0x00EF87D0, and that of CScriptThing 0x004AB170 in 0x00EF4320.

**Tests.** All three tests link the row's own object.

- **0x00EF4320** is written anew; HEAD's test ran a model of the function. It runs ten ways out, one at each question whether the thread ends, and three courses of the hero's clothes. Each run is compared as one line.
- **0x00EF87D0** keeps HEAD's nine runs. The predicates are the ones of the object now: their tables, what each part holds, and that all of them have ended before the first frame.
- **0x00EF5CB0** keeps HEAD's runs and is stricter: it checks how many calls have happened at each question whether the script ends. Without that, two controls that take out such a question passed. The predicate is the one of the object.

Functions of the other scripts in the objects are stand-ins that end the test when they are called. 36 controls, each with one error in the function (13, 12 and 11): all fail their test.

**Comments.** The heads of the three files name the plain flags, the unit and why a class or a destructor stands where it does.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00EF4320.
- Slot names against the homes: all 499 slots of the 23 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row; the pure slots of CPredicateBase and CEntityScriptBase hold __purecall).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00EF4320: `??_GCIsThingAlive@NScript@@UAEPAXI@Z` (home 0x00CDF160, 30 bytes)

## 3. Open work

- The class CMeanBandit without the switch has no OnInterrupted, as at HEAD.
- 0x00EF4B40 keeps `/d2inlT36` and the two wrong copies it has at HEAD.
- The used copy of 0x00CDF160 in 0x00EF4320.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 3.
- Behaviour tests (`logs/kit_tests.log`): 3 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 3 rows pass, 0 stop.
- Call targets (step 4c): C_EMPTYSCRIPT_1: 125 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_EMPTYSCRIPT_1: 3 rows read, 10 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 3 row objects, 0 clashes; 3 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_EMPTYSCRIPT_1 renamed homes 0 call sites 0 groups to look at 0
- Local classes (`local_models.py`): 3 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 406 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 3 homes, 0x00EF4320, 0x00EF5CB0, 0x00EF87D0, go from strong to pick-any: 3 with the reason in HOME_CHANGE.tsv (0x00EF4320, 0x00EF5CB0, 0x00EF87D0).
- Full gate, all steps, on this stage: GATES_PASS on 134d30d1f5 (`logs/land_check.log`).

## Landing

- Queue subject: land: three entity scripts of the empty personal script come out with plain compiler flags (3 rows)
- Body: CUndeadFellow::Main, CLookAtMe1::Main and CMeanBandit::Main of NScript::CPersonalScript_EmptyScript stand as real function bodies in the shared header, behind one switch each, and compile to the bytes of Fable.exe with plain /O2 /Oy. The hidden flags /Og- /d2vol8 and /d2inlT28, one optimize pragma and five inline_depth places are gone. Four wrong copies of deleting destructors are gone with them.
