# NE3_STREAM_UNIT_1: the buffered file stream's constructor and deleting destructor come from the lib_data_stream unit

Built at 98c950652f with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`). Nine rows are edited, seventeen more are in the kit because their objects are compiled from changed files; the function bytes do not change.

**0x009944A0**, CBufferedFileDataOutputStream's constructor, stood on local classes under a name with a pointer (`...@PAVCAFile@@J@Z`), because 0x009971E0 defined an empty function under the real name. The body is now in the unit of 0x00993B50 as Release proc 47 of lib_data_stream.obj, on the shared classes, with the name of Ego_r.pdb and FableWin.pdb (`...@AAVCAFile@@J@Z`), and the row is a thin row.

**0x009971E0**, the scalar deleting destructor (Release proc 118), is a thin row of the same unit. It gets its line in self_symbols.tsv, as the unit's five other deleting destructors have: the constructor stores the class table, so each object of the unit reaches this copy (identical in 0x009944A0 and 0x009971E0, logs/comdat_cmp.log). **Its empty stand-in constructor is gone.** It was a strong symbol under the true name of 0x009944A0: a call by that name could have linked to a constructor that sets nothing. No effect on the game today is known: a search of the landed sources and of Fable.exe's calls and tables finds no user of the constructor.

**Why the unit and not a row of its own:** on the shared headers a separate object emits a second, different copy of `??_GCDataStream`, because retail's copy (0x00996EA0) has ~CDataStream expanded, which only happens in the unit that defines it.

**0x00994510** GetPosition and **0x00994870** Write are slots 2 and 4 of the class table 0x0129A710, which every object of the unit carries now. They stood under stand-in names and are now functions of the shared class with their PDB names. Both are reached only through that table. Write calls 0x00994520 by its landed name Flush. All five slots of the table agree with retail.

**Four slots of the input stream tables** 0x0129A6B0 and 0x0129A758, which the objects of 0x009944A0 and 0x009971E0 carry too now, stood under stand-in names: 0x00405FA0 GetPosition, 0x00995FB0 ReadCompressed and 0x00994D20 ReadNullTerminatedWString of CDataInputStream, 0x00994A40 InternalReadUnbuffered of CCompressedMemoryDataInputStream. All four names are in Ego_r.pdb and FableWin.pdb, and the four rows are reached only through class tables. The last three now stand on the shared classes; GetPosition is inline in the class, so its row is a thin row of the unit. Their bytes equal retail's as before.

**The sixteen other thin rows of the unit** are not edited, but their objects are compiled from the changed file. All 38 functions of the unit's object at HEAD stand in the new object with the same bytes and relocations; the constructor and the deleting destructor are the only ones added (logs/unitcmp.log). 0x00994500 SetPosition is not edited either; it includes the changed header.

**Header.** engine/CBufferedFileDataOutputStream.h: two new opt-ins, FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_CTOR (constructor and destructor) and FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_FLUSH, declarations only.

**Tests.** The tests of 0x009944A0 and 0x009971E0 include the unit and run it; the deleting destructor is taken from the class table that the constructor stores. The tests of 0x00994510 and 0x00994870 include their rows, and so do those of the four input stream rows (they tested copies or nothing before). 49 wrong bodies were tried and none passes (logs/mutants.log); the compiler writes the deleting destructor, so there is no body to change.

**Tracker.** Eight moves to agree_pdb: 0x009944A0 from agree_unverified, 0x00994510 and 0x00994870 from rtti_identified, 0x00994520 from split_fixable (one name left). The four input stream rows from rtti_identified.

## Landing
- Queue subject: `land: the buffered file stream's constructor and deleting destructor come from the lib_data_stream unit (NE3_STREAM_UNIT_1)`
- Body: `0x009944A0 has its PDB name and stands on the shared classes; 0x009971E0 no longer defines an empty constructor under that name; GetPosition and Write of the stream and four slots of the input stream tables have their PDB names.`
