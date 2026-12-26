TITLE='the lists, the event pool and the memory stream of the audio library write whole class tables'
TN={'??_7?$PKCFrallocStatic@UCSoundEvent@@@@6B@':'PKCFrallocStatic<CSoundEvent>'}
WHY='''The audio library (libpk) has a family of typed lists. Each list class derives from `PKCTRKeyedList`, `PKCTRMultiKeyedList` or `PKCTRUnkeyedList`, these from `PKCTRList`, and that from `CTypedListBase`. At HEAD the constructors and destructors of the list classes were landed on small local classes: the class table had one slot, or twelve, in place of 17 or 18, and the class and the table had made-up names such as `CVtable_012b3860`. C_PKLISTS_1 has landed the names of the functions in the slots and the shared headers of the list classes. This kit puts the constructors, destructors and deleting destructors on those classes, so VC7.1 writes the tables itself.

The root table 0x012B1AB0 (`CTypedListBase`) is stored by every list destructor: the store is what is left of the base destructors, which are inline and empty.'''
OUTTEXT='''Rows of the audio library outside this kit still write 0x012B1AB0 with one slot. They are rows of C_PKTABLES_3, C_LISTDEL_1, C_PKTABLES_4, C_BANK_CLASS_1 and C_ATMOS_1: 0x00C09380 0x00C098D0 0x00C0A160 0x00C14F90 0x00C2A9B0 0x00C2BE10 0x00C2CC60 0x00C2DBE0 0x00C30550 0x00C30940 0x00C36590 0x00C37130 0x00C37DA0 0x00C3AC40 0x00C44F80 0x00C46860 0x00C473F0, and the destructors 0x00C227B0 0x00C227C0 0x00C22E80 0x00C22E90 0x00C22EA0 0x00C2ACA0 0x00C2ACB0 of seven `PKCTRList<T>` classes.'''
ITEMS=['''## What changes in the code

- **The list classes** (0x00C25230 to 0x00C255F0, 0x00C30450, 0x00C304A0, 0x00C3B580 and their destructors) are the classes of libpk/CSoundEventLists.h, libpk/CBankRecordLists.h and libpk/CIndexNodeLists.h.
- **The destructors of the base templates** (0x00C227D0 and twelve more) store the root table and return. At HEAD they were free functions or methods of a one-slot class. The compiler writes them in the file of the constructor of the list, where the unwind code needs them.
- **`CSoundEventSet`** (0x00C222D0, 0x00C22520) has the list classes as members, in the order of libpk/CSoundEventSet.h.
- **The pool of the events** is `PKCFrallocStatic<CSoundEvent>` with `CSoundEvent` as a struct, as the landed list functions `PKCTRList<CSoundEvent>` have it.
- **The memory stream**: `CMemoryStream` stands on libpk/IDataStream.h (new). 0x00C31E80 and 0x00C31E90 are the destructor and the deleting destructor of the interface `IDataStream` (0x012B4E00); at HEAD they had names of other classes.
- **`StreamReader::Open`** (0x00C426C0) is slot 1 of 0x012B4F9C. At HEAD it was `CCompressorZlib::SetStreamInput`; the class is that of libpk/CPKRiffReader.h.
- **`CBankProcessor`** (0x00C2E0C0, 0x00C2E140) has the maps `CDriverIndexMap` and `CSampleIndexMap` of libpk/CIndexNodeLists.h as members. `CBankData` is a struct in the name of the constructor, as in the shared header and in its caller 0x00C16CE0.''']
NAMETEXT='''libpk has no PDB record and no RTTI, so the names of its classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The template names come from C_PKLISTS_1, whose README says what they rest on. No address has two names, and no name stands on two addresses.'''
HDRTEXT='''New: libpk/IDataStream.h (the interface and `CMemoryStream`). No landed header changes. The kit uses the new headers of C_PKLISTS_1 (libpk/CSoundEventLists.h, libpk/CBankRecordLists.h, libpk/CIndexNodeLists.h) and libpk/CPKRiffReader.h of C_PKTABLES_1; both kits land before it.'''
FLAGTEXT='''All of them are thin rows of a file that has the flag at HEAD, and they get the flags of that file.

- 14 rows are targets of their file's own unwind code: the 13 destructors of the base templates (0x00C227D0 0x00C227E0 0x00C227F0 0x00C22EB0 0x00C22EC0 0x00C22ED0 0x00C22EE0 0x00C24310 0x00C243C0 0x00C24470 0x00C2FBC0 0x00C2FE10 0x00C3B370) and `~IDataStream` 0x00C31E80.
- 14 deleting destructors stand in the class table that the file stores: slot 4 of the list tables for 0x00C234D0 0x00C234F0 0x00C23510 0x00C24BE0 0x00C24C00 0x00C24C20 0x00C24C40 0x00C25640 0x00C25660 0x00C25680 0x00C303C0 0x00C303E0 0x00C3B620, and slot 1 of 0x012B4E08 for 0x00C32040.
- 0x00C31E90 is slot 1 of 0x012B4E00, which `~IDataStream` stores.
- 13 deleting destructors belong to the base templates: 0x00C24DA0 0x00C24F00 0x00C25050 0x00C25090 0x00C250D0 0x00C25110 0x00C25150 0x00C25190 0x00C251D0 0x00C25210 0x00C30140 0x00C30290 0x00C3B560. No function of the 14 files stores the tables of the base templates in Fable.exe. This is the weakest tie, and it is enough because no byte changes: the object of the file writes each of the 13 by itself, and each is equal to Fable.exe.'''
CALLERS='''OPEN_CALLERS.tsv names one landed caller that binds another name for a function of this kit: 0x00C11D00, the constructor of `CSoundEventManager`, calls 0x00C222D0 as `CSoundEventSet::CSoundEventSet(float, float, float)`. It bound that name at HEAD; C_PKTABLES_4 rebuilds the row. All other callers are rows of the kit or unwind rows of its files.'''
OPEN='''The type records that 0x00C30F60 and 0x00C31230 use for their records differ from each other, as at HEAD. The destructor of `CBankProcessor` (0x00C2E140) and its unwind code destroy the driver index with 0x00C3AC40, which they now call by its proper name `CDriverIndexMap::~CDriverIndexMap`; the landed row 0x00C3AC40 still has a made-up name and gets this one in C_PKTABLES_3, the next kit.'''
SUBJECT='the lists and the memory stream of the audio library write whole class tables'
BODY='The typed lists of the sound events, buffers and bank records, the pool of the sound events and the memory stream of the audio library stand on shared classes, so VC7.1 writes all slots of their class tables. The names are descriptive, since the library has no PDB. 42 rows get the /EHsc flag of the file they stand in.'
# MAY54 BEGIN
ITEMS=ITEMS+['''## The constructors and destructors of the list classes

13 constructors and 13 destructors of the list classes go from strong to pick-any (HOME_CHANGE.tsv; on the MAY list by A's answer of 2026-12-25 18:41 UTC). They are inline functions of the shared headers. Fable.exe has them expanded in the constructor or destructor of the object that owns the list:

| Constructor | Class | Table | In Fable.exe |
|---|---|---|---|
| 0x00C25230 | CPooledResourceList | 0x012B3EC8 | expanded in 0x00C222D0; no caller |
| 0x00C252D0 | CSoundControlList | 0x012B3F10 | called by 0x00C222D0 only |
| 0x00C25370 | CEventSampleList | 0x012B3F58 | called by 0x00C222D0 only |
| 0x00C25410 | CEventPriorityList | 0x012B3AC8 | called by 0x00C222D0 only |
| 0x00C25460 | CListeningEventList | 0x012B3B10 | called by 0x00C222D0 only |
| 0x00C254B0 | CPlaybackPriorityList | 0x012B3B58 | called by 0x00C222D0 only |
| 0x00C25500 | CCachedBufferList | 0x012B3BA8 | expanded in 0x00C222D0; no caller |
| 0x00C25550 | CIdleBufferList | 0x012B3860 | expanded in 0x00C222D0; no caller |
| 0x00C255A0 | CBusyBufferList | 0x012B38A8 | expanded in 0x00C222D0; no caller |
| 0x00C255F0 | CLoadingBufferList | 0x012B38F0 | expanded in 0x00C222D0; no caller |
| 0x00C30450 | CDriverRecordList | 0x012B4B90 | expanded in 0x00C305E0; no caller |
| 0x00C304A0 | CEventRecordList | 0x012B4BD8 | expanded in 0x00C306D0; no caller |
| 0x00C3B580 | CSampleIndexList | 0x012B5650 | expanded in 0x00C3B180; no caller |

| Destructor | Class | Table | Expanded in | Callers in Fable.exe (address of the call or jump) |
|---|---|---|---|---|
| 0x00C22EF0 | CIdleBufferList | 0x012B3860 | 0x00C22520 | the deleting destructor (0x00C234D3); unwind code 0x01212C55, 0x01212D9F |
| 0x00C23120 | CBusyBufferList | 0x012B38A8 | 0x00C22520 | the deleting destructor (0x00C234F3); unwind code 0x01212C6B, 0x01212DAD |
| 0x00C23280 | CLoadingBufferList | 0x012B38F0 | 0x00C22520 | the deleting destructor (0x00C23513); unwind code 0x01212C81, 0x01212DBB |
| 0x00C24520 | CEventPriorityList | 0x012B3AC8 | 0x00C22520 | the deleting destructor (0x00C24BE3); unwind code 0x01212BD5, 0x01212BE3, 0x01212BF1, 0x01212D2F, 0x01212D3D, 0x01212D4B |
| 0x00C24680 | CListeningEventList | 0x012B3B10 | 0x00C22520 | the deleting destructor (0x00C24C03); unwind code 0x01212BFF, 0x01212D59 |
| 0x00C247E0 | CPlaybackPriorityList | 0x012B3B58 | 0x00C22520 | the deleting destructor (0x00C24C23); unwind code 0x01212C29, 0x01212D83 |
| 0x00C249E0 | CCachedBufferList | 0x012B3BA8 | 0x00C22520 | the deleting destructor (0x00C24C43); unwind code 0x01212C3F, 0x01212D91 |
| 0x00C25280 | CPooledResourceList | 0x012B3EC8 | 0x00C22520 | the deleting destructor (0x00C25643); unwind code 0x01212B55, 0x01212CAF |
| 0x00C25320 | CSoundControlList | 0x012B3F10 | 0x00C22520 | the deleting destructor (0x00C25663); unwind code 0x01212BB9, 0x01212D13 |
| 0x00C253C0 | CEventSampleList | 0x012B3F58 | 0x00C22520 | the deleting destructor (0x00C25683); unwind code 0x01212BC7, 0x01212D21 |
| 0x00C30300 | CDriverRecordList | 0x012B4B90 | 0x00C30640 | the deleting destructor (0x00C303C3); unwind code 0x01213EDB, 0x01213EF3 |
| 0x00C30350 | CEventRecordList | 0x012B4BD8 | 0x00C30730 | the deleting destructor (0x00C303E3); unwind code 0x01213F1B, 0x01213F33 |
| 0x00C3B5D0 | CSampleIndexList | 0x012B5650 | 0x00C3B1D0 | the deleting destructor (0x00C3B623); unwind code 0x01214E15 |

That they are inline functions, and not functions of one source file, shows in their order. 0x00C222D0 (`CSoundEventSet`) uses ten list constructors, and the ten stand in Fable.exe in exactly the order in which it uses them, expanded or called alike: 0x00C25230, 0x00C252D0, 0x00C25370, 0x00C25410, 0x00C25460, 0x00C254B0, 0x00C25500, 0x00C25550, 0x00C255A0, 0x00C255F0. The constructors that 0x00C2A8C0 (four) and 0x00C2BD90 (two) use stand in the order of use as well. The destructors of seven of the ten classes stand 0xB20 bytes and more before their constructors. A source file that defines both one after the other does not give that: the compiler wrote them on demand, from inline bodies. The class names are descriptive, each with its line in rebuild/oracles/descriptive_names.tsv.
''']
# MAY54 END
# RECORDLIST BEGIN
ITEMS=ITEMS+['''## The constructors and destructors of `CRecordList<T>`

4 homes, 0x00C305E0, 0x00C30640, 0x00C306D0, 0x00C30730, go from strong to pick-any as well. `CRecordList<T>` is a class template with three item types. In Fable.exe the constructor of `CBankData` (0x00C2EED0) calls the three constructors 0x00C304F0, 0x00C305E0 and 0x00C306D0 one after the other (at 0x00C2EEED, 0x00C2EEFD, 0x00C2EF0A), and they stand in that order, each with its destructor directly behind it (0x00C30550, 0x00C30640, 0x00C30730). As members of a class template they are pick-any. The check of an unwind row takes the change of its parent only from HOME_CHANGE.tsv, so they have lines there; all six are on the MAY list (A, 2026-12-25). The other two are rows of C_PKTABLES_3.''']
# RECORDLIST END
# SLOT4 BEGIN
ITEMS=ITEMS+['''## Tables of the base templates: slot 4 of five of them is open

The new objects also write the tables of the base templates, 18 in all, which no landed row binds: 13 of the keyed, multi-keyed and unkeyed lists and five of `PKCTRList<T>`. Each stands in Fable.exe and was found by a landed or new function in it: the 13 by the deleting destructor in slot 4, the five by `PKCTRList<T>::MorphToArray` in slot 5. TABLE_CHANGES.tsv binds them. VT_ACCEPT.tsv has a record for each row whose object writes one: no landed row binds the address, the library has no type descriptor, every slot was read.

In the five `PKCTRList<T>` tables slot 4 holds the right function, landed under a stand-in name. **Slot 4 of these tables gets its name in C_LISTDEL_1**, the kit after C_PKTABLES_3, and until then the five do not count as finished. All other slots agree.

| Table | Class | Slot 4 |
|---|---|---|
| 0x012B3938 | PKCTRList<CPooledResource> | 0x00C23620 |
| 0x012B3978 | PKCTRList<CSoundControl> | 0x00C23730 |
| 0x012B39B8 | PKCTRList<CSoundEvent> | 0x00C23840 |
| 0x012B39F8 | PKCTRList<CCodaPlayback> | 0x00C23950 |
| 0x012B3A38 | PKCTRList<CStreamBuffer> | 0x00C23990 |''','''## Tests that change

30 tests get one line, `#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG`: 0x00C213C0, 0x00C21620 and the 28 thin rows of the file of 0x00C213C0 (0x00C20720 0x00C20750 0x00C207A0 0x00C207C0 0x00C207F0 0x00C20810 0x00C20BE0 0x00C20CB0 0x00C20DF0 0x00C20EE0 0x00C20EF0 0x00C20F20 0x00C20F40 0x00C20F60 0x00C20FD0 0x00C20FE0 0x00C20FF0 0x00C21000 0x00C21010 0x00C212F0 0x00C21310 0x00C21330 0x00C21360 0x00C216D0 0x00C21700 0x00C21750 0x00C21A20 0x00C21A50). The tests define functions that the row calls. `CSoundEvent` is a struct in the kit, so the names of these functions change, and without the line the tests do not link. They check what they checked before.''']
# SLOT4 END
