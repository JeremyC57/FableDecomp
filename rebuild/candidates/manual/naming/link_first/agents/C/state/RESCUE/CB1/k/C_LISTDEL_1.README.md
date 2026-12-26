# C_LISTDEL_1: the deleting destructors and destructors of seven item lists of the audio library get their class, and the last open slot of their tables its name

Account C link-first kit, 14 rows. All 14 are edited; no landed unwind row includes one of their files. @@THINJOIN@@

## Why

`PKCTRList<T>` is the abstract base of the typed lists of the audio library (libpk/PKCTRList.h), one class table of 16 slots per item type. In seven of its tables the deleting destructor in slot 4 was landed under a stand-in name, on a local class `T` or `CLandscapeBackgroundPatch`. The destructor that each calls was landed as `??1T@@QAE@XZ` on a local class with one virtual function, so it wrote the root table 0x012B1AB0 (`CTypedListBase`, five slots) with one slot. All 14 rows stand on the shared template now, in the form of the landed rows 0x00C2F590 and 0x00C2F380.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `CTypedListBase` | 0x012B1AB0 | 5 | 1 | 5 | 0x00C227B0 0x00C227C0 0x00C22E80 0x00C22E90 0x00C22EA0 0x00C2ACA0 0x00C2ACB0 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `CTypedListBase` 0x012B1AB0: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00C09890

**Rows outside the kit that hold one of these tables and are still wrong:**

- 0x012B1AB0: 0x00C473F0

Rows of the audio library outside this kit still write 0x012B1AB0 with one slot on a class `T`; they belong to the later table kits of the library.

## Which table each function belongs to

| Item type | Table | Slot 4, the deleting destructor | The destructor it calls | Record that ends |
|---|---|---|---|---|
| `CPooledResource` | 0x012B3938 | 0x00C23620 | 0x00C22E80 | VT_ACCEPT.tsv of C_PKTABLES_2 |
| `CSoundControl` | 0x012B3978 | 0x00C23730 | 0x00C22E90 | VT_ACCEPT.tsv of C_PKTABLES_2 |
| `CSoundEvent` | 0x012B39B8 | 0x00C23840 | 0x00C22EA0 | VT_ACCEPT.tsv of C_PKTABLES_2 |
| `CCodaPlayback` | 0x012B39F8 | 0x00C23950 | 0x00C227B0 | VT_ACCEPT.tsv of C_PKTABLES_2 |
| `CStreamBuffer` | 0x012B3A38 | 0x00C23990 | 0x00C227C0 | VT_ACCEPT.tsv of C_PKTABLES_2 |
| `CSoundResource` | 0x012B4190 | 0x00C2ADF0 | 0x00C2ACA0 | VT_ACCEPT.tsv of C_PKTABLES_3 |
| `CResourceWorld` | 0x012B41D0 | 0x00C2AF00 | 0x00C2ACB0 | VT_ACCEPT.tsv of C_PKTABLES_3 |

Each deleting destructor stands in one class table only, slot 4 of the table in its line. Each destructor stores the root table 0x012B1AB0 and has one caller in Fable.exe, the deleting destructor in its line; that tells the item type of both. All 30 tables of `PKCTRList<T>` have a name in slot 4 after this kit and the other kits of the library.

**It ends the open records.** C_PKTABLES_2 and C_PKTABLES_3 bound these seven tables with a wrong name in slot 4. Their VT_ACCEPT.tsv records name slot 4, its address and this kit as the only difference. With this kit the seven tables are equal to Fable.exe in all 16 slots.

## Names

libpk has no PDB record and no RTTI, so the names of its classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The class `PKCTRList<T>` and the seven item types are landed names; the deleting destructor and the destructor follow from the table.

Renamed functions of the kit:

- 0x00C23620 `PKCTRList<CPooledResource>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c23620@T@@QAEPAXI@Z`)
- 0x00C22E80 `PKCTRList<CPooledResource>::~PKCTRList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C23730 `PKCTRList<CSoundControl>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c23730@T@@QAEPAXI@Z`)
- 0x00C22E90 `PKCTRList<CSoundControl>::~PKCTRList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C23840 `PKCTRList<CSoundEvent>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c23840@T@@QAEPAXI@Z`)
- 0x00C22EA0 `PKCTRList<CSoundEvent>::~PKCTRList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C23950 `PKCTRList<CCodaPlayback>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c23950@T@@QAEPAXI@Z`)
- 0x00C227B0 `PKCTRList<CCodaPlayback>::~PKCTRList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C23990 `PKCTRList<CStreamBuffer>::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C227C0 `PKCTRList<CStreamBuffer>::~PKCTRList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2ADF0 `PKCTRList<CSoundResource>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2adf0@T@@QAEPAXI@Z`)
- 0x00C2ACA0 `PKCTRList<CSoundResource>::~PKCTRList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2AF00 `PKCTRList<CResourceWorld>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2af00@T@@QAEPAXI@Z`)
- 0x00C2ACB0 `PKCTRList<CResourceWorld>::~PKCTRList` (at HEAD `??1T@@QAE@XZ`)

## Headers

No header changes. The rows use libpk/PKCTRList.h with its switch FABLE_RETAIL_PKCTRLIST_DTOR.

## Compiler flags

No flags change.

## Callers

No landed row outside the kit calls one of the 14 functions.

## Checks: what must land first

C_PKTABLES_3 (stage sha f9fb86da06a2c6470ef5c60b2c3bef6b938920d2) must land before this kit. It brings the bindings of the two tables 0x012B4190 and 0x012B41D0 and the VT_ACCEPT.tsv records that this kit ends. The two kits edit no file together. This kit was built and pre-checked on a tree that holds C_PKTABLES_3 as accepted; its full gate runs after C_PKTABLES_3 has landed.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Rows that include the headers or a changed source (--headers).** @@INCL@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIGS@@

**LEFT.tsv.** @@LEFTX@@

**Open work.** None in the rows of this kit.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the last open slot of seven list tables of the audio library gets its name, 14 rows
- Body: 14 rows, 14 of them edited. Seven deleting destructors and the seven destructors that they call stood on a local class T. They are members of PKCTRList<T> now, so slot 4 of the seven tables has its name, and the destructors write the root table with its five slots.
