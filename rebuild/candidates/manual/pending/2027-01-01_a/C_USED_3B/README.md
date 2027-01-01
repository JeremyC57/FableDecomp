# C_USED_3B: the trimming of a pair list and two DirectShow pin constructors run the functions of Fable.exe

Three rows change their source, all proven by the builder on 3256e2a54f: 0x009B7B10 `CArray<pair<unsigned long, unsigned long> >::DeallocateUnusedMemory`, 0x00CAB370 and 0x00CAC070 `CBasePin::CBasePin`. Their own functions keep every byte and call target. Three shared headers change. No name changes, no new row, no asm, no new volatile, no inline control, no compiler flag, no table line.

rows.txt has 70 rows. Four are the unwind rows 0x01216F40, 0x01216F48, 0x01217080 and 0x01217088, which include the two constructors; the builder wrote one comment line (the flags of the parent) into each. The other 63 only read a changed header; they have no file in the kit and their objects are as before.

**Not in the kit: 0x00AC8540.** Step 6b stops it. See "The open row".

**What to read first**

- The three header changes, and the SDK lines behind them.
- "The open row": it needs your decision.

## The faults

| Row | At the head | Now |
|---|---|---|
| 0x009B7B10 | `_M_range_insert` 0x009B54E0 is a stand-in of 54 bytes: it always appends and never makes room. `reserve` 0x009B4EB0 (131 bytes) and `DeallocateMemory` 0x009B5FB0 (39) are other code than Fable.exe | 389, 114 and 90 bytes, equal to their homes with all call targets; so are the other five copies with an address |
| 0x00CAB370, 0x00CAC070 | `~CUnknown` 0x00CA7780 calls `~CBaseObject`, a name without an address | it calls `~CMyBaseObject` 0x00CACAF0, as Fable.exe does |

- 0x009B7B10 itself only inserts at the end of a list with enough room, where the stand-in gave the right result. The copy is pick-any, so another caller could get it in the link.
- The local container classes in 0x009B7B10 and the local SDK classes in the two constructors are gone. The constructors have the spelling of the SDK's amfilter.cpp.
- 0x009B7B10 sets 14 switches of the shared header. I left out each one in turn: seven times it does not compile, seven times a copy differs.

## The headers

| Header | Change | Source |
|---|---|---|
| engine/CBasePin.h | `struct IPin` becomes `struct FABLE_AM_NOVTABLE IPin`; the macro is empty unless a row sets FABLE_RETAIL_STRMBASE_TABLES. Without it both constructors have 257 bytes, Fable.exe 250 | Summer 2004 SDK, strmif.h line 1067: `MIDL_INTERFACE` |
| engine/CBaseVideoRenderer.h | new switch FABLE_RETAIL_CUNKNOWN_CHAR_CTOR, off by default: declares `CUnknown(const char*, IUnknown*)` 0x00CACB80, no body. Only 0x00CAB370 sets it | combase.h line 218 |
| stlport/fable_containers.h | new switch FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_COPY_CALL, off by default: `_M_range_insert` calls `copy()` 0x009B3A10, and two copies use the instance over a plain pointer 0x009B2620. Only 0x009B7B10 sets it | Fable.exe 0x009B54E0 |

The member `m_cRef` is volatile in the SDK (combase.h line 207). engine/CBasePin.h sets the existing switch for that, FABLE_RETAIL_CUNKNOWN_SDK_REFCOUNT_PASS23. No line of this kit adds the word to code.

**Header proof**

- **All 58,980 rows**, source and test, were preprocessed with the old and the new headers. The text differs in 63 rows, two of them in the test too.
- **Those 63 were compiled with both.** Every section, name and relocation outside the debug sections is equal. All 63 come from the two engine headers; the switch in fable_containers.h changes no row's text.
- **The builder** (three include levels): 37658 includers of 1996 headers, 70 differ. The 70 are the 63 and the seven rows named above.
- **Control:** with a marker line in the three headers the text differs in all 173 rows that reach engine/CBaseVideoRenderer.h, and in 204 of 300 random rows that can reach fable_containers.h.
- **FABLE_RETAIL_STRMBASE_TABLES:** 21 row sources set it at the head, and the two constructors set it now.
- **Class tables:** 48 of the 63 objects hold 137 tables with 1,923 slots. The reading is the same with the old and the new headers. 1,673 slots are right and none is wrong. The other 250 name functions that my reading found no address for (`CBasePin::NonDelegatingAddRef`, for example). I read them with my own script, because tabkit.sh writes into your folders (logs/tables.txt).

## Tests

Three new tests, each on the row's own object. All pass now and fail at the head (logs/tests_on_todays_objects.txt).

- **0x009B7B10:** 4,000 random lists each for the trimming, for an insert at any place with and without room, and for `reserve` and `DeallocateMemory` called directly. They check contents, sizes, room and every block. At the head the insert puts pairs in the wrong place.
- **The two constructors:** every member, the copied pin name, no name, and the path on which the media type cannot be made: the base then ends through `~CMyBaseObject`. At the head that call goes to a name that the test does not provide. That is all the failure there shows; the constructors themselves were right.
- **Planted mistakes in the machine code:** 75 changes, 60 noticed, 15 not (logs/variants.txt). The unnoticed ones:
  - ten in `DeallocateMemory`: eight belong to a loop that never runs, because its count is always 0; one leaves out a store that is written again; one reads the end pointer 4 bytes too far, where the next word of the test's memory decides;
  - one in 0x009B7B10 that only leads to `free(0)`;
  - two in each constructor that change a value of the exception state.

## The open row

**0x00AC8540 `PaintSegments` and 0x00AC8170 `PaintSegment` as one unit.** At the head 0x00AC8540 holds its own short `PaintSegment`, which marks only the first face of a segment. That stays until this row is landed.

- **The file is ready:** logs/open_00ac8170.cpp.txt, with the real `PaintSegment` and both functions in the order of FableWin.pdb, with the parameter and variable names of that PDB. 0x00AC8540 would be a thin row of it.
- **Both own functions are equal** (295 and 133 bytes), and every copy with an address is equal to its home but one: `~_List_base<long>` 0x0042AB73 has 62 bytes for 23, because it has `clear()` expanded.
- **That copy is not new.** It is byte for byte the one that 0x00AC8170's object has at the head. The behaviour is the same by the emulator (480 lists; logs/open_00ac8540_emulator.txt).
- **6b stops with 37 clashes, all on this one symbol** (logs/open_00ac8540_6b.txt). The head's 0x00AC8540 defines it strongly, as part of its stand-ins, and the unit defines it pick-any. 6b therefore reads the row as a new home and compares it with every other copy.
- **Why I found no cure:** Fable.exe calls the destructor in `PaintSegments` and has it expanded in `PaintSegment`. In about 60 forms the compiler made that difference in one unit, with the right name called, only when the destructor's own copy was the long one. With the short copy both functions call it or both have it expanded.
  - `inline_depth(0)` at the one place gives equal bytes everywhere, but the call then names `~list<long>`. Fable.exe keeps such a function apart from `~_List_base` (0x0042B6D2 for another element type), so that name would be wrong.
  - With `PaintSegment` only declared, the closest form has the right 133 bytes with one instruction in another place.

## The 87 class A pairs (used copies that do something else)

All 79 rows were compiled at 3256e2a54f.

| State | Pairs |
|---|---|
| copy equal to its home | 72 |
| copy equal; a name in it carries the hash of an unnamed namespace | 5 (0x004C1060, 0x004C10E0, 0x005C8459, 0x005C9A95, 0x005F519F) |
| copy gone from the object | 8 (seven rows call the home by name, 0x00507650 calls `vector<CRegion>::_M_fill_insert` outside now) |
| **open after C_USED_3A** | **2: 0x009B54E0 in 0x009B7B10, 0x00AC8170 in 0x00AC8540** |
| **open after this kit** | **1: 0x00AC8170 in 0x00AC8540** |

logs/class_a.txt has one line per pair.

## Checks

```
build: 70 rows proven, 0 renames, 7 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 70 row objects, 70 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_USED_3B: 70 owner objects: new rc=145 LNK2005/LNK1169 lines=2; HEAD rc=145 LNK2005/LNK1169 lines=49; gained 0
CALLTARGETS C_USED_3B: 204 references, 0 BAD, 0 BAD VALUE, 1 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 25 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 82 / 82 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_USED_3B 70 rows, 0 not PASS
PKGATE C_USED_3B PASS
KIT_C_USED_3B_PRECHECK_PASS
```

- Stage hash f1b990a970c8419be0abb26bcfd08ca84390c565 (13 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.
- The warnings of the strict log stand in rows that this kit does not edit.
- The unwind code of both constructors (29 bytes each, 0x01216F40 and 0x01217080) was compared with Fable.exe: equal, with the same calls.

## Not checked

- The game was not built or started with these files.
- The tests of the four unwind rows hold their own copy of the constructor and do not change.

## Landing

- Queue subject: `land: a pair list and two DirectShow pins run the functions of Fable.exe`
- Body: `The trimming of a list of number pairs brought a stand-in that only appends in place of the insert of Fable.exe; it is STLport's from the shared header now. The two CBasePin constructors take the SDK classes from the shared headers, and their base ends through CMyBaseObject. Three headers change: IPin has no table of its own, as in the SDK, and two switches are new and off by default. No own function changes a byte, and the objects of the 63 rows that read the changed text are equal. 0x00AC8540 stays open.`
