# C_PKTABLES_1: classes of the audio library write whole class tables (part 1)

Account C link-first kit, 146 rows. 129 are edited, 15 of them unwind rows with one or two comment lines (see "Step 7b"). The other 17 have no text of their own: they are unwind rows and thin rows that include an edited file, and they come along because their objects change. Most edited texts start from reader R1's drafts and were measured again on the present head.

The tables belong to the game's audio library (libpk) and to the GameCODA library under it. At HEAD each row wrote such a table with one slot, or with stand-in functions in it, from a class of its own. Now seven new and six changed shared headers hold the classes with all their virtual functions, and no table of these classes in any row of the kit differs from Fable.exe in a slot or in length.

Rows that come along: 0x00C4D790, 0x00C4D7D0, 0x00C4D8C0, 0x01212379, 0x012132C0, 0x012132C8, 0x012132D3, 0x012132DE, 0x01213360, 0x01213368, 0x01213373, 0x0121337E, 0x012142D0, 0x012142F0, 0x01214437, 0x01214EC0, 0x01214F40

## The class tables

| Class | Table | Rows of the kit that write it | Slots at HEAD | of them wrong | Slots now | of them wrong |
|---|---|---|---|---|---|---|
| CAllocator | 0x0129D264 | 4 | 1 | 0 | 3 | 0 |
| CVtable_012b1aa8 | 0x012B1AA8 | 1 | 1 | 1 | 2 | 0 |
| CVtable_012b1c90 | 0x012B1C90 | 1 | 1 | 1 | 2 | 0 |
| CDefaultAllocator | 0x012B2AB8 | 2 | 1 | 1 | 3 | 0 |
| CNumericEventTriggerVisitor | 0x012B2F90 | 5 | 1 | 1 | 2 | 0 |
| CTextEventTriggerVisitor | 0x012B2F88 | 5 | 1 | 1 | 2 | 0 |
| CItemVisitor | 0x012B260C | 5 | 1 | 1 | 2 | 0 |
| PKCDefaultFileManager | 0x012B30E4 | 3 | 1 | 1 | 2 | 0 |
| PKCFileManager | 0x012B2FB8 | 6 | 1 | 1 | 2 | 0 |
| CMapNodeAllocator | 0x012B30EC | 1 | 2 | 0 | 2 | 0 |
| CForwardingFileManager | 0x012B3224 | 2 | 1 | 1 | 2 | 0 |
| CVtable_012b3804 | 0x012B3804 | 1 | 1 | 1 | 2 | 0 |
| CVtable_012b380c | 0x012B380C | 1 | 1 | 1 | 2 | 0 |
| PKCWorkerThread | 0x012B4010 | 2 | 1 | 1 | 2 | 0 |
| PKCStreamWorkerThread | 0x012B4024 | 2 | 1 | 1 | 2 | 0 |
| PKCThread | 0x012B4148 | 1 | 1 | 1 | 2 | 0 |
| CVtable_012b4150 | 0x012B4150 | 1 | 1 | 1 | 2 | 0 |
| CVtable_012b4158 | 0x012B4158 | 1 | 1 | 1 | 2 | 0 |
| CEmitterCreateEntryVisitor | 0x012B44B8 | 4 | 1 | 1 | 2 | 0 |
| CEmitterVisitor | 0x012B44A8 | 9 | 1 | 1 | 2 | 0 |
| CEmitterDestroyEntryVisitor | 0x012B44C0 | 4 | 1 | 1 | 2 | 0 |
| CVtable_012b465c | 0x012B465C | 1 | 1 | 1 | 2 | 0 |
| CVtable_012b4c20 | 0x012B4C20 | 1 | 1 | 1 | 2 | 0 |
| CDefaultAudioFile | 0x012B4F4C | 2 | 1 | 1 | 5 | 0 |
| CAudioFile | 0x012B4F38 | 7 | 1 | 1 | 5 | 0 |
| CForwardingAudioFile | 0x012B4F60 | 2 | 1 | 1 | 5 | 0 |
| CSalBufferBase | 0x012B4F74 | 3 | 1 to 2 | 1 | 4 | 0 |
| CSalBuffer | 0x012B4F84 | 3 | 1 | 1 | 4 | 0 |
| StreamReader | 0x012B4F9C | 4 | 1 to 4 | 1 to 2 | 4 | 0 |
| CPKRiffReader | 0x012B4FAC | 3 | 1 | 1 | 4 | 0 |
| CEmitterAddCellVisitor | 0x012B50E4 | 4 | 1 | 1 | 2 | 0 |
| CAmbientEmitterVisitor | 0x012B50C4 | 8 | 1 | 1 | 2 | 0 |
| CAmbientEmitterUpdateVisitor | 0x012B50D4 | 3 | 1 | 1 | 2 | 0 |
| CAmbientSourceUpdateVisitor | 0x012B5284 | 3 | 1 | 1 | 2 | 0 |
| CAmbientSourceVisitor | 0x012B527C | 4 | 1 | 1 | 2 | 0 |
| CCodaRefCounter | 0x012B5860 | 3 | 1 | 1 | 2 | 0 |
| CVtable_012b7bac | 0x012B7BAC | 1 | 1 | 1 | 2 | 0 |
| CVtable_012b7e40 | 0x012B7E40 | 1 | 1 | 1 | 2 | 0 |
| CVtable_012b7e48 | 0x012B7E48 | 1 | 1 | 1 | 2 | 0 |

A table with stand-in slots at HEAD had the length of the row's own class, mostly one slot. The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it. 0x012B1AB0, the root of the typed lists, is not in this kit.

0x00C331A0 wrote a table under the name `CScriptDefinitionManager`, which belongs to another class (0x012C2648). It is the destructor of CSalBuffer and writes 0x012B4F84.

**Rows outside the kit that hold one of these tables:**

- Right already: 0x00C10400 (0x012B260C), 0x00C2A2D0 (0x012B4148), 0x00C31F00 (0x012B4E00), 0x00CD3EC0 (0x012C2648).
- Still short, one slot of a made-up class `T`: 0x00C45070 (0x012B4150, two slots in Fable.exe), 0x00C2BEE0 (0x012B44A8, two), 0x00C2CD40 (0x012B465C, two). They belong to the kit of the 71 rows with that class name.
- Still short: 0x00CD3F00 and 0x00CD4330 (0x012C2648, three slots). This kit only takes the name off a wrong row; the table itself is no part of it.
- 0x00A3EF00 builds the two allocators of the game (0x0129D294, 0x0129D2A4). Its own classes have three slots with stand-in names; C_SOUNDMGR_1 gives it a shared header, together with the six functions of the two classes (0x00A3F960 to 0x00A3F9E0).

LHA::CAllocator's table 0x0129D264 is stored at six places in Fable.exe: 0x00A3E29A (row 0x00A3E290), 0x00A3F9C8 and 0x00A3F9E8 (rows 0x00A3F9C0, 0x00A3F9E0), 0x00C16622 (row 0x00C16620), all of this kit and whole now, and 0x00A3E282 and 0x00A3E314 in the destructor 0x00A3E280 and the constructor 0x00A3E310, which have no landed row.

## Names

87 functions get a new name. libpk has no PDB record and no RTTI, so most of these names are descriptive (rebuild/oracles/descriptive_names.tsv has a line for each). The GameCODA names stand in the vendor's library; only symbol names were read there.

| Class | New name | Name kept | Source of the names |
|---|---|---|---|
| CAgentB_00c2c8f0 | - | 0x00C2BD40 | descriptive (libpk has no PDB and no RTTI) |
| CAmbientEmitter | 0x00C44B50 | - | descriptive, landed name of the class |
| CAmbientEmitterUpdateVisitor | 0x00C366D0 0x00C366E0 | - | descriptive (libpk has no PDB and no RTTI) |
| CAmbientEmitterVisitor | 0x00C36700 | - | descriptive (libpk has no PDB and no RTTI) |
| CAmbientSourceUpdateVisitor | 0x00C37EC0 0x00C37ED0 | - | descriptive (libpk has no PDB and no RTTI) |
| CAmbientSourceVisitor | 0x00C37EF0 | - | descriptive (libpk has no PDB and no RTTI) |
| CAmbientZone | - | 0x00C36340 | descriptive (libpk has no PDB and no RTTI) |
| CAudioFile | 0x00C33000 | - | descriptive (libpk has no PDB and no RTTI) |
| CCodaRefCounter | 0x00C3C590 0x00C3C5B0 0x00C3C5C0 0x00C3C600 | - | one source: GameCODA SDK 2.10, CODAApi.lib |
| CDefaultAllocator | 0x00C16620 0x00C166F0 0x00C16700 0x00C16720 0x00C16730 | - | descriptive; Malloc and Free are the virtual functions of its base LHA::CAllocator in both PDBs |
| CDefaultAudioFile | 0x00C32F30 0x00C32F40 0x00C32F60 0x00C32FC0 0x00C33020 0x00C33040 | - | descriptive (libpk has no PDB and no RTTI) |
| CDispatcherB_00c2c7e0 | - | 0x00C2BCF0 | descriptive (libpk has no PDB and no RTTI) |
| CEmitterAddCellVisitor | 0x00C362D0 0x00C36760 0x00C36770 | 0x00C36250 | descriptive (libpk has no PDB and no RTTI) |
| CEmitterCreateEntryVisitor | 0x00C2BC60 0x00C2BF30 0x00C2BF40 | - | descriptive (libpk has no PDB and no RTTI) |
| CEmitterDestroyEntryVisitor | 0x00C2BC80 0x00C2BF60 0x00C2BF70 | - | descriptive (libpk has no PDB and no RTTI) |
| CEmitterVisitor | 0x00C2BF10 | - | descriptive (libpk has no PDB and no RTTI) |
| CForwardingAudioFile | 0x00C33050 0x00C33070 0x00C33080 0x00C33090 0x00C330A0 0x00C330C0 0x00C330E0 | - | descriptive (libpk has no PDB and no RTTI) |
| CForwardingFileManager | 0x00C1B8B0 0x00C1B930 0x00C1B950 0x00C1B970 0x00C1B990 | - | descriptive (libpk has no PDB and no RTTI) |
| CNumericEventTriggerVisitor | 0x00C19EE0 0x00C19F10 0x00C19F40 | - | descriptive (libpk has no PDB and no RTTI) |
| CPKRiffReader | 0x00C34780 0x00C34790 0x00C427D0 0x00C42850 | - | descriptive (libpk has no PDB and no RTTI) |
| CRequestWorker | 0x00C26C10 | - | descriptive (libpk has no PDB and no RTTI) |
| CSalBuffer | 0x00C331A0 0x00C33330 0x00C3C660 0x00C3C6B0 0x00C3C720 0x00C3C7A0 0x00C3C810 | - | one source: GameCODA SDK 2.10, CODAApi.lib |
| CSalBufferBase | 0x00C33120 0x00C33170 0x00C3C3B0 0x00C3C3E0 0x00C3C450 0x00C3C4B0 0x00C3C4D0 0x00C3C4E0 | - | one source: GameCODA SDK 2.10, CODAApi.lib |
| CSalOpenALBuffer | 0x00C4D850 0x00C4D9B0 0x00C4DC40 | 0x00C4E1B0 | one source: GameCODA SDK 2.10, CODAApi.lib |
| CSequenceTrack | - | 0x00C363E0 | descriptive (libpk has no PDB and no RTTI) |
| CStreamRequestWorker | 0x00C27070 | - | descriptive (libpk has no PDB and no RTTI) |
| CTextEventTriggerVisitor | 0x00C19E90 0x00C19F00 0x00C19F20 | - | descriptive (libpk has no PDB and no RTTI) |
| CTextSlider | - | 0x00C37BF0 | descriptive (libpk has no PDB and no RTTI) |
| CVtable_012b1aa8 | - | 0x00C09B40 | descriptive (libpk has no PDB and no RTTI) |
| CVtable_012b1c90 | - | 0x00C0A100 | descriptive (libpk has no PDB and no RTTI) |
| CVtable_012b3804 | - | 0x00C22E00 | descriptive (libpk has no PDB and no RTTI) |
| CVtable_012b380c | - | 0x00C22E60 | descriptive (libpk has no PDB and no RTTI) |
| CVtable_012b4150 | - | 0x00C2AB70 | descriptive (libpk has no PDB and no RTTI) |
| CVtable_012b4158 | - | 0x00C2AC00 | descriptive (libpk has no PDB and no RTTI) |
| CVtable_012b465c | - | 0x00C2CD70 | descriptive (libpk has no PDB and no RTTI) |
| CVtable_012b4c20 | - | 0x00C30A70 | descriptive (libpk has no PDB and no RTTI) |
| CVtable_012b7bac | - | 0x00C450D0 | descriptive (libpk has no PDB and no RTTI) |
| CVtable_012b7e40 | - | 0x00C47540 | descriptive (libpk has no PDB and no RTTI) |
| CVtable_012b7e48 | - | 0x00C47590 | descriptive (libpk has no PDB and no RTTI) |
| LHA::CAllocator | 0x00A3E290 | - | RTTI .?AVCAllocator@LHA@@; type records of Ego_r.pdb and FableWin.pdb |
| PKCDefaultFileManager | 0x00C19F90 0x00C1ABB0 0x00C1B6B0 | 0x00C1A230 0x00C1AC40 | descriptive (libpk has no PDB and no RTTI) |
| PKCEventTriggers | 0x00C19D90 | - | descriptive; the overridden function GetEventTriggers and its types are those of LHA::CEventTriggers (PDB type records) |
| PKCStreamWorkerThread | 0x00C26EE0 | - | descriptive (libpk has no PDB and no RTTI) |
| PKCThread | 0x00C2A230 0x00C2A270 | - | descriptive (libpk has no PDB and no RTTI) |
| PKCWorkerThread | 0x00C26A80 | - | descriptive (libpk has no PDB and no RTTI) |
| StreamReader | 0x00C34710 0x00C426E0 | - | descriptive (libpk has no PDB and no RTTI) |
| functions | 0x00C3CD00 | 0x00C16690 0x00C166B0 0x00C166D0 0x00C347B0 0x00C36080 0x01224B40 0x0122ADF0 | descriptive (libpk has no PDB and no RTTI) |

The names of the overridden functions come from the base wherever it has a source: LHA::CAllocator and LHA::CEventTriggers::CCallback stand in the type records of Ego_r.pdb and FableWin.pdb.

OPEN_CALLERS.tsv names four landed callers that still bind another name for a function of this kit. None of them binds a name that the kit retires.

- 0x00C094A0 calls the constructor 0x00C1B950 as `CSBAgents::CSBAgents`. C_BANK_CLASS_1 rewrites this row.
- 0x00C26A30 and 0x00C26E90 call the constructors 0x00C26C10 and 0x00C27070 of the two request workers under stand-in class names. C_PKTABLES_4 rewrites both.
- 0x00C37970 calls 0x00C47300 (`CAmbientSource::Update`) through a class with a made-up name. The build took the row out, because libpk/CAmbientSource.h does not declare the function yet; its text stays as at HEAD.

## Headers

New: engine/LHA_CAllocator.h, libpk/CAmbientEmitterVisitors.h, libpk/CDefaultAllocator.h, libpk/CEmitterVisitors.h, libpk/CEventTriggerVisitors.h, libpk/CForwardingAudioFile.h, libpk/CPKRiffReader.h.

Changed, each by a switch that is off by default:

- engine/CSalBuffer.h: `FABLE_RETAIL_CSALBUFFER_METHODS`, the constructors, destructors and virtual functions of CCodaRefCounter, CSalBufferBase and CSalBuffer in slot order.
- engine/CSalOpenALBuffer.h: `FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR` leaves out the declared destructor. Fable.exe destroys the member with no call and no unwind state.
- libpk/CAudioFile.h: `FABLE_RETAIL_CAUDIOFILE_INLINE_DTOR`, the destructor inline.
- libpk/PKCDefaultFileManager.h: `FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS`, the class with its base PKCFileManager. `FABLE_RETAIL_PKCDEFAULTFILEMANAGER_FILE_METHODS` declares four more of its functions.
- libpk/CAmbientEvent.h: `FABLE_RETAIL_AMBIENT_EMITTER_VISITORS`, takes the two visitor classes from libpk/CAmbientEmitterVisitors.h in place of its own two. `FABLE_RETAIL_AMBIENT_EMITTER_ADDCELL` declares CPKArray::Add and CAmbientEmitter::AddCell for 0x00C36250 and 0x00C44B50, which had classes of their own.
- libpk/PKCThread.h: `FABLE_RETAIL_PKCTHREAD_CONSTRUCTORS`, the members and constructors of the thread object and of its two worker threads.

The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Compiler flags

23 rows get /EHsc in the catalog (CATALOG_EDITS.tsv, none before). In Fable.exe each of the nine deleting destructors below is 30 bytes long and calls the destructor. Where the body of the destructor is visible, VC7.1 gives these 30 bytes only with /EHsc; without the flag it expands the destructor into the function, and the result has 31 bytes.

| Deleting destructor | calls | at |
|---|---|---|
| 0x00C19F20 | 0x00C19F00 | 0x00C19F23 |
| 0x00C19F40 | 0x00C19F10 | 0x00C19F43 |
| 0x00C2BF40 | 0x00C2BF30 | 0x00C2BF43 |
| 0x00C2BF70 | 0x00C2BF60 | 0x00C2BF73 |
| 0x00C366E0 | 0x00C366D0 | 0x00C366E3 |
| 0x00C36770 | 0x00C36760 | 0x00C36773 |
| 0x00C37ED0 | 0x00C37EC0 | 0x00C37ED3 |
| 0x00C3C600 | 0x00C3C5C0 | 0x00C3C603 |
| 0x00C3C810 | 0x00C331A0 | 0x00C3C813 |

- The destructors 0x00C19F00, 0x00C19F10, 0x00C2BF30, 0x00C2BF60, 0x00C34780, 0x00C366D0, 0x00C36760 and 0x00C37EC0 are thin rows of files that have the flag at HEAD. Each is called by its deleting destructor (0x00C34780 by 0x00C34790 at 0x00C34793, the others as in the table).
- The constructors 0x00C2BC60, 0x00C2BC80 and 0x00C362D0 are thin rows of their callers 0x00C2BCF0, 0x00C2BD40 and 0x00C363E0, whose files have the flag at HEAD and an unwind state for the visitor in Fable.exe. The files hold the constructor bodies already.
- 0x00C3C5C0 is the destructor that 0x00C3C600 calls. Its object holds a copy of 0x00C3C600, which equals Fable.exe only with the flag. Fable.exe calls it at 0x00C3315A as well (in 0x00C33120), and its unwind code jumps to it at 0x012142D3.

- 0x00C26A80 and 0x00C26EE0 are the deleting destructors of the two worker threads. They are thin rows of the constructors 0x00C26C10 and 0x00C27070, whose files have the flag at HEAD: without it the copy of the constructor in the object of the thin row differs from the constructor itself. Fable.exe calls the destructors at 0x00C26A83 and 0x00C26EE3, and both deleting destructors are equal with the flag.
- 0x00C1B6B0 is a thin row of the destructor 0x00C1A230, whose file has the flag already. It calls that destructor, and its 30 bytes are equal with the flag.
- The places in Fable.exe for the thin rows whose destructors stand in a parent's unwind code: that of 0x00C19D90 jumps to 0x00C19F00 and 0x00C19F10 (at 0x012121BF and 0x012121C7), that of 0x00C347B0 to 0x00C34780 (at 0x01214313).
- The constructors 0x00C26C10 and 0x00C27070 store the tables 0x012B4010 and 0x012B4024 of the worker threads PKCWorkerThread and PKCStreamWorkerThread, whose slot 0 are 0x00C26A80 and 0x00C26EE0: the constructor of the thread is expanded in the constructor of the worker (CRequestWorker, CStreamRequestWorker), and it is the thread that stores the table.

The own function of each of the 23 rows is byte-equal to Fable.exe with the flag. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.

## Thin rows

These rows include the file that emits their function together with the class table, and have no code of their own:

- 0x00C16730 of 0x00C166F0
- 0x00C19F00, 0x00C19F10, 0x00C19F20, 0x00C19F40 of 0x00C19D90
- 0x00C1B6B0 of 0x00C1A230
- 0x00C1B970 of 0x00C1B950
- 0x00C26A80 of 0x00C26C10
- 0x00C26EE0 of 0x00C27070
- 0x00C2BC60, 0x00C2BF30, 0x00C2BF40 of 0x00C2BCF0
- 0x00C2BC80, 0x00C2BF60, 0x00C2BF70 of 0x00C2BD40
- 0x00C33020 of 0x00C32FC0
- 0x00C330C0 of 0x00C330A0
- 0x00C34780 of 0x00C347B0
- 0x00C366D0, 0x00C366E0 of 0x00C36340
- 0x00C362D0, 0x00C36760, 0x00C36770 of 0x00C363E0
- 0x00C37EC0, 0x00C37ED0 of 0x00C37BF0
- 0x00C33170 of 0x00C3C3B0
- 0x00C3C600 of 0x00C3C590
- 0x00C3C810 of 0x00C3C660

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** vtgate2.py and vtown.py read the tables of each object against Fable.exe, slot by slot. slot0.py read the name of slot 0's home for every table: it is the deleting destructor or, in the 13 tables whose first function is another one, the function of that class (`Visit`, `Allocate`, `Open` and so on) under its new name.
- **Copies that the rows use.** usedcopies.py: 0 used copies differ from their home. One unused copy differs from the row with its name, as at HEAD: `??0CRequestQueue@@QAE@J@Z` in 0x00C1AC40 against the object of the unwind row 0x01212420. The copy equals Fable.exe's 0x00C1B6D0.
- **Copies outside the kit (step 6b).** 51 landed objects outside the kit define one of the kit's new names, and all 51 copies are pick-any and identical. 0 clashes, 0 copies that differ. Three pairs are as at HEAD: `??0CRequestQueue@@QAE@J@Z` in 0x00C1AC40 against 0x00C1B6D0 and 0x01212420, and `?GenBuffers@CSalOpenAL@@QAEXIPAI@Z` in 0x00C4DC40 against 0x00C4D870.
- **Selection change (step 7d).** 18 homes, 0x00C16730, 0x00C19F20, 0x00C19F40, 0x00C1B6B0, 0x00C1B970, 0x00C26A80, 0x00C26EE0, 0x00C2BF40, 0x00C2BF70, 0x00C33020, 0x00C330C0, 0x00C33170, 0x00C34790, 0x00C366E0, 0x00C36770, 0x00C37ED0, 0x00C3C600, 0x00C3C810, go from strong to pick-any by the language rule: they are deleting destructors (`??_G`). No other home changes. The eight destructors 0x00C19F00, 0x00C19F10, 0x00C2BF30, 0x00C2BF60, 0x00C34780, 0x00C366D0, 0x00C36760 and 0x00C37EC0 stay strong: each is defined once, in the file of the function that uses it (see Thin rows), and VC7.1 expands it there as Fable.exe does.

- **Step 7b (owner link).** 15 unwind rows of edited files stood outside the kit at first (0x012122B6, 0x012122BE, 0x012122C9, 0x012122D4, 0x012122DF, 0x0121238E, 0x01212396, 0x012123A1, 0x012123A9, 0x012123B4, 0x012123BF, 0x012137FF, 0x01213811, 0x01214310, 0x01214675). Nothing in them is renamed, but their whole source is the #include of a kit row. The gate then linked each of them beside its parent, the same file twice, and read six new names as gained: the constructors and destructors of CEmitterCreateEntryVisitor and CEmitterDestroyEntryVisitor, ~CAmbientSourceUpdateVisitor and ~CPKRiffReader. The kit takes them in with a changed comment: the first line names the parent function by its present name, and where the unwind code destroys a local object the comment names that object and its destructor in Fable.exe. So they are rows of the kit now, and step 7b counts one object per file. Before: 6 names gained. Now: 0 names gained (86 new objects, no LNK2005 line in the link with the kit). These 15 files change in comments only: one or two lines as said, and the "// Flags:" line that the build adds to each file. Proof: the old and the new text were compiled at the same path in the tree of the kit, and objcmp.py finds every section of the two objects the same (15 of 15 sections in the first five, 20 of 20 in the six of 0x00C1AC40, 12 of 12 in the last four).
- **Tests.** All 146 rows have their test and pass it with the kit's text (kit_tests.log).
- **Rows that include the headers or a changed source (--headers).** 266 landed rows include a changed header or a changed source. For 208 the text after the preprocessor is the same as at HEAD; the other 58 are all rows of this kit.
- **Local models.** local_models.py: 140 sources, no stop, 3 lines to review. All three are the row's own class, which it had at HEAD under an address name and which has no shared header, so it got its name and stays local: PKCEventTriggers in 0x00C19D90, CRequestWorker in 0x00C26C10 and CStreamRequestWorker in 0x00C27070. No row lays a new local class over another object (viewcheck: 0): 0x00C3C450 calls CSalContext::ReleaseBufferStream on the CSalPlatform of engine/CSalPlatform.h, and 0x00C19D90, 0x00C19E90 and 0x00C19EE0 use CItemDispatcher and CItem of libpk/CItem.h.

**Names closed.** EXPECTED_MOVES.tsv has 131 addresses. 109 of them end as agree_descriptive, 12 as agree_unverified and 9 as agree_std. One, 0x0129D264 (the table of LHA::CAllocator), goes from split_unknown to split_fixable: 0x00A3F9C0 and 0x00A3F9E0 still use its old name and get the new one in C_SOUNDMGR_1.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names with another PDB signature.

**LEFT.tsv.** Three lines. 0x00C37970 calls 0x00C47300 by its old name; its shared class (libpk/CAmbientSource.h) has no `Update()` yet, so the row stays as at HEAD (OPEN_CALLERS.tsv). 0x00C31E80 and 0x00C31E90 use old names of the table 0x012B4E00 (IDataStream) and come with C_PKTABLES_2.

**Open work.** The object that `CObjectMap::GetScope` 0x00C19680 answers has two landed names, CNamedSet (its return type) and CItemDispatcher (the constructor 0x00C0A6D0, called at 0x00C094F9 and 0x00C0EE27 for the two places it answers); 0x00C19D90 casts from the one to the other. These are two landed names of one object, open naming work for a later names kit. CItemDispatcher is the one we hold to be right: it is the class with the constructor, the destructor 0x00C10320 and both lists; CNamedSet has 16 unknown bytes where the first list stands. 0x0143BB2C and 0x0143BC2C have several names in the landed rows; the kit uses the present ones and does not settle them. engine/CSalOpenAL.h still has a friend line for the stand-in class CAudioBuffer. The home 0x00C426C0, slot 1 of the table of StreamReader, is landed as `CCompressorZlib::SetStreamInput`; the slot and the callers name it `StreamReader::Open`, as at HEAD. The row gets that name in C_PKTABLES_2. Two more callees keep the name that the landed callers use, which is not the name of the landed home: 0x00C3D090 (`CCodaContext::SetError`, called by 0x00C3CD00, as at HEAD) and 0x00C61BE0 (`CPKArray::Add`, called by 0x00C44B50; at HEAD the row called it `CPKArray::GetFramesRemaining`, and the home is landed as `CFixedArray::Add`). The other tables of the library with faults come with C_PKTABLES_2 to _5.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C bf0355359f; stage sha ab03ff4f48a2fb00ea16800bd0ec415629decd98.

## Landing

- Queue subject: land: classes of the audio library write whole class tables, 146 rows
- Body: 146 rows, 129 of them edited. The visitor, file, allocator, thread, stream and sound buffer classes of the audio library have all slots of their class tables, from seven new and six changed shared headers. The buffer classes get their GameCODA names; the others get descriptive names, since the library has no PDB. 23 rows get the /EHsc flag that their deleting destructors show in Fable.exe.
