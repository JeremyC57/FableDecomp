TITLE='the lists of the atmosphere system and the sound emitter write whole class tables'
TN={'CVtable_012b465c':'the abstract visitor (CVtable_012b465c)'}
WHY='''The atmosphere system of the audio library (libpk) keeps its sounds, map cells and emitters in typed lists. The list classes derive from `PKCTRKeyedList`, `PKCTRMultiKeyedList` or `PKCTRUnkeyedList`, these from `PKCTRList`, and that from `CTypedListBase`. At HEAD the constructors and destructors stood on small local classes: a table had one slot, or twelve, in place of 17 or 18, and most of the classes had made-up names. C_PKLISTS_2 has landed the names of the functions in the slots and the shared headers. This kit puts the constructors, destructors and deleting destructors on those classes, so VC7.1 writes the tables itself.

The root table 0x012B1AB0 (`CTypedListBase`) is stored by every list destructor: the store is what is left of the base destructors, which are inline and empty.'''
OUTTEXT='''0x012B1AB0 is still written with one slot by further rows of the audio library: 0x00C09380 0x00C098D0 0x00C0A160 0x00C14F90 0x00C2CC60 0x00C2DBE0 0x00C44F80 0x00C46860 0x00C473F0. They are rows of C_PKTABLES_4, C_BANK_CLASS_1, C_SYSTEM_LIST_1 and C_ATMOS_1.

0x012B465C is the table of an abstract visitor. 0x00C37F10 writes both slots of it; its class keeps the landed stand-in name until C_ATMOS_1 names the class with its other users.'''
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
HDRTEXT='''New: libpk/CLoadLog.h, libpk/CResourceRegistry.h and libpk/CSoundSystemList.h. No landed header changes. The kit uses the headers of C_PKLISTS_1 and C_PKLISTS_2; both land before it.'''
FLAGTEXT='''All of them are thin rows of a file that has the flag at HEAD, and they get the flags of that file.

- Twelve destructors of the base templates and `~CCreateEntryVisitor` 0x00C37F10 are called by the unwind code of their file, and 0x00C379F0 and 0x00C37BD0 belong to the visitor (see above).
- The deleting destructors of the list classes stand in slot 4 of the table that the file stores, 0x00C37F20 in slot 1 of 0x012B528C.
- Twelve deleting destructors belong to the base templates: 0x00C2B810 0x00C2B850 0x00C2B890 0x00C2B8D0 0x00C2C420 0x00C2C460 0x00C2FFF0 0x00C30DB0 0x00C36A90 0x00C37700 0x00C38240 0x00C3AFD0. No function of these files stores the tables of the base templates in Fable.exe. This is the weakest tie, and it is enough because no byte changes: the object of the file writes each of the twelve by itself, and each is equal to Fable.exe.

0x00C457C0 stood on the list of an editor of account A (ED1); A gave it to this kit.'''
CALLERS='''OPEN_CALLERS.tsv names the landed callers that bind another name for a function of this kit. All of them bound that name at HEAD. They are rows of C_ATMOS_1, C_EVENT_LISTS_1, C_BANK_CLASS_1 and C_PKTABLES_4, or unwind rows of them, and those kits rebuild them. Three callers bound the name that a function had at HEAD, 0x00C2BAB0, 0x00C2BAD0 and 0x00C2BC10; they are rows of this kit and call the new names.

- 0x00C2A490 (C_ATMOS_1): 0x00C364A0, 0x00C372C0
- 0x00C2A5C0 (C_ATMOS_1): 0x00C36590, 0x00C37130
- 0x00C2AA70 (C_ATMOS_1): 0x00C36590
- 0x00C2AA90 (C_ATMOS_1): 0x00C37130
- 0x00C2BB10 (C_ATMOS_1): 0x00C2BAF0, 0x00C37C90, 0x00C38330, 0x00C38350
- 0x00C2BEA0 (C_ATMOS_1): 0x00C37DA0
- 0x012137D0 (C_ATMOS_1): 0x00C38350
- 0x00C172F0 (C_BANK_CLASS_1): 0x00C30940
- 0x00C17640 (C_BANK_CLASS_1): 0x00C30940
- 0x01211E30 (C_BANK_CLASS_1): 0x00C30940
- 0x01211E82 (C_BANK_CLASS_1): 0x00C30940
- 0x00C14E40 (C_EVENT_LISTS_1): 0x00C2A8C0, 0x00C2BD90
- 0x00C14F90 (C_EVENT_LISTS_1): 0x00C2A9B0, 0x00C2BE10
- 0x01215387 (C_PKTABLES_4): 0x00C45750
- 0x012153C0 (C_PKTABLES_4): 0x00C45750
- 0x0121568B (C_PKTABLES_4): 0x00C47E00
- 0x012156AB (C_PKTABLES_4): 0x00C47E00'''
OPEN='''None beyond the rows named above.'''
SUBJECT='the lists of the atmosphere system and the sound emitter write whole class tables'
BODY='The typed lists of the atmosphere system, the load log and the sound emitter of the audio library stand on shared classes, so VC7.1 writes all slots of their class tables. The names are descriptive, since the library has no PDB. 42 rows get the /EHsc flag of the file they stand in.'
