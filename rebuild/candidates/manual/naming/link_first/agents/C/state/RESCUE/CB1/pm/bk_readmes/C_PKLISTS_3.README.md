# C_PKLISTS_3: the emitter, the source and the region map of the audio library write whole class tables

Account C link-first kit, 85 rows. 55 are edited. 30 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. @@THINJOIN@@

## Why

Three classes of the audio library (libpk) own a sorted list: the ambient emitter its waiting events, the ambient source its triggers, and the region map its nodes. At HEAD the constructors and destructors of these lists stood on small local classes, so the class tables 0x012B7CA0, 0x012B7DF8 and 0x012B7F88 had one or five slots in place of 18, and the owners wrote short tables as well. The functions in the slots are templates of `PKCTRMultiKeyedList` and `PKCTRKeyedList`, which had one-off names. This kit names the functions, puts the three lists and their three owners on shared classes, and VC7.1 writes the tables itself.

The root table 0x012B1AB0 (`CTypedListBase`) is stored by every list destructor: the store is what is left of the base destructors, which are inline and empty.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `CTypedListBase` | 0x012B1AB0 | 5 | 1 | 5 | 0x00C44F80 0x00C45210 0x00C456B0 0x00C46860 0x00C469C0 0x00C46AE0 0x00C46D30 0x00C473F0 0x00C47820 0x00C47D60 |
| `PKCTRAllocator` | 0x012B2F60 | 10 | not on the list | 10 | 0x00C467D0 |
| `CAmbientEventList` | 0x012B7CA0 | 18 | 1 | 18 | 0x00C44F80 0x00C45660 0x00C456B0 |
| `CAmbientSoundList` | 0x012B7CE8 | 17 | 1 | 17 | 0x00C44EB0 0x00C44F80 |
| `CRegionNodeList` | 0x012B7DF8 | 18 | 12 | 18 | 0x00C46860 0x00C46CE0 0x00C46D30 |
| `CAmbientTriggerList` | 0x012B7F88 | 18 | 1 | 18 | 0x00C47340 0x00C473F0 0x00C47D10 0x00C47D60 |
| `CAmbientChannelList` | 0x012B7FD0 | 17 | 1 | 17 | 0x00C47340 0x00C473F0 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `CTypedListBase` 0x012B1AB0: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00C09890
- `PKCTRAllocator` 0x012B2F60: 0 0x00C19640, 1 0x00C19650, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00BFEA08, 5 0x00BFEA08, 6 0x00BFEA08, 7 0x00BFEA08, 8 0x00BFEA08, 9 0x00BFEA08
- `CAmbientEventList` 0x012B7CA0: 0 0x00C45380, 1 0x00C453A0, 2 0x00C453C0, 3 0x00C453E0, 4 0x00C457A0, 5 0x00C45120, 6 0x00C45130, 7 0x00C45140, 8 0x00C45160, 9 0x00C45180, 10 0x00C45220, 11 0x00C451A0, 12 0x00C451B0, 13 0x00C451C0, 14 0x00C451D0, 15 0x00C451E0, 16 0x00C452F0, 17 0x00C45360
- `CAmbientSoundList` 0x012B7CE8: 0 0x00C454B0, 1 0x00C454D0, 2 0x00C454E0, 3 0x00C45590, 4 0x00C457C0, 5 0x00C2AD20, 6 0x00C2AD30, 7 0x00C2AD40, 8 0x00C2AD60, 9 0x00C2AD80, 10 0x00C2B030, 11 0x00C2ADA0, 12 0x00C2ADB0, 13 0x00C2ADC0, 14 0x00C2ADD0, 15 0x00C2ADE0, 16 0x00C45440
- `CRegionNodeList` 0x012B7DF8: 0 0x00C46C40, 1 0x00C46C60, 2 0x00C46C80, 3 0x00C46CA0, 4 0x00C46D80, 5 0x00C469F0, 6 0x00C46A00, 7 0x00C46A10, 8 0x00C46A30, 9 0x00C46A50, 10 0x00C46AF0, 11 0x00C46A70, 12 0x00C46A80, 13 0x00C46A90, 14 0x00C46AA0, 15 0x00C46AB0, 16 0x00C46BB0, 17 0x00C46C20
- `CAmbientTriggerList` 0x012B7F88: 0 0x00C47A30, 1 0x00C47A50, 2 0x00C47A70, 3 0x00C47A90, 4 0x00C47E50, 5 0x00C47620, 6 0x00C47630, 7 0x00C47640, 8 0x00C47660, 9 0x00C47680, 10 0x00C47830, 11 0x00C476A0, 12 0x00C476B0, 13 0x00C476C0, 14 0x00C476D0, 15 0x00C476E0, 16 0x00C479A0, 17 0x00C47A10
- `CAmbientChannelList` 0x012B7FD0: 0 0x00C47B60, 1 0x00C47B80, 2 0x00C47B90, 3 0x00C47C40, 4 0x00C47E70, 5 0x00C47730, 6 0x00C47740, 7 0x00C47750, 8 0x00C47770, 9 0x00C47790, 10 0x00C478E0, 11 0x00C477B0, 12 0x00C477C0, 13 0x00C477D0, 14 0x00C477E0, 15 0x00C477F0, 16 0x00C47AF0

**Rows outside the kit that hold one of these tables and are still wrong:**

None.

0x012B1AB0 is still written with one slot by further rows of the audio library: 0x00C09380 0x00C098D0 0x00C0A160 0x00C14F90 0x00C2CC60 0x00C2DBE0. They are rows of C_BANK_CLASS_1, C_EVENT_LISTS_1 and C_ATMOS_1.

## What changes in the code

- **`CAmbientEventList`** (table 0x012B7CA0), **`CAmbientTriggerList`** (0x012B7F88) and **`CRegionNodeList`** (0x012B7DF8) are the three list classes, each with its constructor, destructor and deleting destructor. Fourteen functions of `PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>` and of the same template for `CAmbientTrigger`, and nine of `PKCTRList<SRegionNode>` and `PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>`, are their slots and base destructors.
- **`CAmbientEmitter`** (0x00C44EB0, 0x00C44F80), **`CAmbientSource`** (0x00C47340, 0x00C473F0) and **`CRegionMap`** (0x00C467D0, 0x00C46860) have the lists as members. At HEAD the constructor and the destructor of `CAmbientSource` had two different class names.
- **`CRegionCollector`** (table 0x012B7D64) is the visitor with which `CRegionMap` collects its nodes. Its slot 0 is 0x00C466F0, which calls 0x00C465F0 four times, once for each corner of a cell.

## Functions that hold no table

Thirteen rows hold none of the tables. They are here because a row that does calls them by a wrong name, or because such a callee does:

- 0x00C36CF0 (`CGridCursor::CountCells`) and 0x00C1E750 (`CDriverGroup::GetOtherDriverCount`) are called by the emitter's constructor 0x00C44EB0. 0x00C1E750 was `C_00c1e750::M`. It stands between the constructor 0x00C1E6D0 and `AddDriver` 0x00C1E780 of `CDriverGroup`, and reads the count of the list at +0x14, whose entries 0x00C44C50 turns into the emitter's events.
- 0x00C465F0 is called by slot 0 of the collector.
- 0x00C47170 and 0x00C471C0 (`ClearTriggers`, `ClearChannels`) are called by the destructor of `CAmbientSource`.
- 0x00C62340, 0x00C62500, 0x00C474B0 (`CAmbientTrigger`) and 0x00C62140, 0x00C62180, 0x00C474D0 (`CAmbientChannel`) are called by these two, or by each other. As members of the shared `CAmbientSource` the two functions call them by the names of the shared classes, which the functions did not have at HEAD.
- 0x00C37B90 (`CSoundEmitter::DestroyEntry`) deletes the entry through the destructor 0x00C473F0 of `CAmbientSource`, and 0x00C2BAD0, slot 0 of the visitor table 0x012B44C0, jumps to 0x00C37B90. They were prepared for C_PKTABLES_3 and wait for this kit, because 0x00C473F0 gets its name here.

The cell that slot 0 of `CRegionCollector` receives is two integers. 0x00C466F0 turns it into two floats with 0x00C620B0, which has landed as `C2DVectorI::ToC2DVectorF`; so the cell is `C2DVectorI` here too. At HEAD this row had a class of its own for it, `CGridCoordinate`. The two functions that scale and add the vectors, 0x00C46F20 and 0x00C46E70, are still called by the stand-in names of HEAD.

## Names

libpk has no PDB record and no RTTI, so the names of its classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The template names come from C_PKLISTS_1 and C_PKLISTS_2, whose READMEs say what they rest on. No address has two names, and no name stands on two addresses.

Renamed functions of the kit:

- 0x00C1E750 `CDriverGroup::GetOtherDriverCount` (at HEAD `?M@C_00c1e750@@QAEKXZ`)
- 0x00C36CF0 `CGridCursor::CountCells` (at HEAD `?CheckThingAlive@CScriptContext_00c36cf0@@QAEJPAX@Z`)
- 0x00C37B90 `CSoundEmitter::DestroyEntry` (at HEAD `?DestroyEntry@CEntryHost_00c37b90@@QAEXPAX@Z`)
- 0x00C45210 `PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::~PKCTRMultiKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C452F0 `PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::TransferAllFrom` (at HEAD `?TransferAllFrom@CAmbientEventList@@UAEXPAV?$PKCTRList@VCAmbientEvent@@@@@Z`)
- 0x00C45360 `PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::FindByKey` (at HEAD `?ForwardToMemberVirtual_00c45360@T@@QAEXH@Z`)
- 0x00C45380 `PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::IsEqual` (at HEAD `?PKCTRList_IsEqual_00c45380@@YG_NPAX0@Z`)
- 0x00C453A0 `PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::IsLess` (at HEAD `?IsLess@CAmbientEventList@@UBEHPBX0@Z`)
- 0x00C453C0 `PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::IsKeyEqual` (at HEAD `?PKCTRList_IsKeyEqual_00c453c0@@YG_NPAUA@@PAUB@@@Z`)
- 0x00C453E0 `PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::IsKeyLess` (at HEAD `?PKCTRList_IsKeyLess_00c453e0@@YGHPAUA@@PAUB@@@Z`)
- 0x00C45400 `PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c45400@T@@QAEPAXI@Z`)
- 0x00C45660 `CAmbientEventList::CAmbientEventList` (at HEAD `??0CVtable_012b7ca0@@QAE@PAX@Z`)
- 0x00C456B0 `CAmbientEventList::~CAmbientEventList` (at HEAD `??1CVtable_012b7ca0@@QAE@XZ`)
- 0x00C457A0 `CAmbientEventList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C465F0 `CRegionCollector::MarkRegion` (at HEAD `?MarkRegion@CRegionTracker_00c465f0@@QAEXPBUSRegionKey_00c465f0@@J@Z`)
- 0x00C466F0 `CRegionCollector::Visit` (at HEAD `?AddGridCorners@CGridCornerAccumulator@@QAEXPBUCGridCoordinate@@@Z`)
- 0x00C46860 `CRegionMap::~CRegionMap` (at HEAD `??1CVarState_00c37050@@QAE@XZ`)
- 0x00C469C0 `PKCTRList<SRegionNode>::~PKCTRList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C469F0 `PKCTRList<SRegionNode>::MorphToArray` (at HEAD `?MorphToArray_00c469f0@T@@QAEXXZ`)
- 0x00C46A00 `PKCTRList<SRegionNode>::MorphToTree` (at HEAD `?MorphToTree_00c46a00@T@@QAEXXZ`)
- 0x00C46A10 `PKCTRList<SRegionNode>::Find` (at HEAD `?Find_00c46a10@T@@QAE_NPAX@Z`)
- 0x00C46A50 `PKCTRList<SRegionNode>::Add` (at HEAD `?Add_00c46a50@T@@QAEXH@Z`)
- 0x00C46AC0 `PKCTRList<SRegionNode>::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C46AE0 `PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>::~PKCTRKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C46BB0 `PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>::TransferAllFrom` (at HEAD `?TransferAllFrom_CItemCollectionOwner_00c46bb0@CItemCollectionOwner_00c46bb0@@QAEXPAUCItemSource@@@Z`)
- 0x00C46C20 `PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>::FindByKey` (at HEAD `?ForwardToMemberVirtual_00c46c20@T@@QAEXH@Z`)
- 0x00C46CC0 `PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c46cc0@T@@QAEPAXI@Z`)
- 0x00C46CE0 `CRegionNodeList::CRegionNodeList` (at HEAD `??0CVtable_012b7df8@@QAE@PAX@Z`)
- 0x00C46D30 `CRegionNodeList::~CRegionNodeList` (at HEAD `??1CVtable_012b7df8@@QAE@XZ`)
- 0x00C46D80 `CRegionNodeList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C47170 `CAmbientSource::ClearTriggers` (at HEAD `?ClearTriggers@SContext_00c62500@@QAEXXZ`)
- 0x00C471C0 `CAmbientSource::ClearChannels` (at HEAD `?ClearChannels@SContext_00c62500@@QAEXXZ`)
- 0x00C47340 `CAmbientSource::CAmbientSource` (at HEAD `??0CPredicateOwner_00c47340@@QAE@PAUCOwner_00c47340@@PAX@Z`)
- 0x00C473F0 `CAmbientSource::~CAmbientSource` (at HEAD `??1CPredicateOwner_00c473f0@@QAE@XZ`)
- 0x00C474B0 `CAmbientTrigger's scalar deleting destructor` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C474D0 `CAmbientChannel's scalar deleting destructor` (at HEAD `?ScalarDeletingDestructor_00c474d0@T@@QAEPAXI@Z`)
- 0x00C47820 `PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::~PKCTRMultiKeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C479A0 `PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::TransferAllFrom` (at HEAD `?TransferAllFrom@CAmbientTriggerList@@UAEXPAV?$PKCTRList@VCAmbientTrigger@@@@@Z`)
- 0x00C47A10 `PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::FindByKey` (at HEAD `?ForwardToMemberVirtual_00c47a10@T@@QAEXH@Z`)
- 0x00C47A30 `PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::IsEqual` (at HEAD `?PKCTRList_IsEqual_00c47a30@@YG_NPAX0@Z`)
- 0x00C47A50 `PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::IsLess` (at HEAD `?IsLess@CAmbientTriggerList@@UBEHPBX0@Z`)
- 0x00C47A70 `PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::IsKeyEqual` (at HEAD `?PKCTRList_IsKeyEqual_00c47a70@@YG_NPAUA@@PAUB@@@Z`)
- 0x00C47A90 `PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::IsKeyLess` (at HEAD `?PKCTRList_IsKeyLess_00c47a90@@YGHPAUA@@PAUB@@@Z`)
- 0x00C47AB0 `PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c47ab0@T@@QAEPAXI@Z`)
- 0x00C47D10 `CAmbientTriggerList::CAmbientTriggerList` (at HEAD `??0CVtable_012b7f88@@QAE@PAX@Z`)
- 0x00C47D60 `CAmbientTriggerList::~CAmbientTriggerList` (at HEAD `??1CVtable_012b7f88@@QAE@XZ`)
- 0x00C47E50 `CAmbientTriggerList::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C62140 `CAmbientChannel::~CAmbientChannel` (at HEAD `?M@C00c62140@@QAEXXZ`)
- 0x00C62180 `CAmbientChannel::ReleaseHandle` (at HEAD `?ReleaseHandle@CHandleOwner_00c62180@@QAEXJ@Z`)
- 0x00C62340 `CAmbientTrigger::~CAmbientTrigger` (at HEAD `?M@C00c62340@@QAEXXZ`)
- 0x00C62500 `CAmbientTrigger::RemoveHandle` (at HEAD `?RemoveHandle@CHandleOwner_00c62500@@QAEXPAUSContext_00c62500@@@Z`)

## Headers

New: libpk/CAmbientEventItem.h, libpk/CAmbientEventList.h, libpk/CRegionNodeList.h and libpk/CRegionMap.h. Changed, each by an opt-in that is off by default: libpk/CAmbientEvent.h (FABLE_RETAIL_AMBIENT_EMITTER_LIFETIME), CAmbientTrigger.h (FABLE_RETAIL_CAMBIENTTRIGGER_LIFETIME), SRegionLookupKey.h (FABLE_RETAIL_SREGIONLOOKUPKEY_POSITION_CTOR), CGridCursorOwners.h (FABLE_RETAIL_CREGIONMAP_NODES), CGridCursor.h (the declaration of `CountCells`) CDriverGroup.h (FABLE_RETAIL_CDRIVERGROUP_COUNTS) and CRegionVisitors.h (FABLE_RETAIL_C2DVECTORI_TOFLOAT: the declaration of `ToC2DVectorF` 0x00C620B0 in its `C2DVectorI`, which 0x00C466F0 uses in place of a class of its own). 0x00C47340 and 0x00C473F0 use the switch FABLE_RETAIL_CAMBIENTSOURCE_LIFETIME of libpk/CAmbientSource.h, which C_PKTABLES_3 brought in.

Headers that another kit of account C changes too, with the order: libpk/CAmbientEvent.h (after C_PKTABLES_5), libpk/CGridCursor.h (after C_PKTABLES_5), libpk/CDriverGroup.h (before C_BANK_CLASS_1).

The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Compiler flags

9 rows get new flags in the catalog (CATALOG_EDITS.tsv):

- from `none` to `/O2 /Oy /W3 /EHsc`: 0x00C45210, 0x00C45400, 0x00C457A0, 0x00C46AE0, 0x00C46CC0, 0x00C46D80, 0x00C47820, 0x00C47AB0, 0x00C47E50

All of them are thin rows of a file that has the flag at HEAD, and they get the flags of that file.

- Three destructors of the base templates (0x00C45210, 0x00C46AE0, 0x00C47820) are called by the unwind code of their file.
- 0x00C457A0, 0x00C46D80 and 0x00C47E50 stand in slot 4 of the table that the file stores.
- 0x00C45400, 0x00C46CC0 and 0x00C47AB0 are deleting destructors of the base templates. No function of these files stores the tables of the base templates in Fable.exe. This is the weakest tie, and it is enough because no byte changes: the object of the file writes each of the three by itself, and each is equal to Fable.exe.

The own function of each of these rows is byte-equal to Fable.exe with the flags, and no other function of the files changes. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.

## Callers

OPEN_CALLERS.tsv names four landed callers outside the kit. All bind a name that no home had at HEAD. 0x00C37990 and 0x00C37DA0 are rows of C_PKTABLES_3, which landed before the functions they call got their names: `CAmbientSource`'s constructor 0x00C47340 and `CSoundEmitter::DestroyEntry` 0x00C37B90. 0x00C37E80 is an unreferenced deleting destructor of `CAmbientSource` on the stand-in class `T`. 0x00C621B0 (`CAmbientChannel::Update`) calls `ReleaseHandle` 0x00C62180 through a local class. All four are rows for a names kit.

**Rows taken from an editor list.** 13 rows stood on the list of account A's editor lane ED1 and were taken from there for this kit, since they write or hold these class tables: 0x00C45210 0x00C457A0 0x00C465F0 0x00C466F0 0x00C469C0 0x00C46AC0 0x00C46AE0 0x00C46D80 0x00C471C0 0x00C474B0 0x00C47820 0x00C47E50 0x00C62500.

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x00C45210, 0x00C45400, 0x00C456B0, 0x00C457A0 of 0x00C45660
- 0x00C46AE0, 0x00C46CC0, 0x00C46D30, 0x00C46D80 of 0x00C46CE0
- 0x00C474B0 of 0x00C47170
- 0x00C474D0 of 0x00C471C0
- 0x00C47820, 0x00C47AB0, 0x00C47D60, 0x00C47E50 of 0x00C47D10

## Unwind code: LEAFEQ_SITE.tsv

LEAFEQ_SITE.tsv has 14 lines for 14 unwind rows of 3 functions. At HEAD each of these functions calls several different destructors in its unwind code by one made-up name. Fable.exe calls a different one at each place. A rename has one new name per old name, so the file names each place, and the gate (leafeq_site.py) reads the target of each one in Fable.exe. The unwind rows of one function all hold its whole unwind block, therefore the same places come once per row: the 14 lines are 6 places. The lines were written by a script from the jump targets in Fable.exe. The tables below show the unwind code of each function in the order of Fable.exe, with every jump of its unwind rows; the target can be read at the address of the jump. "No" in the last column: the rename itself gives the name there, or the function called has another old name.

**0x00C44F80, CAmbientEmitter::~CAmbientEmitter.** Name at HEAD: `??1CRoot_00c44f80@@QAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x012153B0 | 0x00C22A00 | `PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic` | no |
| 2 | 0x012153BB | 0x00C456B0 | `CAmbientEventList::~CAmbientEventList` | no |
| 3 | 0x012153C6 | 0x00C45750 | `CAmbientSoundList::~CAmbientSoundList` | no |
| 4 | 0x012153D4 | 0x00C61BD0 | `CPKArray::ReleaseMember_00c61bd0` | no |
| 5 | 0x012153DC | 0x00C452C0 | `PKCTRUnkeyedList<CSoundResource>::~PKCTRUnkeyedList` | yes |
| 6 | 0x012153E4 | 0x00C45210 | `PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::~PKCTRMultiKeyedList` | yes |
| | the unwind rows, each with its number of lines | 0x012153AA: 1, 0x012153B5: 1, 0x012153C0: 1, 0x012153CB: 1, 0x012153D9: 1, 0x012153E1: 1 | | |

**0x00C47340, CAmbientSource::CAmbientSource.** Name at HEAD: `??1CRoot_00c47340@@QAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x01215673 | 0x00C47820 | `PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::~PKCTRMultiKeyedList` | yes |
| 2 | 0x0121567E | 0x00C47D60 | `CAmbientTriggerList::~CAmbientTriggerList` | no |
| 3 | 0x01215686 | 0x00C478D0 | `PKCTRUnkeyedList<CAmbientChannel>::~PKCTRUnkeyedList` | yes |
| 4 | 0x01215691 | 0x00C47E00 | `CAmbientChannelList::~CAmbientChannelList` | no |
| | the unwind rows, each with its number of lines | 0x01215670: 1, 0x01215678: 1, 0x01215683: 1, 0x0121568B: 1 | | |

**0x00C473F0, CAmbientSource::~CAmbientSource.** Name at HEAD: `??1CRoot_00c473f0@@QAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x012156A6 | 0x00C47D60 | `CAmbientTriggerList::~CAmbientTriggerList` | no |
| 2 | 0x012156B1 | 0x00C47E00 | `CAmbientChannelList::~CAmbientChannelList` | no |
| 3 | 0x012156B9 | 0x00C478D0 | `PKCTRUnkeyedList<CAmbientChannel>::~PKCTRUnkeyedList` | yes |
| 4 | 0x012156C1 | 0x00C47820 | `PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::~PKCTRMultiKeyedList` | yes |
| | the unwind rows, each with its number of lines | 0x012156A0: 1, 0x012156AB: 1, 0x012156B6: 1, 0x012156BE: 1 | | |

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Rows that include the headers or a changed source (--headers).** @@INCL@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIGS@@

**LEFT.tsv.** @@LEFTX@@

**Open work.** The handle table that 0x00C62180 and 0x00C62500 get from their source has a stand-in class of its own in each of the two rows, as at HEAD.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the emitter, the source and the region map of the audio library write whole class tables, 85 rows
- Body: 85 rows, 55 of them edited. The lists of waiting events, triggers and region nodes, and the three classes that own them, stand on shared classes, so VC7.1 writes all slots of their class tables. The names are descriptive, since the library has no PDB. 9 rows get the /EHsc flag of the file they stand in.
