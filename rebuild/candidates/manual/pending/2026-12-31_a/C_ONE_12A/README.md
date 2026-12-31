# C_ONE_12A: ten addresses of sound, frame rate, minion and string data keep one name each

First part of C_ONE_12. 44 rows (42 of them bind one of the ten addresses under a wrong name, four of these in helper copies or in an included source); 44 rows proven by the builder with the owners it adds. No own function changes a byte or a call target, no own name changes. One shared header changes (engine/CTCTrophy.h, two lines of an existing block), no new flag for the compiler, no new inline control, no new row, no home that changes. No asm, no volatile.

**On top: exceptions, open work and what needs reading**

- **One name rests on description only: `INVALID_SAMPLE_ID` at 0x0129D25C** (33 of the rows). Everything else is in the PDBs. Basis:
  - The address is read-only data, value 0xFFFFFFFF. `CTCWife::CurrentSexCutsceneSampleID` (unsigned long in the type records of Ego_r.pdb) is set from it and compared with it, and the functions of CTCSoundPlayer that return a sample return it when nothing plays.
  - Searched without a hit: Ego_r.pdb, FableWin.pdb, Ego_d.pdb, the GameCODA SDK, refs/. In ego_r.exe and FableWin.exe these sound functions return the plain number -1.
  - The spelling is not new: rows on the head already bind it (reloc_bindings.tsv, 0x006D1E30). The two others, `?g_InvalidSoundHandle@@3KA` and `@@3KB`, go. The first of them says "writable", which read-only data is not.
- **Two rows held an old name only in unused helper copies, and one shared header changes for it.**
  - 0x006DE080 has a copy of `CTCTrophy::PlaySoundW` whose body stands in engine/CTCTrophy.h, block FABLE_RETAIL_CTCTROPHY_PLAYSOUND_BODY_PASS26. There the declaration and the return change from `g_InvalidSoundHandle` to `INVALID_SAMPLE_ID`: existing lines change, none is added. 0x006DE080 is the only file that sets the switch. Header proof by the builder: 26 includers read, the text after preprocessing differs in 1 (0x006DE080).
  - 0x00859040 has copies of members of CCharString that count in 0x013BD800; they now say `CCharString::NoStrings`.
  - 0x007A4090 includes the source of 0x007A09B0 and has no text of its own.
- **OPEN, left as they are:** 0x0066B280 0x008EFF40 0x008F0080 (`g_InvalidSoundHandle`), 0x00639A90 0x006D6870 0x006D6EA0 0x008AF780 0x008AFC40 0x00919440 0x00919510 (`g_framesPerSecond` or `g_FramesPerSecond`) and fable_string.h (`g_CCharStringInstanceCount_013BD800`) still declare an old name that nothing in them uses. Several other rows mention old names in comments. No object holds them.
- **Four rows now call the original's accessor: 0x0057CB7E 0x006D8580 0x0075AEC0 0x008C6DB0.** They read the frame rate through `CMainGameComponent::GetConstantFPS()` of the shared engine/CMainGameComponent.h (existing switch FABLE_RETAIL_CMAINGAMECOMPONENT) in place of a stand-in variable. FableWin.exe calls that accessor at each of these places. Their texts changed by hand, so these are the four to read first.
  - Each object gets a copy of the accessor, 6 bytes, `mov eax,[ConstantFPS]; ret`. It has no home in Fable.exe that could be found (too short to search). It is equal, bytes and target, in all 504 landed objects outside the kit that have it (logs/COPY_FULL.tsv; 52,441 objects read).
- **0x0137CBD8 is `pints_per_hour`, a static inside `CTCHeroStats::ProcessDrunkenness` (0x0057CB7E).** It is written as a static of that function; the row still equals Fable.exe.
  - Both PDBs have the record (S_LDATA32): Ego_r.pdb 0x01202728, FableWin.pdb 0x04A4CA80. The value is 1.0 in ego_r.exe, FableWin.exe and Fable.exe, and it is read at the same place of the function in all three.
  - rebuild/oracles/local_statics.tsv lists it for that function. The descriptive line of `g_DrunkennessSoberRate` goes.
- **0x0138CB98, 9C, A0, A4 are MIN_ and MAX_FRAMES_TILL_START and MIN_ and MAX_FRAMES_TILL_REPEAT,** four longs in the unnamed namespace of the file of `CAIStateGroupMinionGuardBribed::Update` (0x00929B10). They are publics of the PDBs; the same function reads them in FableWin.exe, and the values 5, 10, 120, 240 are equal in ego_r.exe, FableWin.exe and Fable.exe. The four descriptive lines `g_BribedWhistle…` go. The hash in the compiled spelling depends on the path of the source file, so it is not the hash of the PDB.
- **The other four are publics in all three PDBs:** 0x01375550 `CMainGameComponent::ConstantFPS`, 0x0137E974 `CTCSoundPlayer::EnableCriteriaSounds`, 0x013BD800 `CCharString::NoStrings`, 0x013CB530 `GFastArcCosTable`.
- **OPEN WORK, 34 rows are in MODEL_TESTS.tsv and keep HEAD's test.** In all 34 the object is HEAD's byte for byte apart from symbol names. These tests pass, but they hold their own copy of the function, so they are not evidence for the row.
- **10 tests link the row's own object.** New: 0x0057CB7E 0x006D8580 0x0075AEC0 0x008C6DB0. HEAD's, with the new names only: 0x006DDCD0 0x006DE280 0x006DE8C0 0x007A0400 0x0099EBF0. HEAD's, unchanged: 0x0099ED10.
- **Wrong variants: 29 over the four new tests, all 29 fail** (logs/WRONG_VARIANTS.txt).
- **Rows without a wrong name of their own, or without a text of their own:** 0x0066BC10 and 0x006DE280 hold the source of 0x0066BD00 0x0066BDF0 and of 0x006DDCD0 0x006DE8C0, which include it and have no text of their own. 0x004564B1 was claimed for this part by mistake: it binds none of the ten addresses and is not in the kit.

## How the callers were found

- All references in the code of Fable.exe to the addresses of C_ONE_12 were read: 1,337, in 823 rows. 790 objects of these rows were compiled at 59a8f3bb27 and the names read by relocation (logs/exeref.py, logs/objneed.py). Every row was read except three, 0x00924C70 0x0096FCD0 0x0096FF10, whose compiled function could not be laid against Fable.exe; their texts call `GetConstantFPS()` and bind the right name.
- That search cannot see unused helper copies. For these, the symbol tables of the full object set of 4390cc42b0 (52,441 objects, newer ones where compiled) were read for every old spelling (logs/oldall.py), and today's sources and headers were searched for the old names of the ten addresses, comments left out. That gave 0x00859040 and 0x006DE080.

**CORRECTION:** an earlier message named 0x005697C0 0x0129BA40 0x00AA9600 as the three unread ones. That was a mistake; these refer to no address of C_ONE_12.

## Moves

EXPECTED_MOVES.tsv is changed by script (logs/expmoves.py), as in C_ONE_06B and 06C: the builder's predictor does not read the descriptive names. 10 moves: 9 to agree_pdb, 1 to agree_descriptive. The pre-check measures exactly these 10.

## Checks

Head `892a24b60c` (FullDecomp). Build, tests and pre-check ran on it. Stage hash (sha1 over path and sha1 of FILES.tsv): `babc82568e1ac4869fbb9c577a215eb7459d27b4`, 49 files, each equal to its hash.

Result lines as printed (logs/finish.log, logs/precheck.log):

```
strict leaf + headers: 44 / 44 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_ONE_12A 44 rows, 0 not PASS
OWNLINK C_ONE_12A: 44 owner objects: new rc=145 LNK2005/LNK1169 lines=15; HEAD rc=145 LNK2005/LNK1169 lines=15; gained 0
strong-definition pre-check: 44 row objects, 278 self hits compiled, 0 clashes, 16 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
CALLTARGETS C_ONE_12A: 904 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 7 objects, 0 bad
PKGATE C_ONE_12A PASS
vthead C_ONE_12A: 7 objects, 0 refused
56778 rows read; orphans: 0
KIT_C_ONE_12A_PRECHECK_PASS
```

The 7b line above links one object per row. With one object per unit, as the final link has them (logs/ownlink_unit.sh): `OWNLINK C_ONE_12A: 44 owner objects: new rc=145 LNK2005/LNK1169 lines=2; HEAD rc=145 LNK2005/LNK1169 lines=15; gained 0`.

## Not checked

- The full gate was not run (no DATUM_WITNESSES.tsv in the kit).
- The census was not run on the kit's texts, only on HEAD's texts of these rows.
- No test on the own object of the 34 rows above. The game was not run.

## Landing

- Queue subject: `land: sound, frame rate, minion and string data keep one name each`
- Body: `Ten data addresses that had several names take the name of the PDBs, one a descriptive name, and every caller uses it. Four rows read the frame rate through the original's accessor. No own function changes a byte.`
