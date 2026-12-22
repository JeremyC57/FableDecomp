# LIBPK_RECORDLIST (constructors 00c304f0 00c305e0 00c306d0, destructors 00c30550 00c30640 00c30730)
## Names
- `??0?$CBankRecordList@USSampleHeader@@@@QAE@XZ` / `USDriverRecord` / `UCEventRecord`, and `??1...` for the destructors. libpk is in no PDB name set, so the names are DESCRIPTIVE (lines in tables.tsv).
- Sources: landed libpk/CBankProcessor.h has the class CBankRecordList<T>, its comment ties 00c304f0 00c305e0 00c306d0 to it, and CBankData holds three of them at +0x00 +0x10 +0x20 in this record order (read). 00c2eed0 and 00c2ef30 (CBankData constructor and destructor) call the six addresses in this order (read). LIBPK_BANKRECORDS already uses the same class for the Transfer functions.
- Today three spellings: self CTypedContainer_<addr>, callers CRecordList<T>, header CBankRecordList<T>. One change settles all.
## Rows to edit (drafts/<addr>.cpp, 8 files, never compiled)
- Six homes: the most-derived local class becomes `template <> struct __declspec(novtable) CBankRecordList<Record>`; body and the two local bases stay.
- 00c2eed0, 00c2ef30: local template CRecordList -> CBankRecordList.
- 16 unwind funclets include these sources (rows.tsv, follow): regrade; for 12 of them the self_symbols line follows the parent.
## Settled
- The shared header is not included in the homes: its list class has a different base (PKCTRList<T>, implicit destructor) and these rows need the novtable form. Only the name is taken from it.
- One retail body per record type, each with its own vtable (012b4b48, 012b4b90, 012b4bd8): the twins are told apart by the caller's order.
- LIBPK_BANKRECORDS edits 00c30550 00c30640 00c30730 too (item class -> record type). The three drafts here do both edits. Land after it, or in the same kit; if it lands first, only the CBankRecordList part is left to do. Its note "00c2ef30: follow-up" is this sheet.
- If this kit lands first, the destructors of the records (00c3b840 00c3b960 00c3b6b0) do not have the names yet: then keep the item classes as at HEAD.
- No claim lines exist for the eight rows. Tests hold a copy of the row text: respell them with the rows.

STATUS: READY TO TRY (compile the 8 drafts, with or after LIBPK_BANKRECORDS)
