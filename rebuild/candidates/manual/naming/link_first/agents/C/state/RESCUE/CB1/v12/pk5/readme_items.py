TITLE='the item classes and the grid visitors of the audio library write whole class tables'
MORE=[('012b3474','CHashedItem','00c1f640 00c20230 00c202d0'),('012b3600','CNamedItem','00c20230 00c202d0')]
LEN={'012b4160':2}
WHY='''Two groups of classes of the audio library (libpk). At HEAD their constructors stood on small local classes with one virtual function, most of them with made-up names such as `CVtable_012b34bc`, so the class tables had one slot in place of nine or two, and several deleting destructors had the names of other classes.

- **The items** of the event scripts: `CItem` and its nine classes. An item is kept by a number (Keyed), by a hash (Hashed) or by a name (Named), and holds one item, a row, a list or a table. Each table has nine slots.
- **The visitors** that the grid cursor, the ambient zone and the instance registry send over their lists. Each table has two slots: `Visit` or `Invoke`, then the deleting destructor.'''
OUTTEXT='''C_PKTABLES_1 (landed) cured 0x00C2BF10 and 0x00C36700. 0x00C2BF10 comes into this kit again for one line: its helper called the destructor of `CEmitterDeactivateVisitor` and so left a second copy of 0x00C2BEE0 beside the home; it now calls the destructor of `CEmitterVisitor` itself, whose table the row writes. The form is that of the landed 0x00C37EF0. The row's bytes and table do not change.'''
ITEMS=['''## What changes in the code

- **The constructors of the items** (0x00C1F720 to 0x00C1FE00, 0x00C20230) use the classes of libpk/CItem.h, which the slot functions of the items already have. They write the whole table.
- **The destructors of the items** are written by the compiler in Fable.exe. They are thin rows of the file of the constructor, where the unwind code needs them.
- **The deleting destructors of the items** (0x00C1FF00 0x00C1FF70 0x00C1FFE0 0x00C20050 0x00C20070 0x00C20090 0x00C200B0 0x00C20130 0x00C201B0) are thin rows too, of the file of the constructor that stores their class table: that is where VC7.1 writes them. No shared header declares a destructor for the nine item classes or for `CNamedItem`, because no record shows one: libpk has no PDB and no RTTI.
- **`CHashedItem::CHashedItem`** (0x00C1F640) is a thin row of `CNamedItem::CNamedItem` 0x00C20230: that constructor expands it, so its body stands there. Its table 0x012B3474 had one slot in both rows; now it has nine.
- **`CNamedItem`**: 0x00C202A0 is `GetKeyType` (slot 4) and 0x00C202B0 is `GetName` (slot 2) of 0x012B3600. 0x00C202D0 is its deleting destructor (slot 8), a thin row of the constructor 0x00C20230.
- **The visitors** stand in the files of the functions that build them: 0x00C2BCA0 (`CInstanceRegistry::Update`), 0x00C36390 (`CAmbientZone::ClearEmitterCells`), 0x00C36DB0, 0x00C36E00 and 0x00C36E50 (`CGridCursor::Restart`, `Begin`, `End`). Each of these files defines the visitor's empty destructor once, before the function, so 0x00C2BEE0, 0x00C36730, 0x00C37360, 0x00C37390 and 0x00C373D0 stay strong as at HEAD; the function expands it and the deleting destructor calls it, as in Fable.exe.
- **Four functions that two visitors need** had stand-in names and get the name of their class: `CResourceWorld::SetOrigin` 0x00C361F0 (with `CAmbientCube::ResetDistances` 0x00C457E0) for `CGridBeginVisitor::Visit` 0x00C36C90, and `CAmbientEmitter::ClearCells` 0x00C44B40 (with `CPKArray::RemoveAll` 0x00C61C50) for `CEmitterClearCellsVisitor::Visit` 0x00C36240. Each has exactly one caller in Fable.exe, no table holds one of them, and the member offsets are those of the shared classes: the range at +0x44 and the cube at +0x4C, the cell array at +0x80. The two visitors no longer cast their argument to a local class.''']
NAMETEXT='''libpk has no PDB record and no RTTI, so the names of its classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The class names of the items are those of the landed header libpk/CItem.h. The visitors are named for what they do to each entry. No address has two names, and no name stands on two addresses.'''
HDRTEXT='''New: libpk/CGridCursorVisitors.h. The base of its visitors, libpk/CResourceWorldVisitor.h, came with C_PKTABLES_1.

Changed, by switches that are off by default: libpk/CItem.h gets FABLE_RETAIL_CITEM_ITEM_CTORS (the nine constructors declared). libpk/CGridCursor.h gets FABLE_RETAIL_CGRIDCURSOR_VISITORS. libpk/CEmitterVisitors.h gets FABLE_RETAIL_EMITTER_DEACTIVATE_DTOR_DECL and libpk/CAmbientEmitterVisitors.h gets FABLE_RETAIL_EMITTER_CLEARCELLS_DTOR_DECL (the destructor declared, for the one file that defines it). engine/CAmbientCube.h gets FABLE_RETAIL_AMBIENT_CUBE_RESETDISTANCES, libpk/CResourceLists.h FABLE_RETAIL_CRESOURCEWORLD_SETORIGIN and libpk/CAmbientEvent.h FABLE_RETAIL_AMBIENT_EMITTER_CLEARCELLS (`ResetDistances` in the first, `SetOrigin` and `ApplyFalloff` in the second, two functions in the last). 0x00C36CA0 uses the second in place of a class of its own.

The kit uses headers of C_PKTABLES_1, C_PKLISTS_1, C_PKLISTS_2 and C_PKTABLES_3, which land before it.

Headers that another kit of account C changes too, with the order: libpk/CAmbientEvent.h (before C_PKLISTS_3), libpk/CGridCursor.h (before C_PKLISTS_3), libpk/CItem.h (before C_BANK_CLASS_1).'''
FLAGTEXT='''All of them are thin rows of a file that has the flags /O2 /Oy /W3 /EHsc at HEAD, and they get the flags of that file. None of the rows has an EH frame of its own.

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
| 0x00C202D0 | 0x012B3600 | 0x00C2027A | 0x00C20230 |'''
CALLERS='''OPEN_CALLERS.tsv names two landed callers outside the kit that bind another name for functions of this kit. All of these names stood there at HEAD, and no home had them. `CFactory::Create` 0x00C1EFC0 calls the twelve item constructors by names of its own (`CFactoryProduct_10101` and others); it needs the classes of libpk/CItem.h and is a row for a names kit. 0x00C14DD0 calls `CInstanceRegistry::Update` 0x00C2BCA0 through a local class; it is a row for a names kit as well.

**Rows taken from an editor list.** 0x00C457E0 stood on the list of account A's editor lane ED1 and was taken from there for this kit.'''
OPEN='''One object has two landed names: `CResourceWorld` (its constructor 0x00C364A0) and `CAmbientZone` (`Restart` 0x00C36480 and others). 0x00C36C80 casts from the one to the other, as at HEAD; that is naming work for a later kit.'''
SUBJECT='the item classes and the grid visitors of the audio library write whole class tables'
BODY='The item classes of the event scripts and the visitors of the grid cursor, the ambient zone and the instance registry of the audio library stand on shared classes, so VC7.1 writes all slots of their class tables. The names are descriptive, since the library has no PDB. 21 rows get the /EHsc flag of the file they stand in.'
