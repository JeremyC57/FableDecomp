TITLE='the item classes and the grid visitors of the audio library write whole class tables'
MORE=[('012b3474','CHashedItem','00c1f640 00c20230 00c202d0'),('012b3600','CNamedItem','00c20230 00c202d0')]
LEN={'012b4160':2}
WHY='''Two groups of classes of the audio library (libpk). At HEAD their constructors stood on small local classes with one virtual function, most of them with made-up names such as `CVtable_012b34bc`, so the class tables had one slot in place of nine or two, and several deleting destructors had the names of other classes.

- **The items** of the event scripts: `CItem` and its nine classes. An item is kept by a number (Keyed), by a hash (Hashed) or by a name (Named), and holds one item, a row, a list or a table. Each table has nine slots.
- **The visitors** that the grid cursor, the ambient zone and the instance registry send over their lists. Each table has two slots: `Visit` or `Invoke`, then the deleting destructor.'''
OUTTEXT='''The rows 0x00C2BF10 and 0x00C36700 are cured by C_PKTABLES_1, which lands before this kit.'''
ITEMS=['''## What changes in the code

- **The constructors of the items** (0x00C1F720 to 0x00C1FE00, 0x00C20230) use the classes of libpk/CItem.h, which the slot functions of the items already have. They write the whole table.
- **The destructors of the items** are written by the compiler in Fable.exe. They are thin rows of the file of the constructor, where the unwind code needs them.
- **The deleting destructors of the items** call the destructor out of line. In their files the destructor is declared only, and a small helper in an anonymous namespace makes the compiler write the table and with it the deleting destructor. The helper has the mark "Fidelity: scaffolding, not retail".
- **`CHashedItem::CHashedItem`** (0x00C1F640) is a thin row of `CNamedItem::CNamedItem` 0x00C20230: that constructor expands it, so its body stands there. Its table 0x012B3474 had one slot in both rows; now it has nine.
- **`CNamedItem`**: 0x00C202A0 is `GetKeyType` (slot 4) and 0x00C202B0 is `GetName` (slot 2) of 0x012B3600. 0x00C202D0 is its deleting destructor (slot 8).
- **The visitors** stand in the files of the functions that build them: 0x00C2BCA0 (`CInstanceRegistry::Update`), 0x00C36390 (`CAmbientZone::ClearEmitterCells`), 0x00C36DB0, 0x00C36E00 and 0x00C36E50 (`CGridCursor::Restart`, `Begin`, `End`). Each of these files defines the visitor's empty destructor once, before the function, so 0x00C2BEE0, 0x00C36730, 0x00C37360, 0x00C37390 and 0x00C373D0 stay strong as at HEAD; the function expands it and the deleting destructor calls it, as in Fable.exe.
- **Four functions that two visitors need** had stand-in names and get the name of their class: `CResourceWorld::SetOrigin` 0x00C361F0 (with `CAmbientCube::ResetDistances` 0x00C457E0) for `CGridBeginVisitor::Visit` 0x00C36C90, and `CAmbientEmitter::ClearCells` 0x00C44B40 (with `CPKArray::RemoveAll` 0x00C61C50) for `CEmitterClearCellsVisitor::Visit` 0x00C36240. Each has exactly one caller in Fable.exe, no table holds one of them, and the member offsets are those of the shared classes: the range at +0x44 and the cube at +0x4C, the cell array at +0x80. The two visitors no longer cast their argument to a local class.''']
NAMETEXT='''libpk has no PDB record and no RTTI, so the names of its classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The class names of the items are those of the landed header libpk/CItem.h. The visitors are named for what they do to each entry. No address has two names, and no name stands on two addresses.'''
HDRTEXT='''New: libpk/CGridCursorVisitors.h and libpk/CResourceWorldVisitor.h.

Changed, by switches that are off by default: libpk/CItem.h gets FABLE_RETAIL_CITEM_ITEM_CTORS (the constructors declared), FABLE_RETAIL_CITEM_ITEM_DTORS (the destructors declared, for the files of the deleting destructors) and FABLE_RETAIL_CITEM_EMIT_VFTABLE (the constructor that the helpers use). libpk/CGridCursor.h gets FABLE_RETAIL_CGRIDCURSOR_VISITORS. libpk/CEmitterVisitors.h gets FABLE_RETAIL_EMITTER_DEACTIVATE_DTOR_DECL and libpk/CAmbientEmitterVisitors.h gets FABLE_RETAIL_EMITTER_CLEARCELLS_DTOR_DECL (the destructor declared, for the one file that defines it). engine/CAmbientCube.h gets FABLE_RETAIL_AMBIENT_CUBE_RESETDISTANCES, libpk/CResourceLists.h FABLE_RETAIL_CRESOURCEWORLD_SETORIGIN and libpk/CAmbientEvent.h FABLE_RETAIL_AMBIENT_EMITTER_CLEARCELLS (one function declared each, two in the last).

The kit uses headers of C_PKTABLES_1, C_PKLISTS_1, C_PKLISTS_2 and C_PKTABLES_3, which land before it.'''
FLAGTEXT='''All of them are thin rows of a file that has the flags /O2 /Oy /W3 /EHsc at HEAD, and they get the flags of that file. None of the rows has an EH frame of its own.

- The five destructors 0x00C2BEE0, 0x00C36730, 0x00C37360, 0x00C37390 and 0x00C373D0 are targets of their file's own unwind code.
- The five deleting destructors 0x00C2BEF0, 0x00C36740, 0x00C37370, 0x00C373A0 and 0x00C373E0 stand in slot 1 of 0x012B44B0, 0x012B50DC, 0x012B51C8, 0x012B51D0 and 0x012B51D8. The file itself stores four of these tables. 0x012B51D0 is stored only by the constructor 0x00C36D60 (at 0x00C36D66), which 0x00C36E00 calls.
- 0x00C36D60 is that constructor. 0x00C36E00 calls it at 0x00C36E23.'''
CALLERS='''@@OPENC@@'''
OPEN='''One object has two landed names: `CResourceWorld` (its constructor 0x00C364A0) and `CAmbientZone` (`Restart` 0x00C36480 and others). 0x00C36C80 casts from the one to the other, as at HEAD; that is naming work for a later kit.'''
SUBJECT='the item classes and the grid visitors of the audio library write whole class tables'
BODY='The item classes of the event scripts and the visitors of the grid cursor, the ambient zone and the instance registry of the audio library stand on shared classes, so VC7.1 writes all slots of their class tables. The names are descriptive, since the library has no PDB. 11 rows get the /EHsc flag of the file they stand in.'
