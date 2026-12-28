# C_MOVIE_6: two script functions with a movie on the shared classes

Account C link-first kit, two rows, 0x00D22880 and 0x00E96660, no header, one name. Both leave their own models of the script classes and use engine/CQ_BreakSiegeScript.h and engine/CV_HauntedHouseScript.h.

**On top.**

- **No exception and no differing copy.** The tables 0x0126008C, 0x01260EF4 and 0x0127094C of both rows, 0x012C2FF4 and 0x012C32F0 of 0x00D22880 and 0x01238C8C of 0x00E96660 have every slot of Fable.exe, and every pick-any copy has the bytes of its home.
- **Inline devices.** Both rows: the flags `/Og- /d2vol8` with `#pragma optimize("g", on)`, as in the landed 0x00D0FE80. The build setting that they stand for is not known. 0x00D22880 has `#pragma inline_depth(0)` at two declarations, 0x00E96660 at nine places; each is measured alone below and stands with its address in the `// Inline-budget:` lines.
- **Two fitted forms in 0x00E96660,** both allowed by the coordinator: a block round the body, and named locals for the strings of the two "_OFF" effects. Neither changes what the function does. FableWin.pdb has no such locals; effectName and boneName are FSE's names of the same parameters, and the source says "descriptive".
- **One inferred scope.** The movie stands in the one-member struct SpeechMovie of engine/CScriptGameResourceObjectMovieBase.h, as in the landed C_MOVIE_1.

## What was wrong

- **HEAD's text.** Each file had its own string, handle, movie, thing and script classes, ended the movie by hand and wrote a table of a made-up class CScriptGameResourceObjectBaseDtor in the place of 0x0126008C.
- **0x00E96660** read the position of the barrier through an accessor of its own, PosOrZero, and had the made-up name `?Main@CM_HeroInsideHouse@@QAEXXZ`.

## The device

VC7.1 has a second inliner that gives each function a budget and shares it out in the order of the calls. It runs when `/Og` is not on the command line and is switched on in the text. The value of `/d2vol` decides what it takes:

| value | 0x00D22880 (1711) | 0x00E96660 (1482) | deleting destructors of the movie and the handle (87) |
|---|---|---|---|
| 5 | 1807 | 1426 | 46 |
| 7 | equal | 1412 | 30, they call the destructor |
| **8** | **equal** | **equal** | **87, equal** |
| 9 | 2116 | 1538 | 87 |
| 10 | 1935 | 1538 | 87 |
| 12 | 2192 | 1538 | 87 |

**0x00D22880.**

- Fable.exe calls the handle's constructor 0x007E72A0 for both seh_hero (0x00D22C00, 0x00D22D4D) and expands it for seh_me (0x00D228D2). Without the pragma at the first the function has 1837 bytes, at the second 1729.
- FableWin.pdb has a local _Fail_Val of the empty class TRetVoid for the returns. With its empty Return() at each return the function has 1779 bytes, so the returns are plain. No instruction of Fable.exe tells the two apart.
- Without FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE it has 1787 bytes, without FABLE_RETAIL_SCOPED_MOVIE_PASS33 1694.

**0x00E96660.** Fable.exe expands ~CScriptThing once, in the first return (0x00E96780), and calls 0x004AA840 at every other place; it expands the null test of GetPos at all four. The size without the pragma at each place:

| place | what Fable.exe calls there | without |
|---|---|---|
| the return after the check at 0x00E96716 | ~CScriptThing at 0x00E96C1D | 1513 |
| CreatePhysicalBarrier | ~CScriptThing of the temporary at 0x00E968E8 | 1540 |
| the returns after 0x00E96950 and 0x00E96978 | the handle's destructor 0x007E74D0 at 0x00E96985, then the five things | 1762, 1765 |
| the returns after 0x00E96AA2 and 0x00E96AB9 | the five things, 0x00E96BF9 to 0x00E96C1D | 1772, 1765 |
| the two "_OFF" effects | ~CScriptThing of the temporary at 0x00E96B75 and 0x00E96BE0 | 1537, 1537 |
| the closing brace of the block | the five things | 1760 |

- **The block.** The pragma has to stand at the brace that ends the five things. At the brace of the function itself it works on the whole function: the movie's constructor and destructor and parts of the handle's become calls (1485 bytes).
- **The named strings.** A statement takes one inline_depth. With the pragma round the plain statement GetPos becomes a call as well (1470 bytes), without it the temporary's destructor is expanded (1589 bytes). With the position read in the line before, both are right. The order of the calls is that of Fable.exe: the strings first, then the null test, and the strings end after the effect.
- **CCountedPointer<CScriptThing>'s destructor** is a forced specialisation, as in the landed 0x00D0FE80 and 0x00D0EE70: Fable.exe expands it at 0x00E9678A. As a plain inline the function has 1446 bytes.
- Without FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE it has 1506 bytes; without FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31 the length stays, but the movie calls the constructor of CScriptGameResourceObjectBase, where Fable.exe calls CBaseObject's (0x00E969CF).
- Switches and includes that change nothing in the two functions were left out, each after a compile of its own.

## Names

0x00E96660 takes its name from Ego_r.pdb, FableWin.pdb and Ego_d.pdb: `?Main@CM_HeroInsideHouse@CV_HauntedHouseScript@NScript@@EAEXXZ`, slot 1 of the class table 0x012ECD20. 0x00D22880 has its name already. The locals are those of FableWin.pdb, but for speech, movie, effectName, boneName and position. Unwind rows of renamed parents: 0.

**Lines without a user.** `??4CHandlePImp@@QAEAAU0@ABU0@@Z` (reloc_bindings.tsv, 0x008AB1E0): in the landed objects only 0x00D29DB0 and 0x00D2A180 still refer to it, and C_MOVIE_2 takes both away; after both kits it has no user. The lines of the other three made-up names that leave these rows keep users outside the kit.

## Tests

- **Both rows have a new test that links the row's object;** at HEAD both were models without it. Every call on the game interface, the handles, the cast, the movie, the things and the script goes into a trace with its arguments. The trace of a whole run is compared as a text. Then the thread is ended at each of its checks in turn: the trace must stop there, and what was made and not ended is ended, the last one first.
- **Ends.** Each string, thing, handle, movie and cast is ended exactly once, at the address where it was made; each counted block with one reference drops its data once and is freed once, one with two keeps one.
- **The cases.** 0x00D22880: five, with the hero let in or the end begun first, a refusal, a walk with and without a talk, a hut with and without a position, the two scenes, and no scene. 0x00E96660: three, with 0 to 2 rounds of the first wait, 0 to 3 refusals, a cellar door open or not, and a barrier with and without a position.
- **Control.** In the object one instruction at a time was changed and the test linked with it. Of 125 changed objects of 0x00D22880 119 fail, of 90 of 0x00E96660 83 fail. The thirteen that pass are all `push 1` for a bool argument, which the change makes a 5: that is true as well.

## Proof

- **Bytes.** Both rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 2 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the row uses.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** No home changes its selection.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 2 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Call targets (step 4c).** 180 references read, 0 to a wrong address or value. Both rows call the map constructor 0x00CDBF70 by its own name, as their objects at HEAD do, where another row of HEAD calls it by the name of its tree; the bytes are equal and HEAD has both names. The check lists 0x00E96660 as new here only because the row has a new name.
- **Things (ROWDATA).** 2 rows read, 29 constants, strings and tables compared, 0 differ.
- **Local models.** local_models.py: 2 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 1 addresses that got a name: 1 end as agree_pdb.

**NONAME lines** (calls to a name without a home, in the object of the row): none.

**Signature check** (pdb_sig_check.py): 0 names with another signature than in the PDBs.

**LEFT.tsv.** No line: the build proved all 2 rows that have a HEAD object.

**Not checked.** The game was not run.

## Open work

- None in these rows.

**Gate.** The full gate passed on FullDecomp-C 515dbdbbd7; stage sha cdb0a35a2395e1e61c5d66da9c95a172f3dece5a.

## Landing

- Queue subject: land: two scripts of the siege and the haunted house use the shared classes and write the real tables
- Body: 2 rows. 0x00D22880 and 0x00E96660 leave their own script classes for the shared headers; their objects write the real tables 0x0126008C, 0x01260EF4 and 0x0127094C and no copy that differs from its home. 0x00E96660 takes its PDB name. Both have a test on the row's object.
