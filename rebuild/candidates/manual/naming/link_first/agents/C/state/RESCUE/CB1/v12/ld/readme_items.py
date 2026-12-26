TITLE='the deleting destructors and destructors of seven item lists of the audio library get their class, and the last open slot of their tables its name'
WHY='''`PKCTRList<T>` is the abstract base of the typed lists of the audio library (libpk/PKCTRList.h), one class table of 16 slots per item type. In seven of its tables the deleting destructor in slot 4 was landed under a stand-in name, on a local class `T` or `CLandscapeBackgroundPatch`. The destructor that each calls was landed as `??1T@@QAE@XZ` on a local class with one virtual function, so it wrote the root table 0x012B1AB0 (`CTypedListBase`, five slots) with one slot. All 14 rows stand on the shared template now, in the form of the landed rows 0x00C2F590 and 0x00C2F380.'''
ITEMS=['''## Which table each function belongs to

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

**It ends the open records.** C_PKTABLES_2 and C_PKTABLES_3 bound these seven tables with a wrong name in slot 4. Their VT_ACCEPT.tsv records name slot 4, its address and this kit as the only difference. With this kit the seven tables are equal to Fable.exe in all 16 slots.''']
OUTTEXT='''Rows of the audio library outside this kit still write 0x012B1AB0 with one slot on a class `T`; they belong to the later table kits of the library.'''
NAMETEXT='''libpk has no PDB record and no RTTI, so the names of its classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The class `PKCTRList<T>` and the seven item types are landed names; the deleting destructor and the destructor follow from the table.'''
HDRTEXT='''No header changes. The rows use libpk/PKCTRList.h with its switch FABLE_RETAIL_PKCTRLIST_DTOR.'''
FLAGTEXT='''No flags change.'''
CALLERS='''No landed row outside the kit calls one of the 14 functions.'''
OPEN='''None in the rows of this kit.'''
SUBJECT='the last open slot of seven list tables of the audio library gets its name'
BODY='Seven deleting destructors and the seven destructors that they call stood on a local class T. They are members of PKCTRList<T> now, so slot 4 of the seven tables has its name, and the destructors write the root table with its five slots.'
