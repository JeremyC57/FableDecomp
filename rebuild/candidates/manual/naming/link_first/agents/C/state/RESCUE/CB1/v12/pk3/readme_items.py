TITLE='the lists of the atmosphere system and the sound emitter write whole class tables'
TN={'CVtable_012b465c':'the abstract visitor (CVtable_012b465c)'}
WHY='''The atmosphere system of the audio library (libpk) keeps its sounds, map cells and emitters in typed lists. The list classes derive from `PKCTRKeyedList`, `PKCTRMultiKeyedList` or `PKCTRUnkeyedList`, these from `PKCTRList`, and that from `CTypedListBase`. At HEAD the constructors and destructors stood on small local classes: a table had one slot, or twelve, in place of 17 or 18, and most of the classes had made-up names. C_PKLISTS_2 has landed the names of the functions in the slots and the shared headers. This kit puts the constructors, destructors and deleting destructors on those classes, so VC7.1 writes the tables itself.

The root table 0x012B1AB0 (`CTypedListBase`) is stored by every list destructor: the store is what is left of the base destructors, which are inline and empty.'''
OUTTEXT='''0x012B1AB0 is still written with one slot by further rows of the audio library: 0x00C09380 0x00C098D0 0x00C0A160 0x00C14F90 0x00C2CC60 0x00C2DBE0 0x00C44F80 0x00C46860 0x00C473F0. They are rows of C_PKLISTS_3, C_BANK_CLASS_1 and C_ATMOS_1.

0x012B465C is the table of an abstract visitor. 0x00C37F10 writes both slots of it; its class keeps the landed stand-in name; C_EVENT_LISTS_1 names that as open work.

**Slot 4 of two tables gets its name in C_LISTDEL_1**, which lands after this kit: 0x00C2ADF0 in 0x012B4190 and 0x00C2AF00 in 0x012B41D0. These rows write the right function there, but its own row still has a made-up name. VT_ACCEPT.tsv has the lines; account A agreed to them (log, 2026-12-26 00:05 UTC). The two tables do not count as finished before that. Slots 8 and 10 of the lists over `CResourceWorld` have their names since C_RESWORLD_1.'''
ITEMS=['''## What changes in the code

- **The list classes** are those of the headers of C_PKLISTS_2: libpk/CResourceLists.h, CGridCursorList.h, CEmitterLists.h, CAmbientEmitterList.h, CAmbientSourceList.h, CAmbientTriggerLists.h, CLoadMessageList.h, and libpk/CIndexNodeLists.h and CBankRecordLists.h of C_PKLISTS_1.
- **`CSoundEmitter`** (0x00C37C90, 0x00C37DA0) writes its table 0x012B5370 with twelve slots, all of them rows of this kit. The slots are those of the shared interface `CSoundControl`.
- **`CResourceRegistry`** and **`CInstanceRegistry`** (0x00C2A8C0, 0x00C2A9B0, 0x00C2BD90, 0x00C2BE10) have their lists as members, from the new header libpk/CResourceRegistry.h.
- **`CGridCursor`** and **`CResourceWorld`** (0x00C37130, 0x00C372C0, 0x00C364A0, 0x00C36590): at HEAD the constructor and the destructor of one class had two different class names. Now each pair has one.
- **`CLoadLog`** (0x00C308F0, 0x00C30940) and `CRecordList<SSampleHeader>` (0x00C304F0, 0x00C30550) are the records of the bank loader.''',
'''## CCreateEntryVisitor

The table 0x012B528C holds 0x00C379F0 and 0x00C37F20. It is stored at one place only, 0x00C37BD8 in the constructor 0x00C37BD0, which `CSoundEmitter::CreateEntriesForSource` 0x00C37C40 calls. So all four rows of the class (0x00C37BD0, 0x00C379F0, 0x00C37F10, 0x00C37F20) hang on 0x00C37C40, whose file they are thin rows of. The file writes the table only through the constructor.

At HEAD 0x00C37BD0 (`CVtable_012b528c`) and 0x00C379F0 (`ForwardToMember_00c379f0`) had made-up names. No PDB and no SDK file has a name for them; the new ones are descriptive and have their lines.''']
NAMETEXT='''libpk has no PDB record and no RTTI, so the names of its classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The template names come from C_PKLISTS_1 and C_PKLISTS_2, whose READMEs say what they rest on. No address has two names, and no name stands on two addresses.'''
HDRTEXT='''New: libpk/CLoadLog.h and libpk/CResourceRegistry.h. libpk/CAmbientSource.h gets one opt-in, FABLE_RETAIL_CAMBIENTSOURCE_LIFETIME, off by default: the constructor, the destructor and the two lists of an ambient source. 0x00C37990, which builds one, had local classes for it and for the emitter; it stands on the shared headers now. The constructor 0x00C47340 gets this name as a function in C_PKLISTS_3, which was to bring the switch and uses it from here. The kit uses the headers of C_PKLISTS_1 and C_PKLISTS_2; both have landed.'''
FLAGTEXT='''All of them are thin rows of a file that has the flag at HEAD, and they get the flags of that file.

- Fourteen destructors of the base templates and `~CCreateEntryVisitor` 0x00C37F10 are called by the unwind code of their file, and 0x00C379F0 and 0x00C37BD0 belong to the visitor (see above).
- The deleting destructors of the list classes stand in slot 4 of the table that the file stores, 0x00C37F20 in slot 1 of 0x012B528C.
- Fourteen deleting destructors belong to the base templates: 0x00C2B810 0x00C2B850 0x00C2B890 0x00C2B8D0 0x00C2C420 0x00C2C460 0x00C2FFF0 0x00C30DB0 0x00C36A90 0x00C37700 0x00C38240 0x00C3AFD0 0x00C45640 0x00C47CF0. No function of these files stores the tables of the base templates in Fable.exe. This is the weakest tie, and it is enough because no byte changes: the object of the file writes each of the fourteen by itself, and each is equal to Fable.exe.

0x00C452C0, 0x00C45640 and 0x00C457C0 stood on the list of an editor of account A (ED1); A gave them to account C.'''
CALLERS='''OPEN_CALLERS.tsv names the landed callers that bind another name for a function of this kit. All of them bound that name at HEAD. They are rows of C_EVENT_LISTS_1, C_ATMOS_1, C_BANK_CLASS_1 and C_PKLISTS_3, or unwind rows of them, and those kits rebuild them. Two callers bound the name that a function had at HEAD, 0x00C2BAB0 and 0x00C2BC10; they are rows of this kit and call the new names.

- 0x00C14E40 (C_ATMOS_1): 0x00C2A8C0, 0x00C2BD90
- 0x00C14F90 (C_ATMOS_1): 0x00C2A9B0, 0x00C2BE10
- 0x00C2A5C0 (C_ATMOS_1): 0x00C36590, 0x00C37130
- 0x00C2AA70 (C_ATMOS_1): 0x00C36590
- 0x00C2AA90 (C_ATMOS_1): 0x00C37130
- 0x00C2BEA0 (C_ATMOS_1): 0x00C37DA0
- 0x00C172F0 (C_BANK_CLASS_1): 0x00C30940
- 0x00C17640 (C_BANK_CLASS_1): 0x00C30940
- 0x01211E30 (C_BANK_CLASS_1): 0x00C30940
- 0x01211E82 (C_BANK_CLASS_1): 0x00C30940
- 0x00C2A490 (C_EVENT_LISTS_1): 0x00C364A0, 0x00C372C0
- 0x00C2BB10 (C_EVENT_LISTS_1): 0x00C2BAF0, 0x00C37C90, 0x00C38330, 0x00C38350
- 0x012137D0 (C_EVENT_LISTS_1): 0x00C38350
- 0x0121537F (C_PKLISTS_3): 0x00C452C0
- 0x01215387 (C_PKLISTS_3): 0x00C45750
- 0x012153C0 (C_PKLISTS_3): 0x00C45750
- 0x012153D9 (C_PKLISTS_3): 0x00C452C0
- 0x01215683 (C_PKLISTS_3): 0x00C478D0
- 0x0121568B (C_PKLISTS_3): 0x00C47E00
- 0x012156AB (C_PKLISTS_3): 0x00C47E00
- 0x012156B6 (C_PKLISTS_3): 0x00C478D0'''
OPEN='''0x00C26670 keeps its landed name with the made-up class `T`. At HEAD 0x00C37980 had the same name; it gets its own here, so the name stands on one address now. The table job for the class name `T` renames 0x00C26670.

Three rows call a function by a name that its own row gets in a later kit; at HEAD they called it by another stand-in:

- 0x00C30550 calls 0x00C3B840 as `SSampleHeader::~SSampleHeader`; its row gets the name in C_BANKREC_1.
- 0x00C37990 calls 0x00C47340 as `CAmbientSource::CAmbientSource`; its row gets the name in C_PKLISTS_3.
- 0x00C37DA0 calls 0x00C37B90 as `CSoundEmitter::DestroyEntry`; its row gets the name in C_PKLISTS_3, together with its other caller 0x00C2BAD0 and with the destructor 0x00C473F0 that it calls. 0x00C37B90 and 0x00C473F0 have one name each at HEAD, which their callers use, so they change in one kit.

The test of 0x00C37990 is a model of the function, as at HEAD.'''
SUBJECT='the lists of the atmosphere system and the sound emitter write whole class tables'
BODY='The typed lists of the atmosphere system, the load log and the sound emitter of the audio library stand on shared classes, so VC7.1 writes all slots of their class tables. The names are descriptive, since the library has no PDB. 46 rows get the /EHsc flag of the file they stand in.'
# MAY54 BEGIN
ITEMS=ITEMS+['''## The constructors and destructors of the list classes

14 constructors and 14 destructors of the list classes go from strong to pick-any (HOME_CHANGE.tsv; on the MAY list by A's answer of 2026-12-25 18:41 UTC). They are inline functions of the shared headers. Fable.exe has them expanded in the constructor or destructor of the object that owns the list:

| Constructor | Class | Table | In Fable.exe |
|---|---|---|---|
| 0x00C2B8F0 | CGridCursorList | 0x012B4460 | expanded in 0x00C2A8C0; no caller |
| 0x00C2B990 | CResourceSoundList | 0x012B4268 | expanded in 0x00C2A8C0; no caller |
| 0x00C2B9E0 | CResourceKeyIndex | 0x012B42B0 | expanded in 0x00C2A8C0; no caller |
| 0x00C2BA30 | CResourceOwnerIndex | 0x012B42F8 | expanded in 0x00C2A8C0; no caller |
| 0x00C2C480 | CEmitterSourceIndex | 0x012B45E8 | expanded in 0x00C2BD90; no caller |
| 0x00C2C520 | CEmitterKeyIndex | 0x012B4510 | expanded in 0x00C2BD90; no caller |
| 0x00C30400 | CSampleHeaderList | 0x012B4B48 | expanded in 0x00C304F0; no caller |
| 0x00C30DD0 | CLoadMessageList | 0x012B4CC0 | expanded in 0x00C308F0; no caller |
| 0x00C36AB0 | CAllocationRegistry | 0x012B5180 | expanded in 0x00C364A0; no caller |
| 0x00C37720 | CResourceWorldList | 0x012B51F0 | expanded in 0x00C372C0; no caller |
| 0x00C38260 | CAmbientSourceList | 0x012B5328 | expanded in 0x00C37C90; no caller |
| 0x00C3AFF0 | CDriverIndexList | 0x012B5578 | expanded in 0x00C3ABF0; no caller |
| 0x00C45700 | CAmbientSoundList | 0x012B7CE8 | expanded in 0x00C44EB0; no caller |
| 0x00C47DB0 | CAmbientChannelList | 0x012B7FD0 | expanded in 0x00C47340; no caller |

| Destructor | Class | Table | Expanded in | Callers in Fable.exe (address of the call or jump) |
|---|---|---|---|---|
| 0x00C2B220 | CResourceSoundList | 0x012B4268 | 0x00C2A9B0 | the deleting destructor (0x00C2B643); unwind code 0x012135F0, 0x0121362B |
| 0x00C2B380 | CResourceKeyIndex | 0x012B42B0 | 0x00C2A9B0 | the deleting destructor (0x00C2B663); unwind code 0x01213603, 0x01213636 |
| 0x00C2B4E0 | CResourceOwnerIndex | 0x012B42F8 | 0x00C2A9B0 | the deleting destructor (0x00C2B683); nothing else |
| 0x00C2B940 | CGridCursorList | 0x012B4460 | 0x00C2A9B0 | the deleting destructor (0x00C2BA83); unwind code 0x012135DD, 0x01213620 |
| 0x00C2C170 | CEmitterKeyIndex | 0x012B4510 | 0x00C2BE10 | the deleting destructor (0x00C2C2D3); nothing else |
| 0x00C2C4D0 | CEmitterSourceIndex | 0x012B45E8 | 0x00C2BE10 | the deleting destructor (0x00C2C573); unwind code 0x01213831, 0x0121384E |
| 0x00C302B0 | CSampleHeaderList | 0x012B4B48 | 0x00C30550 | the deleting destructor (0x00C303A3); unwind code 0x01213E9B, 0x01213EB3 |
| 0x00C30E20 | CLoadMessageList | 0x012B4CC0 | 0x00C30940 | the deleting destructor (0x00C30E73); unwind code 0x01213FB7 |
| 0x00C36B00 | CAllocationRegistry | 0x012B5180 | 0x00C36590 | the deleting destructor (0x00C36B53); unwind code 0x0121447B, 0x01214490 |
| 0x00C37470 | CResourceWorldList | 0x012B51F0 | 0x00C37130 | the deleting destructor (0x00C376C3); unwind code 0x0121459F, 0x012145C4 |
| 0x00C382B0 | CAmbientSourceList | 0x012B5328 | 0x00C37DA0 | the deleting destructor (0x00C38303); unwind code 0x012146B2, 0x012146D2 |
| 0x00C3B040 | CDriverIndexList | 0x012B5578 | 0x00C3AC40 | the deleting destructor (0x00C3B093); unwind code 0x01214D85 |
| 0x00C45750 | CAmbientSoundList | 0x012B7CE8 | 0x00C44F80 | the deleting destructor (0x00C457C3); unwind code 0x0121538D, 0x012153C6 |
| 0x00C47E00 | CAmbientChannelList | 0x012B7FD0 | 0x00C473F0 | the deleting destructor (0x00C47E73); unwind code 0x01215691, 0x012156B1 |

That they are inline functions, and not functions of one source file, shows in their order. 0x00C222D0 (`CSoundEventSet`) uses ten list constructors, and the ten stand in Fable.exe in exactly the order in which it uses them, expanded or called alike: 0x00C25230, 0x00C252D0, 0x00C25370, 0x00C25410, 0x00C25460, 0x00C254B0, 0x00C25500, 0x00C25550, 0x00C255A0, 0x00C255F0. The constructors that 0x00C2A8C0 (four) and 0x00C2BD90 (two) use stand in the order of use as well. The destructors of seven of the ten classes stand 0xB20 bytes and more before their constructors. A source file that defines both one after the other does not give that: the compiler wrote them on demand, from inline bodies. The class names are descriptive, each with its line in rebuild/oracles/descriptive_names.tsv.
''']
# MAY54 END
# RECORDLIST BEGIN
ITEMS=ITEMS+['''## The constructors and destructors of `CRecordList<T>`

2 homes, 0x00C304F0, 0x00C30550, go from strong to pick-any as well. `CRecordList<T>` is a class template with three item types. In Fable.exe the constructor of `CBankData` (0x00C2EED0) calls the three constructors 0x00C304F0, 0x00C305E0 and 0x00C306D0 one after the other (at 0x00C2EEED, 0x00C2EEFD, 0x00C2EF0A), and they stand in that order, each with its destructor directly behind it (0x00C30550, 0x00C30640, 0x00C30730). As members of a class template they are pick-any. The check of an unwind row takes the change of its parent only from HOME_CHANGE.tsv, so they have lines there; all six are on the MAY list (A, 2026-12-25). The other four were rows of C_PKTABLES_2, which has landed.''']
# RECORDLIST END
