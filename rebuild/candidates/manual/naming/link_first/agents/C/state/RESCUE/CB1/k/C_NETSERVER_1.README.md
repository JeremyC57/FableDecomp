# C_NETSERVER_1: the constructor of CNetworkServer on the shared header, with the real class table

Account C link-first kit, one row, 0x00415E50, no header, no name, no switch. The row leaves its own model of the class and uses engine/CNetworkServer.h.

**On top.**

- **The section alignment of the row goes from 16 to 1.** It stands in rebuild/oracles/size_stretch.tsv with the neighbours 0x00415E17 and 0x00415E67 (account A, 802fa174bb). Step 4 and step 7d read that line.
- **No exception and no differing copy.** The object holds the constructor, the deleting destructor 0x00415E67 with its 28 bytes and the helper.
- **No inline device.** The `inline_depth(0)` of HEAD's file is gone.
- **The helper is scaffolding** and says so: an explicit instantiation of a function template in an unnamed namespace, never called, so that the object writes the constructor and the table. HEAD's helper ReferenceConstructor was a strong function; the new one is pick-any. Its name, Make, is not retail's.

## What was wrong

HEAD's file had a class of its own with one virtual function, so its object wrote a table of one slot. The table 0x0122ED30 of Fable.exe has two: the deleting destructor 0x00415E67 and CInitBaseClass::Validate 0x0099A340. With the shared class the object writes both.

## Why it is compiled for size

- The deleting destructor 0x00415E67 is in the table that this object writes. In Fable.exe it has 28 bytes and leaves its argument with `pop ecx`, the form for size. Compiled for speed it has 30 bytes.
- In Fable.exe no filler stands before 0x00415E17, 0x00415E50, 0x00415E62, 0x00415E67 or 0x00415E83. FableWin.pdb lists these functions in the same order in one object, main_game_component.obj.
- The pragma stands in `#ifdef _MSC_VER`.

## Names

No name changes. `CNetworkServer::CNetworkServer` stands in FableWin.pdb and Ego_d.pdb. The class records of Ego_r.pdb and FableWin.pdb mark it as made by the compiler, and FableWin.pdb has it without lines; the shared class declares none.

## Test

- **0x00415E50 has a new test that links the row's object.** At HEAD it was a model. The base constructor runs once on the object, before the class table is stored; the constructor returns the object and writes nothing beside it. Then both slots are called through the table: Validate, and the deleting destructor without and with the free (base destructor first, one free).
- **Control.** Four changed objects, all four fail: the store of the table left out, 0 returned, the call of the base constructor left out, the base constructor called with another object.

## Proof

- **Bytes.** The row equals Fable.exe over its whole length, and its references go to the addresses they have in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the row uses.** @@COPIES@@
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Call targets (step 4c).** @@CALLS@@
- **Things (ROWDATA).** @@ROWDATA@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the object of the row): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIG@@

**LEFT.tsv.** @@LEFTX@@

**Not checked.** The game was not run.

## Open work

- None in this row.

## Landing

- Queue subject: land: the constructor of CNetworkServer uses the shared class and writes the real class table
- Body: 1 row. 0x00415E50 leaves its own class for engine/CNetworkServer.h; its object writes both slots of the table 0x0122ED30 and no copy that differs from its home. It is compiled for size like its neighbours, without the inline_depth(0) it had, and has a test on the row's object.
