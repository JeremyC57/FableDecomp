# C_MOVIE_2: two script functions with a movie on the shared classes

Account C link-first kit, two rows, 0x00D29DB0 and 0x00D2A180, one header, no name. Both leave their own models of the script classes and use engine/CQ_EndGameScript.h.

**On top.**

- **No exception and no differing copy.** Both objects write the class tables 0x0126008C and 0x01260EF4 with both slots of Fable.exe, and the deleting destructors 0x006E70A0 and 0x006E7BD0 with the bytes of their homes.
- **One inline device per row:** the flags `/Og- /d2vol8` with `#pragma optimize("g", on)`, named in the `// Inline-budget:` line. The build setting that they stand for is not known. The landed rows 0x00D0FE80, 0x00E19560, 0x00D0EE70, 0x00D109F0 and 0x00D246C0 have the same device.
- **One inferred scope.** The movie stands in a struct with one member, as in the landed 0x00D0FE80. FableWin.pdb names the movie speech_movie and has no such struct; the order of the cleanup in Fable.exe asks for it. The struct SpeechMovie is in engine/CScriptGameResourceObjectMovieBase.h behind the new switch FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_SPEECH_SCOPE, with its reason and "descriptive" in the comment. C_MOVIE_1 brings the same six lines; whichever kit lands second finds them there.
- **Header proof.** The preprocessed text of the 352 landed rows that read engine/CScriptGameResourceObjectMovieBase.h was compared before and after: 0 differ. Only the two rows of the kit set the switch.

## What was wrong

- **HEAD's text.** Each file had its own CBaseObject, handle, movie and script classes, ended the movie by hand and wrote a table of a made-up class CScriptGameResourceObjectBaseDtor in the place of 0x0126008C, one slot long.
- **Why the plain form does not do it.** With the shared classes and the plain flags, VC7.1 either expands the release of the movie's counted pointer, which Fable.exe calls (0x00D2A09F, 0x00D2A436), or it writes the deleting destructor of the movie base with 46 bytes for 87.

## The device

VC7.1 has a second inliner that gives each function a budget and shares it out in the order of the calls. It runs when `/Og` is not on the command line and is switched on in the text. The value of `/d2vol` decides what it takes:

| value | own function | deleting destructor 0x006E7BD0 |
|---|---|---|
| 7 | equal | 30 bytes, it calls the destructor |
| **8**, 9 | **equal** | **87 bytes, equal** |
| 10 | 0x00D29DB0 946 bytes for 963, 0x00D2A180 1576 for 1592: the movie's destructor is a call | 87 bytes, equal |
| 12 | 1031 and 1661 bytes | 87 bytes, equal |

- **FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE** keeps the constructor of the cast map a call, as Fable.exe has it. Without it the functions have 1007 and 1624 bytes.
- **FABLE_RETAIL_SCOPED_MOVIE_PASS33** keeps the release of the movie a call. Without it they have 946 and 1576 bytes.
- Switches that change nothing in the object were left out, each after a compile of its own.

## Names

No name changes. Both names stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. The locals _Fail_Val, Marker, seh_hero, mymap, speech_movie and PauseMyEntitiesPlease are those of FableWin.pdb. `speech`, `movie` and SpeechMovie are not.

**Lines without a user.** None. The four binding lines of the names that leave (??4CHandlePImp, ??1CMovieImpPointer, ??1CBaseObjectDtor and ??_7CScriptGameResourceObjectBaseDtor) have users outside the kit and stay.

## Tests

- **Both rows have a new test that links the row's object;** at HEAD both were models. Every call on the game interface, the handle, the cast, the movie and the script goes into a trace with its arguments. The trace of a whole run is compared as a text; then the thread is ended at each of its checks in turn, the trace must stop there, and each string, handle, thing, cast and movie must be ended exactly once. The flags of the quest and of the master data are compared after every run.
- **The cases** take in the waits (hero near, hero free, item used, item owned, info clicked) with 0 to 3 rounds, a handle that is valid before, a movie with one and with two references, and the branches where the scene was already played.
- **Control.** In the object one instruction at a time was changed and the test linked with it. Of 72 changed objects of 0x00D29DB0 68 fail, of 113 of 0x00D2A180 106 fail. The eleven that pass are all `push 1` for a bool argument, which the change makes a 5: that is true as well.

## Proof

- **Bytes.** Both rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 2 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the row uses.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** No home changes its selection.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 2 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Call targets (step 4c).** 147 references read, 0 to a wrong address or value. Two of them name the map constructor 0x00CDBF70 by its own name, where another row of HEAD calls it by the name of its tree; the bytes are equal and HEAD has both names.
- **Things (ROWDATA).** 2 rows read, 27 constants, strings and tables compared, 0 differ.
- **Local models.** local_models.py: 2 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv is empty.

**NONAME lines** (calls to a name without a home, in the object of the row): none.

**Signature check** (pdb_sig_check.py): 0 names with another signature than in the PDBs.

**LEFT.tsv.** No line: the build proved all 2 rows that have a HEAD object.

**Not checked.** The game was not run.

## Open work

- None in these rows.

## Landing

- Queue subject: land: two scripts of the Hook Coast quest use the shared classes and write the real movie tables
- Body: 2 rows. 0x00D29DB0 and 0x00D2A180 leave their own script classes for the shared headers; their objects write both slots of 0x0126008C and 0x01260EF4 and no copy that differs from its home. Both have a test on the row's object.
