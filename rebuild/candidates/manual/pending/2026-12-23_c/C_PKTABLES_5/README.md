# C_PKTABLES_5: the item classes and the grid visitors of the audio library write whole class tables

Account C link-first kit, 92 rows. 59 are edited. 33 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. Six of them (0x012128A0, 0x012128A8, 0x012128C0, 0x012128C8, 0x012128E0, 0x012128E8) also get a `// Leaf:` line with the parent's name, because the file they include holds two functions with unwind code now, the constructor and the destructor. The code of these rows does not change.

## Why

Two groups of classes of the audio library (libpk). At HEAD their constructors stood on small local classes with one virtual function, most of them with made-up names such as `CVtable_012b34bc`, so the class tables had one slot in place of nine or two, and several deleting destructors had the names of other classes.

- **The items** of the event scripts: `CItem` and its nine classes. An item is kept by a number (Keyed), by a hash (Hashed) or by a name (Named), and holds one item, a row, a list or a table. Each table has nine slots.
- **The visitors** that the grid cursor, the ambient zone and the instance registry send over their lists. Each table has two slots: `Visit` or `Invoke`, then the deleting destructor.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `CItem` | 0x012B3420 | 9 | 1,9 | 9 | 0x00C1F550 0x00C1F5A0 0x00C1F5F0 0x00C1FF20 0x00C1FF90 0x00C20000 0x00C20150 0x00C201D0 |
| `CHashedItem` | 0x012B3474 | 9 | 1,9 | 9 | 0x00C1F640 0x00C20230 0x00C202D0 |
| `CKeyedItem` | 0x012B3498 | 9 | 1 | 9 | 0x00C1F720 |
| `CKeyedRowItem` | 0x012B34BC | 9 | 1 | 9 | 0x00C1F7E0 |
| `CKeyedListItem` | 0x012B34E0 | 9 | 1 | 9 | 0x00C1F8A0 |
| `CKeyedTableItem` | 0x012B3504 | 9 | 1 | 9 | 0x00C1F960 |
| `CHashedRowItem` | 0x012B3528 | 9 | 1 | 9 | 0x00C1FA20 0x00C1FCC0 |
| `CHashedListItem` | 0x012B354C | 9 | 1 | 9 | 0x00C1FB00 0x00C1FD60 |
| `CHashedTableItem` | 0x012B3570 | 9 | 1 | 9 | 0x00C1FBE0 0x00C1FE00 |
| `CNamedRowItem` | 0x012B3594 | 9 | 1 | 9 | 0x00C1FCC0 |
| `CNamedListItem` | 0x012B35B8 | 9 | 1 | 9 | 0x00C1FD60 |
| `CNamedTableItem` | 0x012B35DC | 9 | 1 | 9 | 0x00C1FE00 |
| `CNamedItem` | 0x012B3600 | 9 | 1 | 9 | 0x00C20230 0x00C202D0 |
| `CResourceWorldVisitor` | 0x012B4160 | 2 | not on the list | 2 | 0x00C37360 0x00C37390 0x00C373D0 |
| `CEmitterVisitor` | 0x012B44A8 | 2 | 1 | 2 | 0x00C2BEE0 |
| `CEmitterDeactivateVisitor` | 0x012B44B0 | 2 | 1 | 2 | 0x00C2BCA0 |
| `CAmbientEmitterVisitor` | 0x012B50C4 | 2 | 1 | 2 | 0x00C36730 |
| `CEmitterClearCellsVisitor` | 0x012B50DC | 2 | 1 | 2 | 0x00C36390 |
| `CGridRestartVisitor` | 0x012B51C8 | 2 | 1 | 2 | 0x00C36DB0 |
| `CGridBeginVisitor` | 0x012B51D0 | 2 | 1 | 2 | 0x00C36D60 |
| `CGridEndVisitor` | 0x012B51D8 | 2 | 1 | 2 | 0x00C36E50 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `CItem` 0x012B3420: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00C1EC60, 3 0x00BFEA08, 4 0x00BFEA08, 5 0x00BFEA08, 6 0x00BFEA08, 7 0x00BFEA08, 8 0x00C1ED90
- `CHashedItem` 0x012B3474: 0 0x00C1F690, 1 0x00C1F6A0, 2 0x00C1EC60, 3 0x00C1F6D0, 4 0x00C1F6C0, 5 0x00C1F6B0, 6 0x00C1F6E0, 7 0x00C1F700, 8 0x00C1FEB0
- `CKeyedItem` 0x012B3498: 0 0x00C1F770, 1 0x00C1F780, 2 0x00C1EC60, 3 0x00C1F7B0, 4 0x00C1F7A0, 5 0x00C1F790, 6 0x00C1F7C0, 7 0x00C1F7D0, 8 0x00C1FED0
- `CKeyedRowItem` 0x012B34BC: 0 0x00C1F830, 1 0x00C1F840, 2 0x00C1EC60, 3 0x00C1F870, 4 0x00C1F860, 5 0x00C1F850, 6 0x00C1F880, 7 0x00C1F890, 8 0x00C1FF00
- `CKeyedListItem` 0x012B34E0: 0 0x00C1F8F0, 1 0x00C1F900, 2 0x00C1EC60, 3 0x00C1F930, 4 0x00C1F920, 5 0x00C1F910, 6 0x00C1F940, 7 0x00C1F950, 8 0x00C1FF70
- `CKeyedTableItem` 0x012B3504: 0 0x00C1F9B0, 1 0x00C1F9C0, 2 0x00C1EC60, 3 0x00C1F9F0, 4 0x00C1F9E0, 5 0x00C1F9D0, 6 0x00C1FA00, 7 0x00C1FA10, 8 0x00C1FFE0
- `CHashedRowItem` 0x012B3528: 0 0x00C1FA70, 1 0x00C1FA80, 2 0x00C1EC60, 3 0x00C1FAB0, 4 0x00C1FAA0, 5 0x00C1FA90, 6 0x00C1FAC0, 7 0x00C1FAE0, 8 0x00C20050
- `CHashedListItem` 0x012B354C: 0 0x00C1FB50, 1 0x00C1FB60, 2 0x00C1EC60, 3 0x00C1FB90, 4 0x00C1FB80, 5 0x00C1FB70, 6 0x00C1FBA0, 7 0x00C1FBC0, 8 0x00C20070
- `CHashedTableItem` 0x012B3570: 0 0x00C1FC30, 1 0x00C1FC40, 2 0x00C1EC60, 3 0x00C1FC70, 4 0x00C1FC60, 5 0x00C1FC50, 6 0x00C1FC80, 7 0x00C1FCA0, 8 0x00C20090
- `CNamedRowItem` 0x012B3594: 0 0x00C1FA70, 1 0x00C1FA80, 2 0x00C1FD40, 3 0x00C1FD50, 4 0x00C1FD30, 5 0x00C1FA90, 6 0x00C1FAC0, 7 0x00C1FAE0, 8 0x00C200B0
- `CNamedListItem` 0x012B35B8: 0 0x00C1FB50, 1 0x00C1FB60, 2 0x00C1FDE0, 3 0x00C1FDF0, 4 0x00C1FDD0, 5 0x00C1FB70, 6 0x00C1FBA0, 7 0x00C1FBC0, 8 0x00C20130
- `CNamedTableItem` 0x012B35DC: 0 0x00C1FC30, 1 0x00C1FC40, 2 0x00C1FE80, 3 0x00C1FE90, 4 0x00C1FE70, 5 0x00C1FC50, 6 0x00C1FC80, 7 0x00C1FCA0, 8 0x00C201B0
- `CNamedItem` 0x012B3600: 0 0x00C1F690, 1 0x00C1F6A0, 2 0x00C202B0, 3 0x00C202C0, 4 0x00C202A0, 5 0x00C1F6B0, 6 0x00C1F6E0, 7 0x00C1F700, 8 0x00C202D0
- `CResourceWorldVisitor` 0x012B4160: 0 0x00BFEA08, 1 0x00C2AC50
- `CEmitterVisitor` 0x012B44A8: 0 0x00BFEA08, 1 0x00C2BF10
- `CEmitterDeactivateVisitor` 0x012B44B0: 0 0x00C2BAA0, 1 0x00C2BEF0
- `CAmbientEmitterVisitor` 0x012B50C4: 0 0x00BFEA08, 1 0x00C36700
- `CEmitterClearCellsVisitor` 0x012B50DC: 0 0x00C36240, 1 0x00C36740
- `CGridRestartVisitor` 0x012B51C8: 0 0x00C36C80, 1 0x00C37370
- `CGridBeginVisitor` 0x012B51D0: 0 0x00C36C90, 1 0x00C373A0
- `CGridEndVisitor` 0x012B51D8: 0 0x00C36CA0, 1 0x00C373E0

**Rows outside the kit that hold one of these tables and are still wrong:**

- 0x012B50C4: 0x00C36700

C_PKTABLES_1 (landed) cured 0x00C2BF10 and 0x00C36700. 0x00C2BF10 comes into this kit again for one line: its helper called the destructor of `CEmitterDeactivateVisitor` and so left a second copy of 0x00C2BEE0 beside the home; it now calls the destructor of `CEmitterVisitor` itself, whose table the row writes. The form is that of the landed 0x00C37EF0. The row's bytes and table do not change.

## What changes in the code

- **The constructors of the items** (0x00C1F720 to 0x00C1FE00, 0x00C20230) use the classes of libpk/CItem.h, which the slot functions of the items already have. They write the whole table.
- **The destructors of the items** are written by the compiler in Fable.exe. They are thin rows of the file of the constructor, where the unwind code needs them.
- **The deleting destructors of the items** (0x00C1FF00 0x00C1FF70 0x00C1FFE0 0x00C20050 0x00C20070 0x00C20090 0x00C200B0 0x00C20130 0x00C201B0) are thin rows too, of the file of the constructor that stores their class table: that is where VC7.1 writes them. No shared header declares a destructor for the nine item classes or for `CNamedItem`, because no record shows one: libpk has no PDB and no RTTI.
- **`CHashedItem::CHashedItem`** (0x00C1F640) is a thin row of `CNamedItem::CNamedItem` 0x00C20230: that constructor expands it, so its body stands there. Its table 0x012B3474 had one slot in both rows; now it has nine.
- **`CNamedItem`**: 0x00C202A0 is `GetKeyType` (slot 4) and 0x00C202B0 is `GetName` (slot 2) of 0x012B3600. 0x00C202D0 is its deleting destructor (slot 8), a thin row of the constructor 0x00C20230.
- **The visitors** stand in the files of the functions that build them: 0x00C2BCA0 (`CInstanceRegistry::Update`), 0x00C36390 (`CAmbientZone::ClearEmitterCells`), 0x00C36DB0, 0x00C36E00 and 0x00C36E50 (`CGridCursor::Restart`, `Begin`, `End`). Each of these files defines the visitor's empty destructor once, before the function, so 0x00C2BEE0, 0x00C36730, 0x00C37360, 0x00C37390 and 0x00C373D0 stay strong as at HEAD; the function expands it and the deleting destructor calls it, as in Fable.exe.
- **Four functions that two visitors need** had stand-in names and get the name of their class: `CResourceWorld::SetOrigin` 0x00C361F0 (with `CAmbientCube::ResetDistances` 0x00C457E0) for `CGridBeginVisitor::Visit` 0x00C36C90, and `CAmbientEmitter::ClearCells` 0x00C44B40 (with `CPKArray::RemoveAll` 0x00C61C50) for `CEmitterClearCellsVisitor::Visit` 0x00C36240. Each has exactly one caller in Fable.exe, no table holds one of them, and the member offsets are those of the shared classes: the range at +0x44 and the cube at +0x4C, the cell array at +0x80. The two visitors no longer cast their argument to a local class.

## Names

libpk has no PDB record and no RTTI, so the names of its classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The class names of the items are those of the landed header libpk/CItem.h. The visitors are named for what they do to each entry. No address has two names, and no name stands on two addresses.

Renamed functions of the kit:

- 0x00C1F550 `CHashedRowItem::~CHashedRowItem` (at HEAD `??1CVtable_012b3420_Derived_00c1f550@@QAE@XZ`)
- 0x00C1F5A0 `CHashedListItem::~CHashedListItem` (at HEAD `??1CVtable_012b3420_Derived_00c1f5a0@@QAE@XZ`)
- 0x00C1F5F0 `CHashedTableItem::~CHashedTableItem` (at HEAD `??1CVtable_012b3420_Derived_00c1f5f0@@QAE@XZ`)
- 0x00C1F720 `CKeyedItem::CKeyedItem` (at HEAD `??0CVtable_012b3498@@QAE@PAX@Z`)
- 0x00C1F7E0 `CKeyedRowItem::CKeyedRowItem` (at HEAD `??0CVtable_012b34bc@@QAE@PAX@Z`)
- 0x00C1F8A0 `CKeyedListItem::CKeyedListItem` (at HEAD `??0CVtable_012b34e0@@QAE@PAX@Z`)
- 0x00C1F960 `CKeyedTableItem::CKeyedTableItem` (at HEAD `??0CVtable_012b3504@@QAE@PAX@Z`)
- 0x00C1FA20 `CHashedRowItem::CHashedRowItem` (at HEAD `??0CVtable_012b3528@@QAE@PAX@Z`)
- 0x00C1FB00 `CHashedListItem::CHashedListItem` (at HEAD `??0CVtable_012b354c@@QAE@PAX@Z`)
- 0x00C1FBE0 `CHashedTableItem::CHashedTableItem` (at HEAD `??0CVtable_012b3570@@QAE@PAX@Z`)
- 0x00C1FCC0 `CNamedRowItem::CNamedRowItem` (at HEAD `??0CIntelligentPointer_00c1fcc0@@QAE@PAX0@Z`)
- 0x00C1FD60 `CNamedListItem::CNamedListItem` (at HEAD `??0CIntelligentPointer_00c1fd60@@QAE@PAX0@Z`)
- 0x00C1FE00 `CNamedTableItem::CNamedTableItem` (at HEAD `??0CIntelligentPointer_00c1fe00@@QAE@PAX0@Z`)
- 0x00C1FF00 `CKeyedRowItem::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c1ff00@T@@QAEPAXI@Z`)
- 0x00C1FF20 `CKeyedRowItem::~CKeyedRowItem` (at HEAD `??1CVtable_012b3420_Derived_00c1ff20@@QAE@XZ`)
- 0x00C1FF70 `CKeyedListItem::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c1ff70@T@@QAEPAXI@Z`)
- 0x00C1FF90 `CKeyedListItem::~CKeyedListItem` (at HEAD `??1CVtable_012b3420_Derived_00c1ff90@@QAE@XZ`)
- 0x00C1FFE0 `CKeyedTableItem::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c1ffe0@T@@QAEPAXI@Z`)
- 0x00C20000 `CKeyedTableItem::~CKeyedTableItem` (at HEAD `??1CVtable_012b3420_Derived_00c20000@@QAE@XZ`)
- 0x00C20050 `CHashedRowItem::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c20050@T@@QAEPAXI@Z`)
- 0x00C20070 `CHashedListItem::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c20070@T@@QAEPAXI@Z`)
- 0x00C20090 `CHashedTableItem::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c20090@T@@QAEPAXI@Z`)
- 0x00C200B0 `CNamedRowItem::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c200b0@T@@QAEPAXI@Z`)
- 0x00C200D0 `CNamedRowItem::~CNamedRowItem` (at HEAD `??1SPair_00c200d0@@QAE@XZ`)
- 0x00C20130 `CNamedListItem::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c20130@T@@QAEPAXI@Z`)
- 0x00C20150 `CNamedListItem::~CNamedListItem` (at HEAD `??1SPair_00c20150@@QAE@XZ`)
- 0x00C201B0 `CNamedTableItem::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c201b0@T@@QAEPAXI@Z`)
- 0x00C201D0 `CNamedTableItem::~CNamedTableItem` (at HEAD `??1SPair_00c201d0@@QAE@XZ`)
- 0x00C202A0 `CNamedItem::GetKeyType` (at HEAD `?GetIntMember_00c202a0@T@@QAEHXZ`)
- 0x00C202B0 `CNamedItem::GetName` (at HEAD `?GetMemberAddress_00c202b0@T@@QAEPAUSub@@XZ`)
- 0x00C202D0 `CNamedItem::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2BCA0 `CInstanceRegistry::Update` (at HEAD `?OnActivate@CActivator_00c2bca0@@QAEXXZ`)
- 0x00C2BEE0 `CEmitterDeactivateVisitor::~CEmitterDeactivateVisitor` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2BEF0 `CEmitterDeactivateVisitor::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2bef0@T@@QAEPAXI@Z`)
- 0x00C361F0 `CResourceWorld::SetOrigin` (at HEAD `?Resize@Ctx@@QAEXJ@Z`)
- 0x00C36730 `CEmitterClearCellsVisitor::~CEmitterClearCellsVisitor` (at HEAD `??1T@@QAE@XZ`)
- 0x00C36740 `CEmitterClearCellsVisitor::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C36C80 `CGridRestartVisitor::Visit` (at HEAD `?Visit@CGridRestartVisitor@@UAEXPAX@Z`)
- 0x00C36C90 `CGridBeginVisitor::Visit` (at HEAD `?Visit@CGridBeginVisitor@@UAEXPAX@Z`)
- 0x00C36CA0 `CGridEndVisitor::Visit` (at HEAD `?Visit@CGridEndVisitor@@UAEXPAX@Z`)
- 0x00C36D60 `CGridBeginVisitor::CGridBeginVisitor` (at HEAD `??0CVtable_012b51d0@@QAE@PAX@Z`). Its argument is a `CVector3*`, not HEAD's `void*`: `CGridCursor::Begin(CVector3*)` is the only caller (0x00C36E23), and `Visit` 0x00C36C90 reads the coordinates through the member
- 0x00C37360 `CGridRestartVisitor::~CGridRestartVisitor` (at HEAD `??1T@@QAE@XZ`)
- 0x00C37370 `CGridRestartVisitor::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C37390 `CGridBeginVisitor::~CGridBeginVisitor` (at HEAD `??1T@@QAE@XZ`)
- 0x00C373A0 `CGridBeginVisitor::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c373a0@T@@QAEPAXI@Z`)
- 0x00C373D0 `CGridEndVisitor::~CGridEndVisitor` (at HEAD `??1T@@QAE@XZ`)
- 0x00C373E0 `CGridEndVisitor::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C44B40 `CAmbientEmitter::ClearCells` (at HEAD `?Method_00c44b40@CObject_00c44b40@@QAEXXZ`)
- 0x00C457E0 `CAmbientCube::ResetDistances` (at HEAD `?NewFractalData@CFractal@@QAEXPAUCFractalSource_00c457e0@@@Z`)
- 0x00C61C50 `CPKArray::RemoveAll` (at HEAD `?M@C00c61c50@@QAEXXZ`)

## Headers

New: libpk/CGridCursorVisitors.h. The base of its visitors, libpk/CResourceWorldVisitor.h, came with C_PKTABLES_1.

Changed, by switches that are off by default: libpk/CItem.h gets FABLE_RETAIL_CITEM_ITEM_CTORS (the nine constructors declared). libpk/CGridCursor.h gets FABLE_RETAIL_CGRIDCURSOR_VISITORS. libpk/CEmitterVisitors.h gets FABLE_RETAIL_EMITTER_DEACTIVATE_DTOR_DECL and libpk/CAmbientEmitterVisitors.h gets FABLE_RETAIL_EMITTER_CLEARCELLS_DTOR_DECL (the destructor declared, for the one file that defines it). engine/CAmbientCube.h gets FABLE_RETAIL_AMBIENT_CUBE_RESETDISTANCES, libpk/CResourceLists.h FABLE_RETAIL_CRESOURCEWORLD_SETORIGIN and libpk/CAmbientEvent.h FABLE_RETAIL_AMBIENT_EMITTER_CLEARCELLS (`ResetDistances` in the first, `SetOrigin` and `ApplyFalloff` in the second, two functions in the last). 0x00C36CA0 uses the second in place of a class of its own.

The kit uses headers of C_PKTABLES_1, C_PKLISTS_1, C_PKLISTS_2 and C_PKTABLES_3, which land before it.

Headers that another kit of account C changes too, with the order: libpk/CAmbientEvent.h (before C_PKLISTS_3), libpk/CGridCursor.h (before C_PKLISTS_3), libpk/CItem.h (before C_BANK_CLASS_1).

The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Compiler flags

21 rows get new flags in the catalog (CATALOG_EDITS.tsv):

- from `none` to `/O2 /Oy /W3 /EHsc`: 0x00C2BEE0, 0x00C2BEF0, 0x00C36730, 0x00C36740, 0x00C36D60, 0x00C37360, 0x00C37370, 0x00C37390, 0x00C373A0, 0x00C373D0, 0x00C373E0, 0x00C1FF00, 0x00C1FF70, 0x00C1FFE0, 0x00C20050, 0x00C20070, 0x00C20090, 0x00C200B0, 0x00C20130, 0x00C201B0, 0x00C202D0

All of them are thin rows of a file that has the flags /O2 /Oy /W3 /EHsc at HEAD, and they get the flags of that file. None of the rows has an EH frame of its own.

- The five destructors 0x00C2BEE0, 0x00C36730, 0x00C37360, 0x00C37390 and 0x00C373D0 are targets of their file's own unwind code.
- The five deleting destructors 0x00C2BEF0, 0x00C36740, 0x00C37370, 0x00C373A0 and 0x00C373E0 stand in slot 1 of 0x012B44B0, 0x012B50DC, 0x012B51C8, 0x012B51D0 and 0x012B51D8. The file itself stores four of these tables. 0x012B51D0 is stored only by the constructor 0x00C36D60 (at 0x00C36D66), which 0x00C36E00 calls.
- 0x00C36D60 is that constructor. 0x00C36E00 calls it at 0x00C36E23.
- The ten deleting destructors of the items stand in slot 8 of a class table that the parent's constructor stores:

| row | table | stored at | parent |
|---|---|---|---|
| 0x00C1FF00 | 0x012B34BC | 0x00C1F80C | 0x00C1F7E0 |
| 0x00C1FF70 | 0x012B34E0 | 0x00C1F8CC | 0x00C1F8A0 |
| 0x00C1FFE0 | 0x012B3504 | 0x00C1F98C | 0x00C1F960 |
| 0x00C20050 | 0x012B3528 | 0x00C1FCEC | 0x00C1FCC0 |
| 0x00C20070 | 0x012B354C | 0x00C1FD8C | 0x00C1FD60 |
| 0x00C20090 | 0x012B3570 | 0x00C1FE2C | 0x00C1FE00 |
| 0x00C200B0 | 0x012B3594 | 0x00C1FD0A | 0x00C1FCC0 |
| 0x00C20130 | 0x012B35B8 | 0x00C1FDAA | 0x00C1FD60 |
| 0x00C201B0 | 0x012B35DC | 0x00C1FE4A | 0x00C1FE00 |
| 0x00C202D0 | 0x012B3600 | 0x00C2027A | 0x00C20230 |

The own function of each of these rows is byte-equal to Fable.exe with the flags, and no other function of the files changes. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.

## Callers

OPEN_CALLERS.tsv names two landed callers outside the kit that bind another name for functions of this kit. All of these names stood there at HEAD, and no home had them. `CFactory::Create` 0x00C1EFC0 calls the twelve item constructors by names of its own (`CFactoryProduct_10101` and others); it needs the classes of libpk/CItem.h and is a row for a names kit. 0x00C14DD0 calls `CInstanceRegistry::Update` 0x00C2BCA0 through a local class; it is a row for a names kit as well.

**Rows taken from an editor list.** 0x00C457E0 stood on the list of account A's editor lane ED1 and was taken from there for this kit.

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x00C1FF00, 0x00C1FF20 of 0x00C1F7E0
- 0x00C1FF70, 0x00C1FF90 of 0x00C1F8A0
- 0x00C1FFE0, 0x00C20000 of 0x00C1F960
- 0x00C1F550, 0x00C1FA20, 0x00C20050, 0x00C200B0, 0x00C200D0 of 0x00C1FCC0
- 0x00C1F5A0, 0x00C1FB00, 0x00C20070, 0x00C20130, 0x00C20150 of 0x00C1FD60
- 0x00C1F5F0, 0x00C1FBE0, 0x00C20090, 0x00C201B0, 0x00C201D0 of 0x00C1FE00
- 0x00C1F640, 0x00C202D0 of 0x00C20230
- 0x00C2BEE0, 0x00C2BEF0 of 0x00C2BCA0
- 0x00C36730, 0x00C36740 of 0x00C36390
- 0x00C37360, 0x00C37370 of 0x00C36DB0
- 0x00C36D60, 0x00C37390, 0x00C373A0 of 0x00C36E00
- 0x00C373D0, 0x00C373E0 of 0x00C36E50

## Unwind code: LEAFEQ_SITE.tsv

LEAFEQ_SITE.tsv has 5 lines for 5 unwind rows of 5 functions. At HEAD each of these functions calls several different destructors in its unwind code by one made-up name. Fable.exe calls a different one at each place. A rename has one new name per old name, so the file names each place, and the gate (leafeq_site.py) reads the target of each one in Fable.exe. The unwind rows of one function all hold its whole unwind block, therefore the same places come once per row: the 5 lines are 5 places. The lines were written by a script from the jump targets in Fable.exe. The tables below show the unwind code of each function in the order of Fable.exe, with every jump of its unwind rows; the target can be read at the address of the jump. "No" in the last column: the rename itself gives the name there, or the function called has another old name.

**0x00C1FCC0, CNamedRowItem::CNamedRowItem.** Name at HEAD: `??1CDestructible@@QAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x012127E3 | 0x00C1ED80 | `CItem::~CItem` | yes |
| 2 | 0x012127EB | 0x00C1F550 | `CHashedRowItem::~CHashedRowItem` | no |
| | the unwind rows, each with its number of lines | 0x012127E8: 1 | | |

**0x00C1FD60, CNamedListItem::CNamedListItem.** Name at HEAD: `??1CDestructible@@QAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x01212803 | 0x00C1ED80 | `CItem::~CItem` | yes |
| 2 | 0x0121280B | 0x00C1F5A0 | `CHashedListItem::~CHashedListItem` | no |
| | the unwind rows, each with its number of lines | 0x01212808: 1 | | |

**0x00C1FE00, CNamedTableItem::CNamedTableItem.** Name at HEAD: `??1CDestructible@@QAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x01212823 | 0x00C1ED80 | `CItem::~CItem` | yes |
| 2 | 0x0121282B | 0x00C1F5F0 | `CHashedTableItem::~CHashedTableItem` | no |
| | the unwind rows, each with its number of lines | 0x01212828: 1 | | |

**0x00C20150, CNamedListItem::~CNamedListItem.** Name at HEAD: `??1CBase@@UAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x012128C3 | 0x00C1F5A0 | `CHashedListItem::~CHashedListItem` | no |
| 2 | 0x012128CB | 0x00C1ED80 | `CItem::~CItem` | yes |
| | the unwind rows, each with its number of lines | 0x012128C0: 1 | | |

**0x00C201D0, CNamedTableItem::~CNamedTableItem.** Name at HEAD: `??1CBase@@UAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x012128E3 | 0x00C1F5F0 | `CHashedTableItem::~CHashedTableItem` | no |
| 2 | 0x012128EB | 0x00C1ED80 | `CItem::~CItem` | yes |
| | the unwind rows, each with its number of lines | 0x012128E0: 1 | | |

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** 81 objects of the kit hold class tables. In all of them every slot and every length agrees with Fable.exe (vtgate2.py). Slot 0 of each table was read apart (slot0.py, slotself.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 24 homes, 0x00C1F550, 0x00C1F5A0, 0x00C1F5F0, 0x00C1FF00, 0x00C1FF20, 0x00C1FF70, 0x00C1FF90, 0x00C1FFE0, 0x00C20000, 0x00C20050, 0x00C20070, 0x00C20090, 0x00C200B0, 0x00C200D0, 0x00C20130, 0x00C20150, 0x00C201B0, 0x00C201D0, 0x00C202D0, 0x00C2BEF0, 0x00C36740, 0x00C37370, 0x00C373A0, 0x00C373E0, go from strong to pick-any. 15 of them are deleting destructors (0x00C1FF00 0x00C1FF70 0x00C1FFE0 0x00C20050 0x00C20070 0x00C20090 0x00C200B0 0x00C20130 0x00C201B0 0x00C202D0 0x00C2BEF0 0x00C36740 0x00C37370 0x00C373A0 0x00C373E0), which VC7.1 always makes pick-any. 9 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x00C1F550 0x00C1F5A0 0x00C1F5F0 0x00C1FF20 0x00C1FF90 0x00C20000 0x00C200D0 0x00C20150 0x00C201D0). The 12 unwind rows of such a home change with it: 0x01212680 0x012126A0 0x012126C0 0x01212840 0x01212860 0x01212880 0x012128A0 0x012128A8 0x012128C0 0x012128C8 0x012128E0 0x012128E8. No other home changes.
- **From pick-any to strong (selback.py).** The objects of 0x00C20230 and of its unwind rows 0x012129D0 and 0x012129D8 held a pick-any copy of `CHashedItem::CHashedItem` 0x00C1F640 at HEAD; now they hold it strong. 0x00C20230 is the file of that function; the two unwind rows include it, and 0x00C1F640 itself is a thin row of it and was strong at HEAD too. So the linker takes the home, and step 7b shows no gained double definition.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 92 rows have a test and pass it with the text of the kit (kit_tests.log). The kit changes no test. All of them are host models at HEAD: they check the behaviour of a model and do not link the object of the row. The bytes of every row are proved by the comparison with Fable.exe, not by its test.
- **Rows that include the headers or a changed source (--headers).** 539 landed rows outside the kit include one of the 7 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 92 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 90 addresses that got a name: 59 end as agree_descriptive, 17 end as agree_unverified, 14 end as agree_std.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names with another PDB signature.

**LEFT.tsv.** No line: all 92 rows proved.

**Open work.** One object has two landed names: `CResourceWorld` (its constructor 0x00C364A0) and `CAmbientZone` (`Restart` 0x00C36480 and others). 0x00C36C80 casts from the one to the other, as at HEAD; that is naming work for a later kit.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 34833aa6cb; stage sha d9f560fb76108a11e727ceb64942be4f55e2c1a6.

## Landing

- Queue subject: land: the item classes and the grid visitors of the audio library write whole class tables, 92 rows
- Body: 92 rows, 59 of them edited. The item classes of the event scripts and the visitors of the grid cursor, the ambient zone and the instance registry of the audio library stand on shared classes, so VC7.1 writes all slots of their class tables. The names are descriptive, since the library has no PDB. 21 rows get the /EHsc flag of the file they stand in.
