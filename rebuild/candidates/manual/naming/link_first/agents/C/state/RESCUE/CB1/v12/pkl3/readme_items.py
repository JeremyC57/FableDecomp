TITLE='the emitter, the source and the region map of the audio library write whole class tables'
TN={}
WHY='''Three classes of the audio library (libpk) own a sorted list: the ambient emitter its waiting events, the ambient source its triggers, and the region map its nodes. At HEAD the constructors and destructors of these lists stood on small local classes, so the class tables 0x012B7CA0, 0x012B7DF8 and 0x012B7F88 had one or five slots in place of 18, and the owners wrote short tables as well. The functions in the slots are templates of `PKCTRMultiKeyedList` and `PKCTRKeyedList`, which had one-off names. This kit names the functions, puts the three lists and their three owners on shared classes, and VC7.1 writes the tables itself.

The root table 0x012B1AB0 (`CTypedListBase`) is stored by every list destructor: the store is what is left of the base destructors, which are inline and empty.'''
OUTTEXT='''0x012B1AB0 is still written with one slot by further rows of the audio library: 0x00C09380 0x00C098D0 0x00C0A160 0x00C14F90 0x00C2CC60 0x00C2DBE0. They are rows of C_BANK_CLASS_1, C_EVENT_LISTS_1 and C_ATMOS_1.'''
ITEMS=['''## What changes in the code

- **`CAmbientEventList`** (table 0x012B7CA0), **`CAmbientTriggerList`** (0x012B7F88) and **`CRegionNodeList`** (0x012B7DF8) are the three list classes, each with its constructor, destructor and deleting destructor. Fourteen functions of `PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>` and of the same template for `CAmbientTrigger`, and nine of `PKCTRList<SRegionNode>` and `PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>`, are their slots and base destructors.
- **`CAmbientEmitter`** (0x00C44EB0, 0x00C44F80), **`CAmbientSource`** (0x00C47340, 0x00C473F0) and **`CRegionMap`** (0x00C467D0, 0x00C46860) have the lists as members. At HEAD the constructor and the destructor of `CAmbientSource` had two different class names.
- **`CRegionCollector`** (table 0x012B7D64) is the visitor with which `CRegionMap` collects its nodes. Its slot 0 is 0x00C466F0, which calls 0x00C465F0 four times, once for each corner of a cell.''',
'''## Functions that hold no table

Thirteen rows hold none of the tables. They are here because a row that does calls them by a wrong name, or because such a callee does:

- 0x00C36CF0 (`CGridCursor::CountCells`) and 0x00C1E750 (`CDriverGroup::GetOtherDriverCount`) are called by the emitter's constructor 0x00C44EB0. 0x00C1E750 was `C_00c1e750::M`. It stands between the constructor 0x00C1E6D0 and `AddDriver` 0x00C1E780 of `CDriverGroup`, and reads the count of the list at +0x14, whose entries 0x00C44C50 turns into the emitter's events.
- 0x00C465F0 is called by slot 0 of the collector.
- 0x00C47170 and 0x00C471C0 (`ClearTriggers`, `ClearChannels`) are called by the destructor of `CAmbientSource`.
- 0x00C62340, 0x00C62500, 0x00C474B0 (`CAmbientTrigger`) and 0x00C62140, 0x00C62180, 0x00C474D0 (`CAmbientChannel`) are called by these two, or by each other. As members of the shared `CAmbientSource` the two functions call them by the names of the shared classes, which the functions did not have at HEAD.
- 0x00C37B90 (`CSoundEmitter::DestroyEntry`) deletes the entry through the destructor 0x00C473F0 of `CAmbientSource`, and 0x00C2BAD0, slot 0 of the visitor table 0x012B44C0, jumps to 0x00C37B90. They were prepared for C_PKTABLES_3 and wait for this kit, because 0x00C473F0 gets its name here.

The cell that slot 0 of `CRegionCollector` receives is two integers. 0x00C466F0 turns it into two floats with 0x00C620B0, which has landed as `C2DVectorI::ToC2DVectorF`; so the cell is `C2DVectorI` here too. At HEAD this row had a class of its own for it, `CGridCoordinate`. The two functions that scale and add the vectors, 0x00C46F20 and 0x00C46E70, are still called by the stand-in names of HEAD.''']
NAMETEXT='''libpk has no PDB record and no RTTI, so the names of its classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The template names come from C_PKLISTS_1 and C_PKLISTS_2, whose READMEs say what they rest on. No address has two names, and no name stands on two addresses.'''
HDRTEXT='''New: libpk/CAmbientEventItem.h, libpk/CAmbientEventList.h, libpk/CRegionNodeList.h and libpk/CRegionMap.h. Changed, each by an opt-in that is off by default: libpk/CAmbientEvent.h (FABLE_RETAIL_AMBIENT_EMITTER_LIFETIME), CAmbientTrigger.h (FABLE_RETAIL_CAMBIENTTRIGGER_LIFETIME), SRegionLookupKey.h (FABLE_RETAIL_SREGIONLOOKUPKEY_POSITION_CTOR), CGridCursorOwners.h (FABLE_RETAIL_CREGIONMAP_NODES), CGridCursor.h (the declaration of `CountCells`), CDriverGroup.h (FABLE_RETAIL_CDRIVERGROUP_COUNTS) and CRegionVisitors.h (FABLE_RETAIL_C2DVECTORI_TOFLOAT: the declaration of `ToC2DVectorF` 0x00C620B0 in its `C2DVectorI`, which 0x00C466F0 uses in place of a class of its own). 0x00C47340 and 0x00C473F0 use the switch FABLE_RETAIL_CAMBIENTSOURCE_LIFETIME of libpk/CAmbientSource.h, which C_PKTABLES_3 brought in.

Headers that another kit of account C changes too:

- libpk/CAmbientEvent.h, with C_PKTABLES_5 (landed). Its switch FABLE_RETAIL_AMBIENT_EMITTER_CLEARCELLS declares two members, `RemoveAll` 0x00C61C50 of the array and `ClearCells` 0x00C44B40 of the emitter. The switch of this kit, FABLE_RETAIL_AMBIENT_EMITTER_LIFETIME, declares the constructor, the destructor and the other members of the emitter and gives its data members their classes. This kit also moves `CPKVoiceHandle` and `CAmbientEvent` into libpk/CAmbientEventItem.h, which the header includes at the same place.
- libpk/CGridCursor.h, with C_PKTABLES_5 (landed). Its switch FABLE_RETAIL_CGRIDCURSOR_VISITORS takes the class of the visitors from libpk/CResourceWorldVisitor.h. This kit declares `CountCells` 0x00C36CF0, under FABLE_RETAIL_CREGIONMAP_NODES or FABLE_RETAIL_AMBIENT_EMITTER_LIFETIME.
- libpk/CDriverGroup.h, with C_BANK_CLASS_1, which comes later.'''
FLAGTEXT='''All of them are thin rows of a file that has the flag at HEAD, and they get the flags of that file.

- Three destructors of the base templates (0x00C45210, 0x00C46AE0, 0x00C47820) are called by the unwind code of their file.
- 0x00C457A0, 0x00C46D80 and 0x00C47E50 stand in slot 4 of the table that the file stores.
- 0x00C45400, 0x00C46CC0 and 0x00C47AB0 are deleting destructors of the base templates. No function of these files stores the tables of the base templates in Fable.exe. This is the weakest tie, and it is enough because no byte changes: the object of the file writes each of the three by itself, and each is equal to Fable.exe.'''
CALLERS='''OPEN_CALLERS.tsv names four landed callers outside the kit. All bind a name that no home had at HEAD. 0x00C37990 and 0x00C37DA0 are rows of C_PKTABLES_3, which landed before the functions they call got their names: `CAmbientSource`'s constructor 0x00C47340 and `CSoundEmitter::DestroyEntry` 0x00C37B90. 0x00C37E80 is an unreferenced deleting destructor of `CAmbientSource` on the stand-in class `T`. 0x00C621B0 (`CAmbientChannel::Update`) calls `ReleaseHandle` 0x00C62180 through a local class. All four are rows for a names kit.

**Rows taken from an editor list.** 13 rows stood on the list of account A's editor lane ED1 and were taken from there for this kit, since they write or hold these class tables: 0x00C45210 0x00C457A0 0x00C465F0 0x00C466F0 0x00C469C0 0x00C46AC0 0x00C46AE0 0x00C46D80 0x00C471C0 0x00C474B0 0x00C47820 0x00C47E50 0x00C62500.'''
OPEN='''The handle table that 0x00C62180 and 0x00C62500 get from their source has a stand-in class of its own in each of the two rows, as at HEAD.'''
SUBJECT='the emitter, the source and the region map of the audio library write whole class tables'
BODY='The lists of waiting events, triggers and region nodes, and the three classes that own them, stand on shared classes, so VC7.1 writes all slots of their class tables. The names are descriptive, since the library has no PDB. 9 rows get the /EHsc flag of the file they stand in.'
