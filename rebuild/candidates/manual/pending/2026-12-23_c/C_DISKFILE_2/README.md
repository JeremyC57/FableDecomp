# C_DISKFILE_2: the class table of CDiskFileWin32 is whole in 25 more rows that write it

Account C link-first kit, 25 edited rows: every landed row of A's list of faulty class tables that still wrote the table 0x0122D06C (CDiskFileWin32) with too few slots, except the two rows that C_UITABLES_4 cured and 0x00501D30, which comes with C_LISTBASE_1. Each of these functions opens a file on a local CDiskFileWin32, so its object writes the table. No header is edited.

## What was wrong

Each row had a small class CDiskFileWin32 of its own, with two to five virtual functions in place of 16. In nine rows a slot also held the wrong function, because the own class declared them in another order (`Close` in the slot of `Open`, `Read` and `Close` exchanged). Most rows had their own CCharString, CWideString and CBaseClassNonCopyable beside it.

Now the class comes from engine/CDiskFileWin32.h and the strings from fable_string.h. The switch `FABLE_RETAIL_CDISKFILEWIN32_GETPATHNAME_INLINE` is not needed in these rows.

## The class tables

| Table | Class | Rows | Slots in Fable.exe | At HEAD | Now |
|---|---|---|---|---|---|
| 0x0122D06C | CDiskFileWin32 | 25 | 16 | 2: 0x00401F30, 0x0040D350, 0x009F5C80; 3: 0x00446BE0, 0x004FE030, 0x006F9BE0, 0x0071B840, 0x0071C360, 0x009A7720, 0x009CDF50, 0x009D4CE0, 0x009F5E10, 0x00A382E0, 0x00A5B260, 0x00A60AA0, 0x00AE8680, 0x00AEAC90; 4: 0x00885F50, 0x009CBC50, 0x009CC9F0, 0x009E94A0, 0x009EC890, 0x00A39010, 0x00B2C8E0; 5: 0x009E9330 | 16, all right |
| 0x0122ECCC | CAFile | 9 | 16 | not written: 0x00885F50, 0x009CBC50, 0x009CC9F0, 0x009EC890, 0x00A39010; 1: 0x009A7720, 0x009D4CE0, 0x00A60AA0; 3: 0x009CDF50 | 16, all right |
| 0x01231BDC | CGamePlayerInterface | 1 | 2 | 1: 0x00446BE0 | 2, all right |
| 0x0122F84C | CSurface | 1 | 1 | 2: 0x00885F50 | 1, all right |
| 0x0129C79C | CInputManager | 1 | 3 | 1: 0x009F5C80 | 3, all right |

CDiskFileWin32, 0x0122D06C, slot by slot (names in Ego_r.pdb and FableWin.pdb):

| Slot | Function in Fable.exe | Name |
|---|---|---|
| 0 | 0x004016B0 | `??_GCDiskFileWin32@@UAEPAXI@Z` |
| 1 | 0x0099A6A0 | `?Open@CDiskFileWin32@@UAEXABVCWideString@@W4FileAccessType@@K@Z` |
| 2 | 0x0099A920 | `?Close@CDiskFileWin32@@UAEXXZ` |
| 3 | 0x0099A960 | `?Read@CDiskFileWin32@@UAEXPAXJPAVCASuspendableProcess@@@Z` |
| 4 | 0x0099AA90 | `?Write@CDiskFileWin32@@UAEXPBXJPAVCASuspendableProcess@@@Z` |
| 5 | 0x0099ABF0 | `?SetPosition@CDiskFileWin32@@UAEXJ@Z` |
| 6 | 0x0099AC90 | `?MovePosition@CDiskFileWin32@@UAEXJ@Z` |
| 7 | 0x0099ABD0 | `?GetPosition@CDiskFileWin32@@UBEJXZ` |
| 8 | 0x0099A560 | `?SetLength@CDiskFileWin32@@UAEXJ@Z` |
| 9 | 0x00401670 | `?GetLength@CDiskFileWin32@@UBEJXZ` |
| 10 | 0x00401680 | `?IsOpen@CDiskFileWin32@@UBE_NXZ` |
| 11 | 0x00401690 | `?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ` |
| 12 | 0x00401650 | `?IsIOFinished@CAFile@@UBE_NXZ` |
| 13 | 0x00401660 | `?GetAlignment@CAFile@@UBEJXZ` |
| 14 | 0x0099AE00 | `?Clone@CDiskFileWin32@@UBEPAVCAFile@@XZ` |
| 15 | 0x0099A5A0 | `?GetFileInformation@CDiskFileWin32@@UAE?AVCFileInformation@@XZ` |

- **CAFile 0x0122ECCC** is the base of CDiskFileWin32. Rows whose constructor of the local file is expanded write it too. 0x009A7720, 0x009CDF50, 0x009D4CE0 and 0x00A60AA0 had it with one or three slots; 0x00885F50, 0x009CBC50, 0x009CC9F0, 0x009EC890 and 0x00A39010 left that class out and write it now, whole.
- **CGamePlayerInterface 0x01231BDC** in 0x00446BE0: slot 1 is GetGameEvent 0x00446A30.
- **CSurface 0x0122F84C** in 0x00885F50: the table has one slot, the deleting destructor. The row had an invented virtual function `v00` in front of it.
- **CInputManager 0x0129C79C** in 0x009F5C80: slot 1 is SetExclusiveMode 0x009F4E70, slot 2 is Update 0x009F57A0.

These three classes stay local in their rows, as at HEAD; the slots are declared in them now.

After the kit one landed row holds 0x0122D06C short: 0x00501D30 (4 of 16 slots). Its edit is finished and lands with C_LISTBASE_1, together with the three rows that bind `~list<CStringParserCommentBoundaries>` to 0x004046B0.

## Local classes that go away

Beside the file class and the strings, these rows take more from the shared headers: 0x004FE030 (list), 0x0071B840 and 0x0071C360 (CAFile::CopyFile, IsRoomForFile), 0x009E9330 and 0x009E94A0 (CMemoryFile), 0x009EC890 (CStringParser, CArray, list), 0x009F5C80 and 0x00A39010 (stlport/fable_containers.h; CArray, CVectorMap, map), 0x00AE8680 (GetAsUpperCase of CCharString), 0x00B2C8E0 (vector<unsigned char>). Only switches that these headers have already.

## Names of called functions

| Row | Home | Was | Is |
|---|---|---|---|
| 0x00446BE0 | 0x0099A300 | `??1CBaseClassNonCopyable@@QAE@XZ` | `??1CBaseClassNonCopyable@@MAE@XZ` |
| 0x004FE030 | 0x004AB490 | `~CThingList` | `~_List_base<CThing*>` |
| 0x009CC9F0 | 0x0099A6A0 | `CDiskFileWin32::Open(..., long, unsigned long)` | with `FileAccessType` |
| 0x009E94A0 | 0x00486189 | `vector<unsigned char>::resize` of a class outside std | the name of std::vector |
| 0x00B2C8E0 | 0x0099AA90 | `?Write@CDiskFileWin32@@QAE...` | `?Write@CDiskFileWin32@@UAE...` |

All of them are the names of the landed homes. No own name changes.

## Copies

**Used copies (usedcopies.py).** 0 of the used copies in the 25 objects differ from their home. Two unused copies differ in what the tool compares; both stand there at HEAD already, and nothing in their object refers to them: `~list` in 0x009EC890 (last point below), and GetPosition@CParticleEmitter (0x006E1B10) in 0x00AEAC90.

- 0x00B2C8E0 used copies of vector<unsigned char>::resize (0x00486189) and of its insert (0x00485B18) that differ from their homes. Seven switches that stlport/fable_containers.h has for the byte vector give the homes' bodies; both copies equal their homes now. Cure tried before: resize declared only, the own function differs from offset 0xDA.
- 0x004FE030 used a copy of the list destructor 0x004AB490 with another body, under the name `~CThingList` of a class of its own. The row takes `std::list<CThing*>` now, with a switch that the shared header has (body visible, call out of line). The copy equals its home.
- **Unused copy of `~list<CStringParserCommentBoundaries>` in 0x009EC890**, there at HEAD already: 5 bytes, a jump to `~_List_base` 0x004046B0. Fable.exe has this function at 0x00404710 (`e9 9b ff ff ff`, a jump to 0x004046B0), and the copy equals it. usedcopies.py compares it with 0x004046B0, because four landed rows outside the kit (0x00402510, 0x00501D30, 0x00756D00, 0x007AE3D0) bind the name of `~list` to that address. C_LISTBASE_1 corrects them and books the copy at 0x00404710.

**Copies outside the kit (step 6b).** 0 copies in other landed objects differ. 0 clashes. One pair is as at HEAD: `?Clear@CCRCSymbolMap@@QAEXXZ` in 0x00A39010 against 0x00A38550.

**Selection (step 7d).** 25 rows measured, 25 unchanged. No home changes its selection.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 25 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** vtgate2.py and vtown.py read each table of each object against Fable.exe, slot by slot. slot0.py read the names of the homes of slot 0: deleting destructors.
- **Tests.** All 25 rows have their test and pass it with the kit's text (kit_tests.log). One test changed, that of 0x00401F30. The row's object now writes the whole class table, so the test has to supply the functions in it. The test takes the classes from the shared headers with the row's switches, in place of its own copies, and gives empty bodies for the 11 virtual functions of CDiskFileWin32 and the three of CAFile that the row does not call, and for the constructors and destructor of the two base classes. Its spies and its `main()` with all 15 checks and the pass text are unchanged.
- **Rows that include a changed source.** No landed source or test includes one of the 25 files.
- **Local models.** local_models.py: 25 sources, 0 new models.

**Names closed.** EXPECTED_MOVES.tsv: 0x0099A6A0 (Open) and 0x0099AA90 (Write) go from split_fixable to agree_pdb.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): two names differ from the PDB. The own name of 0x009CC9F0, `?PrepareDataForInclusion@CBankFile@@QAEX...`, is as at HEAD and not part of this kit. `vector<unsigned char>::resize` takes its value by reference (STLport's header, the landed home 0x00486189); the PDB's container takes it by value.

**LEFT.tsv.** Empty. 0x00501D30 was taken out before the build: with its edit the object holds the 5-byte copy of `~list`, and step 6b compares it with 0x004046B0 as long as the other three rows bind that name there. It is open work of C_LISTBASE_1.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C fa68c02e0c; stage sha 2539438aa5d0fdf5d444db8f59088107311c70d1.

## Landing

- Queue subject: land: 25 more rows that write the class table of CDiskFileWin32 write it whole
- Body: 25 rows had a small file class of their own and wrote 2 to 5 of the 16 slots. They take engine/CDiskFileWin32.h and fable_string.h now. The tables of CAFile, CGamePlayerInterface, CSurface and CInputManager in the same rows are right too. No header, no flag and no own name changes.
