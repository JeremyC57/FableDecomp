# LIBPK_BANKRECORDS
libpk is in none of the three PDB name sets: all names are DESCRIPTIVE and need the descriptive_names lines in tables.tsv.
## Names
- 00c2f070 / 00c2f190 / 00c2f2b0 PKCAutoDelete<SSampleHeader / SDriverRecord / CEventRecord>::Release: the body names PKCAutoDelete.h line 42 (read); the only caller of each fills the CBankData list of that record (read). Record classes are the landed ones of libpk/CBankProcessor.h.
- 00c2f7d0 / 00c2fa20 / 00c2fc70 CBankRecordList<T>::Transfer(PKSerialiseCParser*): spelling of the landed header.
- Constructor, destructor, Serialise of the three records: the header declares them with these addresses (read).
- 00c2ee80 CBankData::Transfer(PKSerialiseCParser&): callers 00c17940 and 00c17820 pass a CBankData (read). 00c17820 SerialiseBankMetaData: spelling its callers 00c17260 and 00c172f0 use (read).
## Rows with a recipe that matches (sr/SR6/recipes/)
- homes/00c2f070.cpp, homes/00c2f190.cpp, homes/00c2f2b0.cpp (explicit instantiation; /EHsc), 00c2f7d0.cpp, 00c2fa20.cpp, 00c2fc70.cpp. They use the landed libpk/PKCAutoDelete.h. The callers' strong Release copies become IDENTICAL.
## Rows to try (no recipe; the six rows above call them by the new names, so they go in the same kit)
- 00c3b930 00c3b840 | 00c3baf0 00c3b960 | 00c3b690 00c3b6b0: rename the local record class. 00c3b690 becomes a constructor (today a fastcall function that returns self). 00c3b960 keeps its local class: +8 is a CString there, the header has `unused`.
- 00c3b850 00c3b970 00c3b7a0: Serialise(PKSerialiseCParser&), token rename with a local `class PKSerialiseCParser { public:` and no include of CBankProcessor.h (its parser class lacks the typed transfers); members TransferSize(unsigned long*) 00c31b50, TransferString(CString&) 00c31b90, IsReading() 00c31960. For 00c31b60 (long), 00c31b70 (unsigned short), 00c31b80 (float) use TransferInt, TransferShort, TransferFloat: those rows have generated names, so new reloc_bindings lines are needed. 00c3b970 returns bool: write one `return a && b && ...;` chain as 00c3b850 does, and keep +22 before +20.
- 00c2f030 00c2f150 00c2f270 (guard destructors) and 00c2ed90 00c2edc0 00c2edf0 (visitors): new T. 00c2ee20 00c2ee40 00c2ee60 (visitor constructors): same record type in Visit, self stays.
- 00c2ee80: as rows.tsv; int -> bool needs the && chain. 00c17820: as rows.tsv. 00c30550 00c30640 00c30730: local item class -> record type.
- 23 unwind funclets include these sources: regrade; where the parent's name changes the self_symbols line follows (tables.tsv).
## Order and holders
- PKAUTO edits 00c17940 too and defines the CBankData instance of the same guard. Land PKAUTO first, then this kit changes `struct PKSerialiseCParser` to `class` in 00c17940.
- 00c2ef90 00c2efc0 00c2eff0 are in A_INFLIGHT.txt: leave them. They call the record destructors by stand-in names at HEAD; send A the three new names.
- 23 of these rows have no claim line (every row without a recipe): claim first.
- 00c2ef30 calls 00c30550 00c30640 00c30730 as CRecordList<T> destructors, their selves differ: sheet LIBPK_RECORDLIST (with or after this kit).
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY TO TRY (six rows match; compile 00c2ee80 and 00c3b970 first, then the token renames)
