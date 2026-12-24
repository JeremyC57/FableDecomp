# C_DISKFILE_1: the deleting destructor of CDiskFileWin32 gets its PDB name, and twelve differing copies of it go

Account C kit (builder CB3). 17 rows with a new text, and 0x0122A790, whose text stays (below). 0x004016B0 takes a new own name; twelve held a copy under that name that differs from it (0x009F6FC0 is the twelfth); 0x00415C10 is the constructor of the base class, whose copies come with the shared header; four rows are changed so that seven other objects hold no differing copy of that constructor. One shared header gets two add-only switches, off by default. No compiler flag changes.
The row was planned for C_OWNNAMES_1. It is a kit of its own because the name can only land together with the twelve cures.
Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at 95a9db6aa3, gated at e78e632373.

**Link order.** Seven landed objects held a short copy of `??0CAFile@@QAE@XZ` (12 bytes): 0x00401630 0x00415C30 0x0055D070 0x009A3460 0x009E97B0 0x01224100 0x0122A790. All seven copies equal the home 0x00415C10 (18 bytes) with this kit. Account A's seven lines that put 0x00415C10 first in `rebuild/oracles/link_order_first.tsv` can go: each of the seven. This kit does not edit that file.

**Rows that only include a file this kit edits.** Five: 0x00401630 and 0x00415C30 (they include 0x009A3460), 0x004192B0 (0x00415C10), 0x009F6FC0 (0x009F5BD0), 0x0122A790 (0x01224100). Their own text does not change, and neither does their own function (section 1, "Records"). Only 0x0122A790 has a line in one of the lists that carry a hash of the file (`datum_witnesses.tsv`, `einit_anchors.tsv`, `einit_thunks.tsv`).

**0x0122A790 is in the kit only for its witness line.** Its text does not change. It is the exit destructor of the static object `NProfileTimer::LogFile` and only includes the file of 0x01224100, the object's initializer, which this kit edits. `rebuild/oracles/datum_witnesses.tsv` has a line that says: the compiled `_$E2` of this row refers to the object at 0x013CA878. With it the tracker knows which object the nameless function belongs to. The line carries one hash over both files, so an edit of 0x01224100 opens it. `DATUM_WITNESSES.tsv` renews it, and only the hash is new. In the new object `_$E2` still binds `?LogFile@NProfileTimer@@3VCDiskFileWin32@@A`, at 0x013CA878; gate step 4w measures that again. The build tool takes only rows whose own text changed, so the lines for 0x0122A790 in `rows.txt`, `OWNERS.tsv`, `LEAFEQ.tsv` and `OPTION_S.tsv` were added by hand after the build. Account A allowed that for this row on 24 December (`docs/journal/2026-11/COORDINATION_LOG.md`, 13:28 UTC).

## 1. What changes, and why

**Problem.** 0x004016B0 was landed as a free helper with a made-up name:

| Row | Name at HEAD | Name now | PDB | Where the name stands in Fable.exe |
|---|---|---|---|---|
| 0x004016B0 | `?CDiskFileWin32_scalar_deleting_destructor@@YIPAXPAVCDiskFileWin32@@HI@Z` | `??_GCDiskFileWin32@@UAEPAXI@Z` | Ego_r, FableWin | slot 0 of the class table 0x0122D06C, type descriptor `.?AVCDiskFileWin32@@` |

The compiler puts a copy of this function into every object that has the class table. Twelve landed objects had a copy that is not Fable.exe's (51 bytes), in slot 0 of their table. With the name on 0x004016B0 a link could take one of them.

**0x004016B0.** The compiler writes the function itself, beside the class table. The unit has one helper that is not retail's, in an anonymous namespace: it runs the inline destructor of `engine/CDiskFileWin32.h`, which stores the table. It is never called.

**The twelve**

| Row | Function | Copy at HEAD | Now |
|---|---|---|---|
| 0x0099AD80 | `CDiskFileWin32` constructor (path) | made from a local class without destructor | 51 bytes, equal |
| 0x0099ADC0 | `CDiskFileWin32` copy constructor | the same | 51 bytes, equal |
| 0x0099AE00 | `CDiskFileWin32::Clone` | the same | 51 bytes, equal |
| 0x009CE8D0 | `CBankFile::BeginUpdateEntries` | the same | 51 bytes, equal |
| 0x009D1090 | `CBankFile::OpenFileReadOnly` | the same | 51 bytes, equal |
| 0x009D1160 | `CBankFile::OpenFileReadWrite` | the same | 51 bytes, equal |
| 0x009F5BD0 | `CInputManager` constructor | calls the destructor, which its local class only declared | 51 bytes, equal |
| 0x009F6FC0 | deleting destructor of `CInputManager` | the same (it includes the unit of 0x009F5BD0) | 51 bytes, equal |
| 0x00416953 | `CMainGameComponent::PostInit` | 31 bytes, compiled for size | no copy |
| 0x0047F58B | `CTCInGameMenu::AddRegionAndTimeInfo` | 28 bytes, compiled for size | no copy |
| 0x00597228 | `NUISystem::CFrontEndManager::AddRegionAndTimeInfo` | 28 bytes, compiled for size | no copy |
| 0x00598463 | `NUISystem::CFrontEndManager::RefreshAvailableSavedGamesForProfile` | 28 bytes, compiled for size | no copy |

- The first eight take `engine/CDiskFileWin32.h` in place of local classes of `CDiskFileWin32`, its bases and `CWideString`. The class table in their objects has all 16 slots now, with retail's function in each. 0x009CE8D0 calls `SetPosition` where its local class said `Seek`. 0x009D1090, 0x009D1160 and 0x009CE8D0 pass the names of `FileAccessType` where numbers stood. 0x0099AE00 returns the new object without a cast.
- 0x009F5BD0 had the header too, renamed to `DonorCDiskFileWin32` by a macro, only to compare the size. That goes; the header checks the size itself.
- The last four are compiled for size (`/O1`), so the compiler would always write a short copy. Fable.exe calls `~CDiskFileWin32` 0x00401630 out of line in each of them. They set the header's existing switch `FABLE_RETAIL_CDISKFILEWIN32_DTOR_DECL_ONLY`, which declares the destructor and leaves its text out. Nothing in the object stores the class table then, so table and copy are gone. The calls stay.

**0x00415C10**, `CAFile::CAFile()`. With the shared header the first eight objects hold a copy of this constructor, equal to it. Its home was a strong function, so a link would have found it defined twice. In Fable.exe it is an inline function: FableWin.pdb and Ego_d.pdb take it from main_game_component.obj, which has nothing to do with the class, and both constructors of `CDiskFileWin32` have it expanded (the calls of 0x0099A2F0 at 0x0099AD83 and 0x0099ADC3). The row takes the class from `engine/CAFile.h` now, where the compiler makes the constructor, in place of a local class. A helper that is not retail's, in an anonymous namespace, makes one `CDiskFileWin32`, so that the unit holds it; it is never called. The object's two class tables, `CAFile` 0x0122ECCC and `CDiskFileWin32` 0x0122D06C, have retail's function in every slot. The row was in account B's plan B_CALLERNAMES_5 (handed over to C); this text is new.

**The seven copies of `CAFile::CAFile()`.** With 0x00415C10 pick-any, a link may take the copy of any object, and these seven left out the store of the class table 0x0122ECCC. Nothing refers to them, but they do not run the same body as the home.

| Row | At HEAD | Now |
|---|---|---|
| 0x009A3460 | `FABLE_RETAIL_CAFILE_NOVTABLE`, which gives `CAFile` no class table | the line is gone. 0x00401630 and 0x00415C30 include this unit and follow |
| 0x0055D070 | the same switch | the line is gone |
| 0x01224100 | local classes, `CAFile` with `__declspec(novtable)` | `engine/CDiskFileWin32.h`. 0x0122A790 includes this unit and follows |
| 0x009E97B0 | local classes, the same | `engine/CMemoryFile.h` with `FABLE_RETAIL_MEMFILE_CONSTRUCTORS_PASS33`. Its copy of `??_GCMemoryFile@@UAEPAXI@Z`, which the class table 0x0122E0FC uses, equals 0x004120C0 now |

The switch was not needed: where VC7.1 expands the constructor, the store of the derived class's table follows at once and the first store is dropped. The own function of each of the seven is byte-equal and calls the same names as at HEAD.

**Header.** `engine/CDiskFileWin32.h`, two switches, off by default; 2,744 landed rows see it, directly or through the headers that include it, and the 2 whose preprocessed text changes (0x0099ADC0, 0x0099AE00) are in this kit.
- `FABLE_RETAIL_CDISKFILEWIN32_COPYCTOR_DECL`: declares the copy constructor 0x0099ADC0 (`??0CDiskFileWin32@@QAE@ABV0@@Z`, Ego_r and FableWin), for the row that defines it.
- `FABLE_RETAIL_CDISKFILEWIN32_COPYCTOR`: the same constructor inline, for `Clone` 0x0099AE00, where Fable.exe has it expanded after `operator new`.

**COMDAT selection.** The homes 0x004016B0 and 0x00415C10 go from strong to pick-any. All landed objects outside the two homes that define one of them (137 in gate step 6b, with the kit applied) hold a copy identical to the home. The deleting destructor 0x004016B0 becomes pick-any, which is what the compiler gives it. 0x00415C10 becomes pick-any too (`HOME_CHANGE.tsv`; the row is on the list in `home_change.py`), for the reasons above.

**Comments.** The `// Leaf:` line of 0x004016B0 has the new name. Those of 0x0099AD80, 0x0099ADC0 and 0x009F5BD0 had only the start of the name and have all of it now. 0x0099AE00 and 0x009CE8D0 had none and get one.

**Records.** `SELF_SYMBOLS.tsv` and `RENAME.tsv` carry the new name of 0x004016B0. No line in the catalog, the oracle lists or `descriptive_names.tsv` had the old one. Five landed rows have no text of their own and are not staged, because they include a unit of this kit: 0x009F6FC0 (0x009F5BD0), 0x004192B0 (0x00415C10), 0x00401630 and 0x00415C30 (0x009A3460), 0x0122A790 (0x01224100). Each was compiled with HEAD's text and with the new units, and every section but debug data was compared: the own function is the same in all five. In 0x009F6FC0, 0x00401630, 0x00415C30 and 0x0122A790 the copy of `CAFile::CAFile()` was the short one (12 bytes) and equals 0x00415C10 now; in 0x009F6FC0 the copy of `??_GCDiskFileWin32` was 30 bytes and has Fable.exe's 51 now. The class table of `CDiskFileWin32` is complete in 0x009F6FC0 as before and in 0x0122A790 now (8 bytes before, 64 now), that of `CAFile` in 0x004192B0 (4 bytes before, 64 now). No copy in the five objects differs from its landed function any more. 0x0122A790 is a row of the kit, so the checks below cover it; the other four are graded again by gate step 4 with the units they include.

## 2. Evidence

- The slot, the type descriptor and the 51 bytes were read from Fable.exe. Callees of 0x004016B0: `CDiskFileWin32::Close` 0x0099A920, `~CWideString` 0x0099B510, `~CBaseClassNonCopyable` 0x0099A300, `operator delete` 0x00BFE9BC.
- `pdb_sig_check.py` on `HAND.tsv`: 0 names with another PDB signature.
- The rows' own functions: bytes equal to Fable.exe in all 18; bytes, relocation places and called names equal to HEAD in all but 0x004016B0.
- **All landed copies of the two names.** Gate step 6b compiled every landed object that can hold `??_GCDiskFileWin32@@UAEPAXI@Z` or `??0CAFile@@QAE@XZ`, with the kit applied: 137 hold one of them, all 137 are pick-any copies identical to the home, 0 differ.
- Checks before the gate, with the kit applied at 38a84b98a1: pre-check: every step passes but the tracker, which reads 0x0122A790 as open there, because the pre-check leaves out step 4w; with step 4w run on the finished objects (1 line renewed) the tracker reads it as before (`agree_std`); step 4: 23 of 23 rows; step 4c: 555 references, 0 BAD, 3 stand-in names as at HEAD; step 4d: 18 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Class tables, gate step 6: 13 OK, 4 BETTER. `VT_GONE.tsv`: the class table of `CDiskFileWin32` leaves the objects of 00416953, 0047F58B, 00597228 and 00598463; 0x00401630 still emits it. Behaviour tests, `logs/kit_tests.log`: 18 rows, 0 not PASS.

## 3. Counts by list entry

- The open item of C_OWNNAMES_1, section 4: closed (1 name, 12 used copies).
- Tracker: 1 predicted move: `rtti_identified` to `agree_pdb` 0x004016B0 (`EXPECTED_MOVES.tsv`).

## 4. Not checked, and left out

- The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 36 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 25 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 11.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??$GetDefaultVal@VCCharString@@@CPersistContext@@KI?AVCCharString@@XZ` | 0x0040E1E0 | 2: 0x0047F58B 0x00597228 | 0x0047F58B 0x00597228 |
| `??$Transfer@J@CPersistContext@@QAEXPBDAAJ@Z` | 0x004110B0 | 2: 0x0047F58B 0x00597228 | none |
| `??$Transfer@M@CPersistContext@@QAEXPBDAAM@Z` | 0x004107E0 | 2: 0x0047F58B 0x00597228 | none |
| `??$Transfer@VC3DVector@@@CPersistContext@@QAEXPBDAAVC3DVector@@@Z` | 0x00485B44 | 2: 0x0047F58B 0x00597228 | 0x0047F58B 0x00597228 |
| `??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@@Z` | 0x00411010 | 2: 0x0047F58B 0x00597228 | 0x0047F58B 0x00597228 |
| `??$Transfer@VCWideString@@@CPersistContext@@QAEXPBDAAVCWideString@@@Z` | 0x00411060 | 2: 0x0047F58B 0x00597228 | 0x0047F58B 0x00597228 |
| `??$Transfer@_N@CPersistContext@@QAEXPBDAA_N@Z` | 0x004107C0 | 2: 0x0047F58B 0x00597228 | none |
| `??1?$_List_base@VCStringParserCommentBoundaries@@V?$allocator@VCStringParserCommentBoundaries@@@std@@@std@@QAE@XZ` | 0x004046B0 | 2: 0x0047F58B 0x00597228 | 0x0047F58B 0x00597228 |
| `??1?$list@VCStringParserCommentBoundaries@@V?$allocator@VCStringParserCommentBoundaries@@@std@@@std@@QAE@XZ` | 0x004046B0 | 2: 0x0047F58B 0x00597228 | none |
| `??_GCCharString@@QAEPAXI@Z` | 0x004133A0 | 2: 0x0047F58B 0x00597228 | none |
| `?_M_clear@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@IAEXXZ` | 0x00433040 | 2: 0x0047F58B 0x00597228 | 0x0047F58B 0x00597228 |
| `?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z` | 0x00440990 | 2: 0x0047F58B 0x00597228 | 0x0047F58B 0x00597228 |
| `?_M_insert_overflow@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@IAEXPAVCCharString@@ABV3@ABU__false_type@2@I_N@Z` | 0x00433530 | 2: 0x0047F58B 0x00597228 | 0x0047F58B 0x00597228 |
| `?erase@?$vector@EV?$allocator@E@std@@@std@@QAEPAEPAE0@Z` | 0x00485B18 | 2: 0x0047F58B 0x00597228 | 0x0047F58B 0x00597228 |
| `?push_back@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXABVCCharString@@@Z` | 0x0044BFF0 | 2: 0x0047F58B 0x00597228 | 0x0047F58B 0x00597228 |
| `??$?8GV?$char_traits@G@std@@V?$allocator@G@1@@std@@YA_NABV?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@0@0@Z` | 0x0040F0A0 | 1: 0x00598463 | 0x00598463 |
| `??0?$vector@V?$CCountedPointer@VCComponent@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@std@@QAE@ABV01@@Z` | 0x0059AE54 | 1: 0x00598463 | 0x00598463 |
| `??1?$vector@V?$CCountedPointer@VCComponent@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@std@@QAE@XZ` | 0x00535900 | 1: 0x00598463 | 0x00598463 |
| `??1?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@QAE@XZ` | 0x00412130 | 1: 0x00598463 | 0x00598463 |
| `??A?$map@W4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@U?$less@W4FRONTEND_SCREEN@@@std@@V?$allocator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@5@@std@@QAEAAPAVCComponent@NUISystem@@ABW4FRONTEND_SCREEN@@@Z` | 0x0059B5D7 | 1: 0x00598463 | 0x00598463 |
| `??_GCWideString@@QAEPAXI@Z` | 0x0040EC50 | 1: 0x00598463 | none |

## Landing
- Queue subject: `land: the deleting destructor of CDiskFileWin32 gets its PDB name, with the cure of twelve differing copies (C_DISKFILE_1)`
- Body: `0x004016B0 was landed as a free helper with a made-up name. It takes the name of both PDBs. Twelve landed objects held another copy under that name in their class table: eight take the class from its shared header and hold Fable.exe's 51 bytes now, four call the destructor out of line as retail does and hold no copy any more. The constructor of the base class, inline in retail, becomes pick-any with them. Seven other objects no longer hold a short copy of it. 17 rows, two add-only switches in one header.`
