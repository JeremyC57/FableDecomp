# C_BANKREC_1: the three record visitors of a sound bank write whole class tables

Account C link-first kit, 61 rows. 44 are edited. 17 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys.

## Why

A sound bank holds three lists of records: samples, drivers and events. To write a list, `CRecordList<T>::Transfer` sends a small visitor through it, and the visitor writes each record. At HEAD the three abstract visitors had a class table of one slot (0x012B4964, 0x012B496C, 0x012B4974); in Fable.exe each has two, the visit and the deleting destructor. The classes, the records and the parser they write to had made-up names that contained addresses, two to four for one thing. This kit gives each one class in a shared header, and VC7.1 writes the tables itself.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `CSampleHeaderVisitor` | 0x012B4964 | 2 | 1 | 2 | 0x00C2F3B0 0x00C2F440 |
| `CDriverRecordVisitor` | 0x012B496C | 2 | 1 | 2 | 0x00C2F3E0 0x00C2F460 |
| `CEventRecordVisitor` | 0x012B4974 | 2 | 1 | 2 | 0x00C2F410 0x00C2F480 |
| `CSampleHeaderWriter` | 0x012B497C | 2 | not on the list | 2 | 0x00C2EE20 |
| `CDriverRecordWriter` | 0x012B4984 | 2 | not on the list | 2 | 0x00C2EE40 |
| `CEventRecordWriter` | 0x012B498C | 2 | not on the list | 2 | 0x00C2EE60 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `CSampleHeaderVisitor` 0x012B4964: 0 0x00BFEA08, 1 0x00C2F440
- `CDriverRecordVisitor` 0x012B496C: 0 0x00BFEA08, 1 0x00C2F460
- `CEventRecordVisitor` 0x012B4974: 0 0x00BFEA08, 1 0x00C2F480
- `CSampleHeaderWriter` 0x012B497C: 0 0x00C2ED90, 1 0x00C2F3C0
- `CDriverRecordWriter` 0x012B4984: 0 0x00C2EDC0, 1 0x00C2F3F0
- `CEventRecordWriter` 0x012B498C: 0 0x00C2EDF0, 1 0x00C2F420

**Rows outside the kit that hold one of these tables and are still wrong:**

None.

No row outside this kit holds one of the six tables.

## What changes in the code

| Record | Visitor, table | Writer, table | Transfer |
|---|---|---|---|
| `SSampleHeader` | `CSampleHeaderVisitor`, 0x012B4964 | `CSampleHeaderWriter`, 0x012B497C | 0x00C2F7D0 |
| `SDriverRecord` | `CDriverRecordVisitor`, 0x012B496C | `CDriverRecordWriter`, 0x012B4984 | 0x00C2FA20 |
| `CEventRecord` | `CEventRecordVisitor`, 0x012B4974 | `CEventRecordWriter`, 0x012B498C | 0x00C2FC70 |

- Each writer has its constructor, its visit, its destructor and its deleting destructor as rows. The destructor stands in the file of the Transfer that builds the writer, and it is strong as at HEAD. The two deleting destructors of a pair stand in the file of the writer's constructor.
- The constructors, destructors, deleting destructors and `Serialise` functions of the three records use the records of libpk/CBankProcessor.h.
- `PKSerialiseCParser` has the members `TransferLong` 0x00C31B60, `TransferShort` 0x00C31B70 and `TransferFloat` 0x00C31B80. The type of each comes from the fields that the records send through it, and its size from the body.
- `PKCAutoDeleteArray<unsigned long>` has `Resize` 0x00C31810 and `operator[]` 0x00C2EBC0. Both load the file name of libpk/PKCAutoDeleteArray.h for their error text. Its destructor is 0x00C3B650; the row was landed as `CActiveFile::OnReadFinished`. Fable.exe refers to it once, by the jump at 0x01214E50 in the unwind code of the event record's copy constructor 0x00C3B710, which destroys the values of the record there. The row instantiates the destructor of the shared template, as the landed 0x00C169A0 does for `unsigned short`; a member of a class template is pick-any, so this home goes from strong to pick-any.
- `CBankData::Transfer` 0x00C2EE80 hands on the three lists.

**An older draft.** Account C's builder CB2 had drafted a part of these rows as C_LIBPK_4, which was not finished. The names are the same in both. The tests of eight rows are taken from there.

## Names

libpk has no PDB record and no RTTI, so the names of its classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The names of the records come from the landed libpk/CBankProcessor.h, that of the parser from the trace strings of its landed members (PKSerialiseCParser.cpp). No address has two names, and no name stands on two addresses.

Renamed functions of the kit:

- 0x00C2EBC0 `PKCAutoDeleteArray<unsigned long>::operator[]` (at HEAD `?At@CAutoDeleteArray_00c2ebc0@@QAEPAJK@Z`)
- 0x00C2ED90 `CSampleHeaderWriter::Visit` (at HEAD `?Visit@CUnprovenTransferVisitor_00C2ED90@@UAEXPAVCUnprovenTransferRecord_00C3B850@@@Z`)
- 0x00C2EDC0 `CDriverRecordWriter::Visit` (at HEAD `?Visit@CUnprovenTransferVisitor_00C2EDC0@@UAEXPAVCUnprovenTransferRecord_00C3B970@@@Z`)
- 0x00C2EDF0 `CEventRecordWriter::Visit` (at HEAD `?Visit@CUnprovenTransferVisitor_00C2EDF0@@UAEXPAVCUnprovenTransferRecord_00C3B7A0@@@Z`)
- 0x00C2EE20 `CSampleHeaderWriter::CSampleHeaderWriter` (at HEAD `??0CUnprovenTransferVisitor_00C2ED90@@QAE@PAVPKSerialiseCParser@@@Z`)
- 0x00C2EE40 `CDriverRecordWriter::CDriverRecordWriter` (at HEAD `??0CUnprovenTransferVisitor_00C2EDC0@@QAE@PAVPKSerialiseCParser@@@Z`)
- 0x00C2EE60 `CEventRecordWriter::CEventRecordWriter` (at HEAD `??0CUnprovenTransferVisitor_00C2EDF0@@QAE@PAVPKSerialiseCParser@@@Z`)
- 0x00C2EE80 `CBankData::Transfer` (at HEAD `?Transfer@CPKSerialisedShaderGroup_00c2ee80@@QAEHAAUPKSerialiseCParser@@@Z`)
- 0x00C2EF90 `SSampleHeader::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2ef90@T@@QAEPAXI@Z`)
- 0x00C2EFC0 `SDriverRecord::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2efc0@T@@QAEPAXI@Z`)
- 0x00C2EFF0 `CEventRecord::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2eff0@T@@QAEPAXI@Z`)
- 0x00C2F030 `PKCAutoDelete<SSampleHeader>::~PKCAutoDelete` (at HEAD `??1?$PKCAutoDelete@VCUnprovenTransferRecord_00C3B850@@@@QAE@XZ`)
- 0x00C2F070 `PKCAutoDelete<SSampleHeader>::Release` (at HEAD `?Release@?$PKCAutoDelete@VCUnprovenPKObject_00c2f070@@@@QAEPAVCUnprovenPKObject_00c2f070@@XZ`)
- 0x00C2F150 `PKCAutoDelete<SDriverRecord>::~PKCAutoDelete` (at HEAD `??1?$PKCAutoDelete@VCUnprovenTransferRecord_00C3B970@@@@QAE@XZ`)
- 0x00C2F190 `PKCAutoDelete<SDriverRecord>::Release` (at HEAD `?Release@?$PKCAutoDelete@VCUnprovenPKObject_00c2f190@@@@QAEPAVCUnprovenPKObject_00c2f190@@XZ`)
- 0x00C2F270 `PKCAutoDelete<CEventRecord>::~PKCAutoDelete` (at HEAD `??1?$PKCAutoDelete@VCUnprovenTransferRecord_00C3B7A0@@@@QAE@XZ`)
- 0x00C2F2B0 `PKCAutoDelete<CEventRecord>::Release` (at HEAD `?Release@?$PKCAutoDelete@VCUnprovenPKObject_00c2f2b0@@@@QAEPAVCUnprovenPKObject_00c2f2b0@@XZ`)
- 0x00C2F3B0 `CSampleHeaderWriter::~CSampleHeaderWriter` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2F3C0 `CSampleHeaderWriter::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2F3E0 `CDriverRecordWriter::~CDriverRecordWriter` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2F3F0 `CDriverRecordWriter::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2F410 `CEventRecordWriter::~CEventRecordWriter` (at HEAD `??1T@@QAE@XZ`)
- 0x00C2F420 `CEventRecordWriter::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2f420@T@@QAEPAXI@Z`)
- 0x00C2F440 `CSampleHeaderVisitor::`scalar_deleting_destructor'` (at HEAD `??_GCVtable_012b4964@@UAEPAXI@Z`)
- 0x00C2F460 `CDriverRecordVisitor::`scalar_deleting_destructor'` (at HEAD `??_GCVtable_012b496c@@UAEPAXI@Z`)
- 0x00C2F480 `CEventRecordVisitor::`scalar_deleting_destructor'` (at HEAD `??_GCVtable_012b4974@@UAEPAXI@Z`)
- 0x00C2F7D0 `CRecordList<SSampleHeader>::Transfer` (at HEAD `?Transfer@CUnprovenRecordList_00c2f7d0@@QAE_NPAVPKSerialiseCParser@@@Z`)
- 0x00C2FA20 `CRecordList<SDriverRecord>::Transfer` (at HEAD `?Transfer@CUnprovenRecordList_00c2fa20@@QAE_NPAVPKSerialiseCParser@@@Z`)
- 0x00C2FC70 `CRecordList<CEventRecord>::Transfer` (at HEAD `?Transfer@CUnprovenRecordList_00c2fc70@@QAE_NPAVPKSerialiseCParser@@@Z`)
- 0x00C31810 `PKCAutoDeleteArray<unsigned long>::Resize` (at HEAD `?Resize@CAutoDeleteArray_00c31810@@QAEXK@Z`)
- 0x00C31B60 `PKSerialiseCParser::TransferLong` (at HEAD `?ForwardWithConstant_00c31b60@CMainGameComponent@@QAEXPAX@Z`)
- 0x00C31B70 `PKSerialiseCParser::TransferShort` (at HEAD `?ForwardWithConstant_00c31b70@CMainGameComponent@@QAEXPAX@Z`)
- 0x00C31B80 `PKSerialiseCParser::TransferFloat` (at HEAD `?ForwardWithConstant_00c31b80@CMainGameComponent@@QAEXPAX@Z`)
- 0x00C3B650 `PKCAutoDeleteArray<unsigned long>::~PKCAutoDeleteArray` (at HEAD `?OnReadFinished@CActiveFile@@QAEXXZ`)
- 0x00C3B690 `CEventRecord::CEventRecord` (at HEAD `@FableRet_c3b690@4`)
- 0x00C3B6B0 `CEventRecord::~CEventRecord` (at HEAD `??1CUnprovenTransferRecord_00C3B7A0@@QAE@XZ`)
- 0x00C3B7A0 `CEventRecord::Serialise` (at HEAD `?Serialise@CBankCriteria_00c3b7a0@@QAE_NAAUCPKSerialiseParser_00c3b7a0@@@Z`)
- 0x00C3B840 `SSampleHeader::~SSampleHeader` (at HEAD `??1CUnprovenTransferRecord_00C3B850@@QAE@XZ`)
- 0x00C3B850 `SSampleHeader::Serialise` (at HEAD `?Serialise@CBankSampleInfo_00c3b850@@QAE_NAAUCPKSerialiseParser_00c3b850@@@Z`)
- 0x00C3B930 `SSampleHeader::SSampleHeader` (at HEAD `??0SRecord_00c3b930@@QAE@XZ`)
- 0x00C3B960 `SDriverRecord::~SDriverRecord` (at HEAD `??1CUnprovenTransferRecord_00C3B970@@QAE@XZ`)
- 0x00C3B970 `SDriverRecord::Serialise` (at HEAD `?LoadAllShaders@CComplexShaderSet@X_00c3b970@@QAEHAAUCArchive@2@@Z`)
- 0x00C3BAF0 `SDriverRecord::SDriverRecord` (at HEAD `??0CUnprovenTransferRecord_00C3B970@@QAE@XZ`)

## Headers

New: libpk/CBankRecordVisitors.h (the six visitors). Changed, each by an opt-in that is off by default: engine/PKSerialiseCParser.h (FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER), libpk/PKCAutoDeleteArray.h (FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG: `Resize`, `operator[]` and the array form of operator delete, 0x00BFEB1C, which the `unsigned long` array calls; no landed row outside the kit sets this switch, so none sees it), libpk/CBankProcessor.h (FABLE_RETAIL_SDRIVERRECORD_NAME and the values of the event record) and libpk/CBankRecordLists.h (the declaration of Transfer). `unused` at +0x08 of the driver record is a string and the two bytes at +0x20 are a half-word: `Serialise` 0x00C3B970 sends them so, and the constructor 0x00C3BAF0 clears a half-word.

**Two forms of `CBankData`.** libpk/CBankProcessor.h describes the three record lists of a bank file as `CBankRecordList<T>`. The landed constructors, and now the Transfer functions, belong to `CRecordList<T>` of libpk/CBankRecordLists.h, so a call through the old form would bind a name without a home. The opt-in FABLE_RETAIL_CBANKDATA_RECORD_LISTS gives `CBankData` over `CRecordList<T>` in libpk/CBankRecordLists.h and leaves the old definition in libpk/CBankProcessor.h out, so one file never has both. Only 0x00C2EE80 sets it here. Moving the other users of libpk/CBankProcessor.h to it, and taking the old form out, is open work.

Headers that another kit of account C changes too, with the order: libpk/PKCAutoDeleteArray.h (before C_PKTABLES_7), engine/PKSerialiseCParser.h (before C_BANK_CLASS_1), libpk/CBankProcessor.h (before C_BANK_CLASS_1).

The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Compiler flags

3 rows get new flags in the catalog (CATALOG_EDITS.tsv):

- from `none` to `/O2 /Oy /W3 /EHsc`: 0x00C2F3B0, 0x00C2F3E0, 0x00C2F410

The three destructors of the writers, 0x00C2F3B0, 0x00C2F3E0 and 0x00C2F410, are thin rows of 0x00C2F7D0, 0x00C2FA20 and 0x00C2FC70, which have the flag at HEAD. The unwind code of these files jumps to them (0x01213CF6, 0x01213D46, 0x01213D96).

The own function of each of these rows is byte-equal to Fable.exe with the flags, and no other function of the files changes. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.

## Callers

OPEN_CALLERS.tsv names two landed callers that bind another name for a function of this kit. Both bound that name at HEAD.

- 0x00C17820 calls 0x00C2EE80 as `CMessageEventThingFilter::Test`. The row carries the writer class of the table 0x012B1AA0, which gets its name in C_BANK_CLASS_1 with its other users.
- 0x00C31660 calls 0x00C2EBC0 and 0x00C31810 as members of `CAutoDeleteArray_00c3b7a0`. Its own class has a name with an address too, so it waits for a names kit.

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x00C2F3C0, 0x00C2F440 of 0x00C2EE20
- 0x00C2F3F0, 0x00C2F460 of 0x00C2EE40
- 0x00C2F420, 0x00C2F480 of 0x00C2EE60
- 0x00C2F3B0 of 0x00C2F7D0
- 0x00C2F3E0 of 0x00C2FA20
- 0x00C2F410 of 0x00C2FC70

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** 24 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 9 homes, 0x00C2EBC0, 0x00C2EF90, 0x00C2EFC0, 0x00C2EFF0, 0x00C2F3C0, 0x00C2F3F0, 0x00C2F420, 0x00C31810, 0x00C3B650, go from strong to pick-any. 6 of them are deleting destructors (0x00C2EF90 0x00C2EFC0 0x00C2EFF0 0x00C2F3C0 0x00C2F3F0 0x00C2F420), which VC7.1 always makes pick-any. 1 is a member of a class template (0x00C3B650): the language rule makes it pick-any. 2 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x00C2EBC0 0x00C31810). The 2 unwind rows of such a home change with it: 0x01213C60 0x01214110. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 61 rows have a test and pass it with the text of the kit (kit_tests.log). 60 of the tests are host models: they check the behaviour of a model and do not link the object of the row. The test of 0x00C3B650 compiles the source of its row. The bytes of every row are proved by the comparison with Fable.exe, not by its test.
- **Rows that include the headers or a changed source (--headers).** 120 landed rows outside the kit include one of the 4 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 61 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 66 addresses that got a name: 47 end as agree_descriptive, 13 end as agree_std, 6 end as agree_unverified.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names with another PDB signature.

**LEFT.tsv.** No line: all 61 rows proved. Text hits of old names outside the kit are answered in RESIDUAL_OK.tsv; one of them, `CActiveFile::OnReadFinished` in a comment of 0x0065B598, names a function of another class with the same name.

**Open work.** 0x00C169D0 and 0x00C16B10 are the same two members of `PKCAutoDeleteArray` for `unsigned short` and keep their landed names.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 32a66a0ce8; stage sha 6f86bbea43cf2c24aebfb4381421ec7103834eb5.

## Landing

- Queue subject: land: the three record visitors of a sound bank write whole class tables, 61 rows
- Body: 61 rows, 44 of them edited. The visitors that write the sample, driver and event records of a sound bank stand on shared classes, so VC7.1 writes both slots of their class tables. The records and the parser have one name each. The names are descriptive, since the library has no PDB. Three rows get the /EHsc flag of the file they stand in.
