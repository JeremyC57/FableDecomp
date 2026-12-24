# C_DISKFILE_1: the deleting destructor of CDiskFileWin32 gets its PDB name, and twelve differing copies of it go

Account C kit (builder CB3). 13 rows and 0x009F6FC0, which includes one of them. 0x004016B0 takes a new own name; twelve held a copy under that name that differs from it (0x009F6FC0 is the twelfth); 0x00415C10 is the constructor of the base class, whose copies come with the shared header. One shared header gets two add-only switches, off by default. No compiler flag changes.
The row was planned for C_OWNNAMES_1. It is a kit of its own because the name can only land together with the twelve cures.
Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at d1efa5138f, gated at 193410b582.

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

**Header.** `engine/CDiskFileWin32.h`, two switches, off by default; 2,742 landed rows see it, directly or through the headers that include it, and the 2 whose preprocessed text changes (0x0099ADC0, 0x0099AE00) are in this kit.
- `FABLE_RETAIL_CDISKFILEWIN32_COPYCTOR_DECL`: declares the copy constructor 0x0099ADC0 (`??0CDiskFileWin32@@QAE@ABV0@@Z`, Ego_r and FableWin), for the row that defines it.
- `FABLE_RETAIL_CDISKFILEWIN32_COPYCTOR`: the same constructor inline, for `Clone` 0x0099AE00, where Fable.exe has it expanded after `operator new`.

**COMDAT selection.** The deleting destructor 0x004016B0 becomes pick-any, which is what the compiler gives it. 0x00415C10 becomes pick-any too (`HOME_CHANGE.tsv`; the row is on the list in `home_change.py`), for the reasons above.

**Comments.** The `// Leaf:` line of 0x004016B0 has the new name. Those of 0x0099AD80, 0x0099ADC0 and 0x009F5BD0 had only the start of the name and have all of it now. 0x0099AE00 and 0x009CE8D0 had none and get one.

**Records.** `SELF_SYMBOLS.tsv` and `RENAME.tsv` carry the new name of 0x004016B0. No line in the catalog, the oracle lists or `descriptive_names.tsv` had the old one. Two landed rows have no text of their own and are not staged, because they include a unit of this kit: 0x009F6FC0 (the unit of 0x009F5BD0) and 0x004192B0, `??_GCAFile@@UAEPAXI@Z` (the unit of 0x00415C10). Both were compiled with the new units: their own function is byte-equal to the one at HEAD, their class tables are right, and no copy differs that did not differ before. Their landed behaviour tests (0x004192B0, 0x009F6FC0) pass against the new objects.

## 2. Evidence

- The slot, the type descriptor and the 51 bytes were read from Fable.exe. Callees of 0x004016B0: `CDiskFileWin32::Close` 0x0099A920, `~CWideString` 0x0099B510, `~CBaseClassNonCopyable` 0x0099A300, `operator delete` 0x00BFE9BC.
- `pdb_sig_check.py` on `HAND.tsv`: 0 names with another PDB signature.
- The rows' own functions: bytes equal to Fable.exe in all 13; bytes, relocation places and called names equal to HEAD in all but 0x004016B0.
- **All landed copies of the name.** Step 6b read every landed object outside the kit that holds `??_GCDiskFileWin32@@UAEPAXI@Z`: 100 of them, and all 100 copies equal 0x004016B0. It did the same for `??0CAFile@@QAE@XZ`: 30 copies equal 0x00415C10, 7 do not (section 4).
- Checks before the gate, with the kit applied at f7ab05663b: pre-check PASS; step 4: 15 of 15 rows; step 4c: 515 references, 0 BAD, 3 stand-in names as at HEAD; step 4d: 13 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Class tables, gate step 6: 9 OK, 4 BETTER. `VT_GONE.tsv`: the class table of `CDiskFileWin32` leaves the objects of 00416953, 0047F58B, 00597228 and 00598463; 0x00401630 still emits it. Behaviour tests, `logs/kit_tests.log`: 13 rows, 0 not PASS.

## 3. Counts by list entry

- The open item of C_OWNNAMES_1, section 4: closed (1 name, 12 used copies).
- Tracker: 1 predicted move: `rtti_identified` to `agree_pdb` 0x004016B0 (`EXPECTED_MOVES.tsv`).

## 4. Not checked, and left out

- Open: 7 landed objects outside the kit hold a copy of `??0CAFile@@QAE@XZ` of 12 bytes; the home 0x00415C10 has 18: 0x00401630 0x00415C30 0x0055D070 0x009A3460 0x009E97B0 0x01224100 0x0122A790. Each has it at HEAD already, unchanged, and nothing in the object refers to it. The copies of the same kind in 0x009F5BD0 and 0x009F6FC0 are gone with this kit.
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
- Body: `0x004016B0 was landed as a free helper with a made-up name. It takes the name of both PDBs. Twelve landed objects held another copy under that name in their class table: eight take the class from its shared header and hold Fable.exe's 51 bytes now, four call the destructor out of line as retail does and hold no copy any more. The constructor of the base class, inline in retail, becomes pick-any with them. 13 rows, two add-only switches in one header.`
