TITLE='the three record visitors of a sound bank write whole class tables'
TN={}
WHY='''A sound bank holds three lists of records: samples, drivers and events. To write a list, `CRecordList<T>::Transfer` sends a small visitor through it, and the visitor writes each record. At HEAD the three abstract visitors had a class table of one slot (0x012B4964, 0x012B496C, 0x012B4974); in Fable.exe each has two, the visit and the deleting destructor. The classes, the records and the parser they write to had made-up names that contained addresses, two to four for one thing. This kit gives each one class in a shared header, and VC7.1 writes the tables itself.'''
OUTTEXT='''No row outside this kit holds one of the six tables.'''
ITEMS=['''## What changes in the code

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

**An older draft.** Account C's builder CB2 had drafted a part of these rows as C_LIBPK_4, which was not finished. The names are the same in both. The tests of eight rows are taken from there.''']
NAMETEXT='''libpk has no PDB record and no RTTI, so the names of its classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The names of the records come from the landed libpk/CBankProcessor.h, that of the parser from the trace strings of its landed members (PKSerialiseCParser.cpp). No address has two names, and no name stands on two addresses.'''
HDRTEXT='''New: libpk/CBankRecordVisitors.h (the six visitors). Changed, each by an opt-in that is off by default: engine/PKSerialiseCParser.h (FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER), libpk/PKCAutoDeleteArray.h (FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG: `Resize`, `operator[]` and the array form of operator delete, 0x00BFEB1C, which the `unsigned long` array calls; no landed row outside the kit sets this switch, so none sees it), libpk/CBankProcessor.h (FABLE_RETAIL_SDRIVERRECORD_NAME and the values of the event record) and libpk/CBankRecordLists.h (the declaration of Transfer). `unused` at +0x08 of the driver record is a string and the two bytes at +0x20 are a half-word: `Serialise` 0x00C3B970 sends them so, and the constructor 0x00C3BAF0 clears a half-word.

Headers that another kit of account C changes too, with the order: libpk/PKCAutoDeleteArray.h (before C_PKTABLES_7), engine/PKSerialiseCParser.h (before C_BANK_CLASS_1), libpk/CBankProcessor.h (before C_BANK_CLASS_1).'''
FLAGTEXT='''The three destructors of the writers, 0x00C2F3B0, 0x00C2F3E0 and 0x00C2F410, are thin rows of 0x00C2F7D0, 0x00C2FA20 and 0x00C2FC70, which have the flag at HEAD. The unwind code of these files jumps to them (0x01213CF6, 0x01213D46, 0x01213D96).'''
CALLERS='''OPEN_CALLERS.tsv names two landed callers that bind another name for a function of this kit. Both bound that name at HEAD.

- 0x00C17820 calls 0x00C2EE80 as `CMessageEventThingFilter::Test`. The row carries the writer class of the table 0x012B1AA0, which gets its name in C_BANK_CLASS_1 with its other users.
- 0x00C31660 calls 0x00C2EBC0 and 0x00C31810 as members of `CAutoDeleteArray_00c3b7a0`. Its own class has a name with an address too, so it waits for a names kit.'''
OPEN='''0x00C169D0 and 0x00C16B10 are the same two members of `PKCAutoDeleteArray` for `unsigned short` and keep their landed names.'''
SUBJECT='the three record visitors of a sound bank write whole class tables'
BODY='The visitors that write the sample, driver and event records of a sound bank stand on shared classes, so VC7.1 writes both slots of their class tables. The records and the parser have one name each. The names are descriptive, since the library has no PDB. Three rows get the /EHsc flag of the file they stand in.'
