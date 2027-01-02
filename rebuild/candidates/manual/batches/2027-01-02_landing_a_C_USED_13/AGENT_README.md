# C_USED_13: five pairs of functions stand in one unit each, and our own copies that differed are equal

17 rows change their source and the shared header engine/CTCNoise.h gets one switch, off by default. The builder proves 26 rows on 76bd208090, nine of them with unchanged files: 0x00749A50, 0x005F519F and 0x00E1DA20 are thin rows of changed units, and 0x00744FB0, 0x007461C0, 0x00749860, 0x00749880, 0x007498E0 and 0x006A81F0 read the changed header. No compiler flag changes. Five test files change.

## The fault

Each of these files had a copy of a function that has its own file. The copy differed from Fable.exe, so a link could take the wrong one. All were read in full: as far as they can be reached they do the same work as Fable.exe, so nothing in the game goes wrong today.

| Row | What was wrong | Now |
|---|---|---|
| 0x0056F497, 0x0056F4A1, 0x0056F4B0 | own copy of `ResetExperienceSpendValues` 0x0056F03D, used | thin rows of 0x0056F03D |
| 0x00749A70 | own constructor of `CTCNoise`, only to get the destructor | thin row of 0x00749810 |
| 0x00D259A0 | own copy of `SetDragonState` 0x00D258C0 | thin row of 0x00D258C0 |
| 0x00E1DA40 | own copy of the constructor 0x00E1A800 | its unit; 0x00E1A800 is a thin row of it |
| 0x00F29530 | own constructor 0x00F28F90 | thin row of 0x00F2A250, whose file does not change |
| 0x00F2D6E0 | the same constructor | two existing switches, and it is equal |
| 0x005F4C8F | own copy of `ConstructExpressionCategoryList` 0x005F3F7B, one byte, and of `LowerBound` 0x0040F020 | both equal |
| 0x0075BC40, 0x00971530 | own model of the area search, with a differing growth function 0x00436AC0 | the template of engine/CThingSearchTools.h |
| 0x00521240 | a shortened growth function 0x00436AC0, used. It had to follow, as the two rows above now use the pick-any form | the statements of STLport, equal |
| 0x009945E0 | a local colour class whose default constructor set four bytes first | engine/CRGBColour.h |

0x00749810, 0x0056F03D and 0x00D258C0 use the class of their shared header in place of a local one.

logs/ownlink_unit.log counts 14 lines of double definitions at the head (the closing line included) and none now.

## Evidence that the pairs belong together

Object of both functions in FableWin.pdb:

| Unit | With it | Object | Source lines |
|---|---|---|---|
| 0x0056F03D | 0x0056F497, 0x0056F4A1, 0x0056F4B0 | tc_inventory_experience.obj | .cpp 1452 to 1474; the three 1018 to 1030 and 1257 to 1261 |
| 0x00749810 | 0x00749A70 | tc_noise.obj | constructor tc_noise.cpp 15, destructor none |
| 0x00D258C0 | 0x00D259A0 | register_scripts.obj | q_dragonbossfight.hpp 204 to 230 and 376 to 381 |
| 0x00E1DA40 | 0x00E1A800 | register_scripts.obj | constructor q_wizardbattle.hpp 17, destructor none |
| 0x00F2A250 | 0x00F29530 | register_defs.obj | `Transfer` script_def.hpp 1540 to 2663, destructor none |

- **No source lines** means that the compiler wrote the function: that holds for the destructors, and for the constructor 0x00F28F90 as well.
- **Statement forms** of 0x00D258C0 (the state is read from the member at each test) and 0x009945E0 (four bytes read, then `CRGBColour(colour[2], colour[1], colour[0], colour[3])`, lib_data_stream.cpp 413 to 417) are those that FableWin.exe shows.
- **Jump table** of the old copy in 0x00D259A0: it leads to the same four arms for states 0 to 3 as 0x00D258C0.
- **0x0075BC40 and 0x00971530:** logs/search_trials.txt has both trials. With only the vector replaced the own functions changed; with the shared template they are equal.
- **0x0056F4B0** needs the line in size_stretch.tsv that stands at the head. Its alignment in the object goes from 16 to 1, and it stands at a multiple of 16 in Fable.exe.

## The header

`FABLE_RETAIL_CTCNOISE_IMPLICIT_DTOR` in engine/CTCNoise.h leaves the destructor undeclared, so the compiler writes it. Only 0x00749810 sets it. logs/header_proof.tsv: the objects of all 14 rows that read the header, also through other headers, are the same with the old and the new header. Eight of them are rows of the kit. For the other six (0x00749800, 0x007498D0, 0x007499C0, 0x007499E0, 0x00838580, 0x008385B0) the builder found the text after the preprocessor unchanged, so it did not take them in.

## Still different, or still double

- **Local classes in 0x00521240:** `CASuspendableProcess`, `CPersistContext`, `CLevelLoader` and `CThingManager` are still local there, as before, though shared headers exist.
- **`HasTC` 0x004118C0 in 0x005F4C8F:** differs as before in 4 bytes. FABLE_RETAIL_CTHING_HASTC_FORCEINLINE does not cure it (the copy is still written) and FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27 breaks the row's own function. It is in LEFT.tsv. 0x005F3F7B stays out of the kit for the same reason, so `ConstructExpressionCategoryList` is still strong in two units, equal in both.
- **`less<CCharString>` 0x0042AAB3 in 0x00521240:** differs as before; the same results in the emulator. In LEFT.tsv.
- **`clear` and `TransferVector<float>` in 0x00F2D6E0:** differ as before.
- **Constructor 0x00F28F90:** in 0x00F2A250 and 0x00F2D6E0, equal in both.
- **0x00E1DA40** keeps its local class with the three virtual functions, which engine/CQ_WizardBattleScript.h does not declare.

## Tests

- **0x0056F497, 0x0056F4A1, 0x0056F4B0:** each test had empty stand-ins for the two other functions. The row's object has the real ones now, so the stand-ins are gone. Nothing else changes. With one instruction of the object changed at a time, 48 of 54 changes are rejected; the other six are the loop limits 120 and 240 raised to 121 and 241, which changes nothing at steps of 12.
- **0x00F2D6E0:** eleven more names of functions that the test never calls; calling one ends the test with an error, as for the names there already.
- **0x00521240:** the test only ran a model. It now also runs the row's own object, with its growth function and its search in the set, over nine cases. Of 170 changes to the object 145 are rejected. logs/changes_00521240.tsv has them all. The other 25:
  - 16 cannot be seen with streams of this size: comparisons with 2 GB, and jumps on the upper half of a position, which is always 0. One of the 16 is the test whether four bytes are left in the chunk, compared with five.
  - 7 change nothing when a thing is added at the end of the list, or only ask for more memory than needed or leave some unreleased.
  - 1 is an instruction that only fills space.
  - 1 is a real gap: the length -1 that the progress text is made with. The model of the string does not look at it.
- **The tests of 0x00521240 and 0x00F2D6E0 pass with the head's objects too,** measured: the functions did the same work before. The three inventory tests do not link with the head's objects, which lack the other two functions.
- All other tests are unchanged.

## Checks

```
build: 26 rows proven, 0 renames, 19 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 26 row objects, 241 self hits compiled, 0 clashes, 11 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_USED_13: 26 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=14; gained 0
CALLTARGETS C_USED_13: 2811 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 29 / 29 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_USED_13 26 rows, 0 not PASS
PKGATE C_USED_13 PASS
KIT_C_USED_13_PRECHECK_PASS
```

- home_change.py --report: 26 rows measured, none changes from strong to pick-any or back.
- logs/copies.txt has every function of the objects that changed or is not equal to its home.
- Stage hash 22b15743caf0def43685352fa45e58257e89579c (23 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: five pairs of functions stand in one file each, and copies that differed are equal`
- Body: `The inventory experience, noise, dragon fight, wizard battle and script definition functions had second copies of functions from the same original file, some of them different from Fable.exe. Each pair is one unit now. The thing search, entity loader, colour reader and ability inventory rows use the real statements, so their copies are equal too. The entity loader's test runs its own object.`
