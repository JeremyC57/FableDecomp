# C_CAFILE_1: `~CAFile` gets its own address 0x00401620, and twelve rows call the base destructor under its real name

Account C kit (builder CB3). 13 rows: 12 landed rows and the new row 0x00401620. No shared header, compiler flag or function name of a landed row changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`) at de94b660f9, gated at b13bded7aa. For the build one local commit stood on that base: it moved the table line of `??1CAFile` from 0x0099A300 to 0x00401620, so that
the copies were compared with the right five bytes. It was never pushed and is dropped; the kit carries the change itself (`TABLE_CHANGES.tsv`).

## 1. What changes, and why

**Problem.** The name table gave `??1CAFile@@UAE@XZ` the address 0x0099A300. At 0x0099A300 stands `~CBaseClassNonCopyable`, the base class's destructor. `~CAFile` has no text in retail: the compiler makes it, five bytes `jmp 0x0099A300`, and where a
`CDiskFileWin32` is destroyed it is expanded, so the machine code calls 0x0099A300 itself. The rows reached the right address through the wrong name: nine set `FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY`, which only declares `~CAFile`, two had a local `CAFile`
that did the same, and 0x004016B0 called a made-up function. A link would have found no `~CAFile`, or a function of the wrong address.

**New row 0x00401620, `CAFile::~CAFile`** (`NEW_ROWS.tsv`, `BOUNDS.tsv`; 5 bytes, `E9 DB8C5900`, int3 padding before and after). One new row, 5 bytes. Nothing in the image refers to it: retail was linked without removing unreferenced functions. The bytes
lie in the gap that `rebuild/manifest/manifest-gaps.tsv` already lists behind 0x004014A0. The row is an include row (Option S) of 0x00402510 `GFMain`, in the form of the landed row 0x0069EEB0 (`~CTCParamsBase`, kit N1_TCP). As there, the copy is pick-any
(selection 2) in the unit, the row has no text of its own, and it says that nothing refers to it.

**Edits**

| Edit | Rows | What it does |
|---|---|---|
| V_FILEDTOR | 9 (0x00402510 0x00409730 0x004473A0 0x004FBDE0 0x00560D00 0x006F92A0 0x006F9F90 0x009B08C0 0x00A3A410) | the line `#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY` goes, nothing else. `~CAFile` is implicit, as in retail |
| V_FILEHEADER | 3 (0x004016B0 0x0049DD50 0x00506D40) | the local file classes and strings give way to the shared `engine/CDiskFileWin32.h`, `engine/CAFile.h` and `fable_string.h` |
| tests | 2 (0x004473A0 0x00560BB0) | see below |

0x00560D00 and 0x006F9F90 are account B's. B lent them for this one line each; they go back to B after the landing. So is 0x00560BB0, of which only one line of the test changes.

**The two behaviour tests.** The objects of these rows used to call `??1CAFile` as a function that the test had to supply. Now they hold `~CAFile` themselves and call `??1CBaseClassNonCopyable@@MAE@XZ`.
- 0x004473A0: the test's empty `CAFile::~CAFile(){}` and its `#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY` go; the link would have found the function twice. The test defined `~CBaseClassNonCopyable` already.
- 0x00560BB0 (no row of the kit; its source includes 0x00560D00): in line 40 the linker stand-in for `??1CAFile` becomes one for `??1CBaseClassNonCopyable`. The stand-in is the same function as before, `_StubNotReached`, which fails the test when it is called.
No check of either test became weaker: no comparison, input or expected value changes, and what may not be called still may not be called.

**Effect, measured on the objects before and after** (every section except debug data):

- Every row's own function has the same bytes as before. In ten rows the call at the end of the expanded `~CDiskFileWin32` names `??1CBaseClassNonCopyable@@MAE@XZ` (0x0099A300): in nine in place of `??1CAFile@@UAE@XZ`, in 0x004016B0 in place of a made-up name.
  0x004473A0 and 0x00560D00 have no such call in their own function; there only copies change.
- 0x004016B0 also names `CDiskFileWin32::Close` (0x0099A920) and the class table `??_7CDiskFileWin32@@6B@` (0x0122D06C) by their real names. Those two addresses had a second, made-up name in the tables, which goes (`TABLE_CHANGES.tsv`).
- `??1CDiskFileWin32@@UAE@XZ` in 11 rows and `??_GCDiskFileWin32@@UAEPAXI@Z` in 12: the call at the end has the real name, the bytes stay.
- In 0x00560D00 the same holds for two more functions of the unit, `DownloadMyClansLogos` and `DownloadLogosForThisClansMembers` (landed rows 0x00561980 and 0x005621B0, which include this file).
- Copies that came: `??1CAFile@@UAE@XZ` in all 12, five bytes, nothing in the objects refers to it. In 0x004016B0 the shared headers bring the class table, `??1CDiskFileWin32`, `??_GCDiskFileWin32` and `?GetLength@CDiskFileWin32`; the last also in
  0x0049DD50 and 0x00506D40. Copy that left: `??_GCWideString@@QAEPAXI@Z` (0x004016B0; it came from the local string class).
- Class table of CDiskFileWin32 in the three V_FILEHEADER rows: every slot names retail's function now. Before, the local classes had two slots or none.
- No selection (pick-any or strong) changes in any function a row stands for.

**Changed lines beside these edits.** The header comment of 0x004016B0 is written new: the old one spoke of stand-in names (`Member599270`, `BaseDtor`) that are gone. Three comments named 0x0099A300 as `~CAFile` or called `~CAFile` declaration-only
(0x00402510, 0x0049DD50, 0x00506D40); they are corrected. The three V_FILEHEADER rows had no `// Leaf:` line and get one. In 0x0049DD50 the access value 4 is written `FILE_ACCESS_CREATE`, the header's name; the local enum called it `FILE_ACCESS_WRITE`.
The switches that the three rows set (`FABLE_RETAIL_CCHARSTRING`, `_CWIDESTRING`, `_CAFILE`, `_CDISKFILEWIN32`, and `_CAFILE_COPYFILE` in 0x0049DD50) are the existing ones that make the shared headers show the full classes. The kit adds no switch.
`logs/DIFF_KINDS.txt` has every changed line.

## 2. Evidence

- **Name.** `??1CAFile@@UAE@XZ` stands in FableWin.pdb (0x018713E0, `debug\main.obj`) and in Ego_d.pdb (`main.obj`). Ego_r.pdb has no such function.
- **Place.** Retail's functions 0x00401600 to 0x00401660 are the run that both PDBs show in `main.obj`: `CAFile::SetErrorCallback` 0x00401600 (stores 0x013BC9FC), `SetHardDiskErrorCallback` 0x00401610 (stores 0x013BCA00), 0x00401620,
  `~CDiskFileWin32` 0x00401630, `CAFile::IsIOFinished` 0x00401650, `GetAlignment` 0x00401660. The object of 0x00402510, which is `GFMain` of the same `main.obj`, holds the two setters, `??1CAFile` and `??1CDiskFileWin32` in this order.
- **Not another class.** 34 functions in Fable.exe consist of this one jump. The class is known here by the neighbours, which work on `CAFile`'s own two static members and on its derived class.
- **Callers.** `CAFile`'s deleting destructor 0x004192B0 (slot 0 of the class table 0x0122ECCC) calls 0x0099A300 directly: `~CAFile` is expanded there too.
- **Who referred to the name.** Eleven landed objects did, all of them rows of this kit. Ten further rows set the switch and have no reference to the name, so they are not in the kit: 0x0099ABD0 0x0099ABF0 0x00A5B200 0x00826400 0x008263E0 0x00A5B190
  0x00A5AFB0 0x009E97F0 0x00446EF0 0x006FD170.
- **Class tables**: read against Fable.exe by gate step 6 for the 12 landed rows: 12 OK.
- **Deleting destructor.** The copies of `??_GCDiskFileWin32@@UAEPAXI@Z` changed, and the rows reach them through the class table. `NOHOME_BOOK.tsv` books the name at 0x004016B0, slot 0 of that table: all 12 copies in the kit equal Fable.exe there, names of the calls included. The row at 0x004016B0 keeps its made-up name for now (section 4).
- **Behaviour tests**: `logs/kit_tests.log`: KIT_TESTS C_CAFILE_1 13 rows, 0 not PASS. The new row's test makes an object of the smallest class over `CAFile`, runs `~CAFile` and finds one call of the base destructor, on the same object.

## 3. Counts by list entry

- `UNREFERENCED_INCOMPLETE_00.tsv` (list of unreferenced functions without a row): **1** closed, line 19, 0x00401620.
- RS1 and the plans C1, C2: **0**. The wrong name was found in the work on C_BASEDTOR_1.

## 4. Not checked, and left out

- 0x004016B0 keeps its own made-up name. Retail's is `??_GCDiskFileWin32@@UAEPAXI@Z`; the name is free. The change belongs in a later kit of account C for own names, where every copy in other objects has to be compared with this row first. The row is written down for it in `LEFT.tsv` here; that kit is not built yet. Until then `NOHOME_BOOK.tsv` gives the name its address.
- Line 5 of `rebuild/oracles/fold_list.tsv` is wrong with this kit: it says that `~CAFile` was folded into 0x0099A300, but the function stands at 0x00401620. The kit does not edit that file; account A is told.
- `engine/CAFile.h` still offers the switch, and its comment there calls the copy unequal to 0x0099A300. That is true, but 0x0099A300 is not its address. The header is account B's.
- Of the other 33 functions of this form three have a row (0x0069EEB0 0x0069EEC0 0x00A44610). They are not part of this kit.
- The order of functions in a linked image was not looked at.

## Outside copies

The name `??1CAFile@@UAE@XZ` has its home at 0x00401620 for the first time. Gate step 6b, run before the gate, compared every landed object that holds a copy: 89 objects, 78 of them outside the kit. All 89 copies are identical pick-any copies, the called
name included. None had to be cured, none is left out.

## Landed rows that include a file of the kit

19 landed rows are include rows of a changed file and stay outside the kit: 0x00449420 (of 0x004473A0), 0x00A3A360 (of 0x00A3A410), and 17 of 0x00560D00 (0x0055E040 0x0055E180 0x0055E2C0 0x0055ECB0 0x0055F090 0x0055F140 0x0055F710 0x0055FB80
0x00560920 0x00560BB0 0x00561450 0x005615C0 0x00561980 0x005621B0 0x00562E70 0x00563480 0x00569C30). Each consists of the one `#include` and has the same compiler flags as the row it includes, so its object holds the same functions that were compared
for that row. Gate step 4, run before the gate with the kit applied, graded all of them again with their tests: 32 rows, 32 pass.

## Search for reached copies without an address

The rows were searched with the gate's own comparison before the gate. One such name, `??_GCDiskFileWin32@@UAEPAXI@Z`, in 12 rows; booked as said above and equal.


## Copies that differ from their landed function at HEAD already

The kit changes none of these 2 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run.

| Copy | Landed function | Rows |
|---|---|---|
| `?DeleteData@?$CCountedPointer@VCRegionConnectionGraph@@@@SIXPAX@Z` | 0x0051CCD0 | 1: 0x00506D40 |
| `?ReleaseData@?$CCountedPointer@VCRegionConnectionGraph@@@@QAEXXZ` | 0x0050D2C0 | 1: 0x00506D40 |

## Landing
- Queue subject: `land: ~CAFile gets its own address 0x00401620, twelve rows call ~CBaseClassNonCopyable by name (C_CAFILE_1)`
- Body: `The name table had ~CAFile at 0x0099A300, where ~CBaseClassNonCopyable stands. Retail keeps the compiler's ~CAFile as five bytes at 0x00401620, unreferenced: new row, include row of GFMain (FableWin.pdb and Ego_d.pdb, main.obj). Nine rows lose FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY, three use the shared CDiskFileWin32 and CAFile headers in place of local classes. Every own function keeps its bytes. 0x00560D00 and 0x006F9F90 were lent by account B and go back.`
