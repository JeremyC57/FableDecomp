# C_PKTABLES_4: the sound event manager, its event triggers and its stream queues write whole class tables

Account C link-first kit, 109 rows. 52 are edited. 53 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. @@THINJOIN@@

## Why

Classes around the sound event manager of the audio library (libpk) stood on small local classes at HEAD, most of them with names made up from an address, so their class tables had one slot, or nine in place of twelve.

- **`CSoundEventManager`** is libpk's implementation of `LHA::CEngine`. Its table 0x012B2748 has 37 slots.
- **`PKCEventTriggers`** is libpk's implementation of `LHA::CEventTriggers`. Its table 0x012B2F98 has eight slots.
- **`CPooledResource`** (0x012B3FDC) has the twelve slots of every sound control.
- **The two stream queues** of the manager, `CStreamLoadQueue` (0x012B401C) and `CStreamCompletionQueue` (0x012B4030), and the two handlers in them (0x012B4018, 0x012B402C) have one slot each.
- **`CVirtualPlayer`** (0x012B37DC), the member at +0x78 of a sound event, has eight slots.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `CItemVisitor` | 0x012B260C | 2 | 1 | 2 | 0x00C19D90 |
| `CSoundEventManager` | 0x012B2748 | 37 | 1 | 37 | 0x00C11D00 0x00C13470 0x00C14700 0x00C14710 0x00C14720 0x00C14740 |
| `CTextEventTriggerVisitor` | 0x012B2F88 | 2 | 1 | 2 | 0x00C19D90 |
| `CNumericEventTriggerVisitor` | 0x012B2F90 | 2 | 1 | 2 | 0x00C19D90 |
| `PKCEventTriggers` | 0x012B2F98 | 8 | 1 | 8 | 0x00C19E40 |
| `CSoundEvent` | 0x012B3674 | 12 | not on the list | 12 | 0x00C21BA0 |
| `CVirtualPlayer` | 0x012B37DC | 8 | 1 | 8 | 0x00C21BA0 |
| `CPooledResource` | 0x012B3FDC | 12 | 9 | 12 | 0x00C26550 0x00C266E0 |
| `CStreamLoadHandler` | 0x012B4018 | 1 | not on the list | 1 | 0x00C26A30 |
| `CStreamLoadQueue` | 0x012B401C | 1 | not on the list | 1 | 0x00C26A30 |
| `CStreamCompletionHandler` | 0x012B402C | 1 | not on the list | 1 | 0x00C26E90 |
| `CStreamCompletionQueue` | 0x012B4030 | 1 | not on the list | 1 | 0x00C26E90 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `CItemVisitor` 0x012B260C: 0 0x00BFEA08, 1 0x00C10740
- `CSoundEventManager` 0x012B2748: 0 0x00C10B30, 1 0x00C10B00, 2 0x00C10A90, 3 0x00C10C80, 4 0x00C10BA0, 5 0x00C10C10, 6 0x00C11200, 7 0x00C11120, 8 0x00C11150, 9 0x00C10D40, 10 0x00C10DB0, 11 0x00C10DD0, 12 0x00C10FE0, 13 0x00C110A0, 14 0x00C12E50, 15 0x00C12D50, 16 0x00C133D0, 17 0x00C11AC0, 18 0x00C119D0, 19 0x00C123B0, 20 0x00C12520, 21 0x00C12460, 22 0x00C11330, 23 0x00C114B0, 24 0x00C115D0, 25 0x00C113B0, 26 0x00C11430, 27 0x00C11520, 28 0x00C11650, 29 0x00C11C00, 30 0x00C125E0, 31 0x00C12680, 32 0x00C11710, 33 0x00C11780, 34 0x00C117F0, 35 0x00C11860, 36 0x00C118E0
- `CTextEventTriggerVisitor` 0x012B2F88: 0 0x00C19E90, 1 0x00C19F20
- `CNumericEventTriggerVisitor` 0x012B2F90: 0 0x00C19EE0, 1 0x00C19F40
- `PKCEventTriggers` 0x012B2F98: 0 0x00C19970, 1 0x00C19AD0, 2 0x00C19B70, 3 0x00C19C10, 4 0x00C199A0, 5 0x00C19D90, 6 0x00C19CB0, 7 0x00C19D20
- `CSoundEvent` 0x012B3674: 0 0x00C21D50, 1 0x00C20FD0, 2 0x00C20FF0, 3 0x00C21000, 4 0x00C21010, 5 0x00C212F0, 6 0x00C21310, 7 0x00C21360, 8 0x00C21330, 9 0x00C21380, 10 0x00C213B0, 11 0x00C20FE0
- `CVirtualPlayer` 0x012B37DC: 0 0x00C35290, 1 0x00C35470, 2 0x00C35370, 3 0x00C35440, 4 0x00C35460, 5 0x00C35450, 6 0x00C35480, 7 0x00C35490
- `CPooledResource` 0x012B3FDC: 0 0x00C26740, 1 0x00C265E0, 2 0x00C26600, 3 0x00C26620, 4 0x00C26630, 5 0x00C26650, 6 0x00C26680, 7 0x00C266A0, 8 0x00C26670, 9 0x00C266B0, 10 0x00C266D0, 11 0x00C26610
- `CStreamLoadHandler` 0x012B4018: 0 0x00C267E0
- `CStreamLoadQueue` 0x012B401C: 0 0x00C26A60
- `CStreamCompletionHandler` 0x012B402C: 0 0x00C26DE0
- `CStreamCompletionQueue` 0x012B4030: 0 0x00C26EC0

**Rows outside the kit that hold one of these tables and are still wrong:**

None.

No landed row outside the kit holds one of these tables with a wrong slot.

## What changes in the code

- **The manager.** The constructor 0x00C11D00 and the destructor 0x00C13470 take the 37 functions of `LHA::CEngine` from libpk/CSoundEventManager.h, in the order of the class record of both PDBs. Six slot functions had names of their own and take the name of their slot: `StopAllEvents` 0x00C123B0 (slot 19), `StopEmitterEvents` 0x00C12520 (20), `StopEventsWithUserData` 0x00C12460 (21), `EventSet3DPos` 0x00C11520 (27), `GetWaitingEventCount` 0x00C125E0 (30) and `GetPlayingEventCount` 0x00C12680 (31).
- **The three sizes that the constructor takes** are whole numbers, no floats: it hands them to `CSoundEventSet::CSoundEventSet` 0x00C222D0, which uses them as counts.
- **The event triggers.** Eight slot functions of 0x012B2F98 had names of game classes (`CClothingSuitMap`, `CAnimationTable` and others) that a byte comparison had given them. They take name, order and prototype from the class record of `LHA::CEventTriggers`. `GetScope` 0x00C19680 and `Find` 0x00C196A0 stood in a class `CObjectMap`; it is the same class, since all of them take the owner at +4 and 0x00C09682 builds the object with the constructor 0x00C19E40. Three helpers that the slots call are named after the slot: 0x00C19760, 0x00C19850 and 0x00C198C0.
- **The pooled resource.** Ten functions of 0x012B3FDC take the names that `CSoundControl` and its other two classes have for the same slots.
- **The stream queues.** The two queues hold a handler at +4 and a request worker at +0x0C. The workers' destructors 0x00C14560 and 0x00C14630 and their `Push` 0x00C27130 and 0x00C26CD0 take the class `CStreamRequestWorker` and `CRequestWorker`. The destructors of the queues 0x00C14700 and 0x00C14710 and the two deleting destructors 0x00C14720 and 0x00C14740 are written by the compiler; they are thin rows of the file of the manager's destructor 0x00C13470, the only place in Fable.exe that deletes the two queues.
- **The sound system.** Its constructor 0x00C094A0 builds the event manager and the event triggers. It takes the two classes from the shared headers, since their constructors change their names. Its own two class tables (0x012B1E24 and 0x012B1C98) stay as at HEAD; the kit C_BANK_CLASS_1, which names the classes of the system, cures them.
- **The sound event.** Its constructor 0x00C21BA0 uses the shared class of libpk/CSoundEventGroup.h, with the shared `CVirtualPlayer`. Its member at +0x38 is `CQuadHolder` in the shared headers, so 0x00C34320 is `CQuadHolder::CQuadHolder`.

## Names

The names of the slots of `LHA::CEngine` and `LHA::CEventTriggers` are those of the class records in FableWin.pdb and Ego_r.pdb. libpk itself has no PDB record and no RTTI, so the names of its own classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. No address has two names, and no name stands on two addresses.

Five functions called `PKCFrallocStatic<CSoundEvent>::Get` 0x00C13620 by other names, or with the element type as a class; they now have the name of its home, with the element type as a struct.

Renamed functions of the kit:

- 0x00C11520 `CSoundEventManager::EventSet3DPos` (at HEAD `?SetEventPosition@CSoundEventManager@@UAEXJABVC3DVector@@@Z`)
- 0x00C11D00 `CSoundEventManager::CSoundEventManager` (at HEAD `??0CSoundEventManager@@QAE@PAUCSoundSystem@@MMMMMPAUCSteeringWorldEntry@@@Z`)
- 0x00C123B0 `CSoundEventManager::StopAllEvents` (at HEAD `?Shutdown@CSoundEventManager@@QAEXXZ`)
- 0x00C12460 `CSoundEventManager::StopEventsWithUserData` (at HEAD `?StopEventsWithField10@CSoundEventManager@@UAEXPAX@Z`)
- 0x00C12520 `CSoundEventManager::StopEmitterEvents` (at HEAD `?StopEventsWithField24@CSoundEventManager@@UAEXPAX@Z`)
- 0x00C125E0 `CSoundEventManager::GetWaitingEventCount` (at HEAD `?CountWaitingEvents@CSoundEventManager@@QAEKXZ`)
- 0x00C12680 `CSoundEventManager::GetPlayingEventCount` (at HEAD `?CountPlayingEvents@CSoundEventManager@@QAEJXZ`)
- 0x00C14560 `CStreamRequestWorker::~CStreamRequestWorker` (at HEAD `??1PKCWorkerQueue_00c14560@@QAE@XZ`)
- 0x00C14630 `CRequestWorker::~CRequestWorker` (at HEAD `??1PKCWorkerQueue_00c14630@@QAE@XZ`)
- 0x00C14700 `CStreamLoadQueue::~CStreamLoadQueue` (at HEAD `??1CVtable_012b401c@@QAE@XZ`)
- 0x00C14710 `CStreamCompletionQueue::~CStreamCompletionQueue` (at HEAD `??1CVtable_012b4030@@QAE@XZ`)
- 0x00C14720 `CStreamLoadQueue::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C14740 `CStreamCompletionQueue::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c14740@T@@QAEPAXI@Z`)
- 0x00C19680 `PKCEventTriggers::GetScope` (at HEAD `?GetScope@CObjectMap@@QAEPAVCNamedSet@@PAVCBank@LHA@@@Z`)
- 0x00C196A0 `PKCEventTriggers::Find` (at HEAD `?Find@CObjectMap@@QAEPAVCNamedEntry@@ABVCET@LHA@@@Z`)
- 0x00C19760 `PKCEventTriggers::GetEntryDriver` (at HEAD `?QueryDamage@CHeroExperience_00c19760@@QAEJPAUIStats_00c19760@@KK@Z`)
- 0x00C19850 `PKCEventTriggers::GetEntrySubEventCount` (at HEAD `?GetDamageValue@CDamageQuery_00c19850@@QAEJPAUCHero_00c19850@@@Z`)
- 0x00C198C0 `PKCEventTriggers::GetEntryVariationCount` (at HEAD `?QueryClampedValue_00c198c0@@YGJPAUCEntry_00c198c0@@K@Z`)
- 0x00C19970 `PKCEventTriggers::GetHashCode` (at HEAD `?Hash@CVtable_012b2f98@@UAEKPBD@Z`)
- 0x00C199A0 `PKCEventTriggers::GetRange` (at HEAD `?GetMaxDamageInAnimation@CAnimationTable_00c199a0@@QAEMPAX@Z`)
- 0x00C19AD0 `PKCEventTriggers::GetDriver` (at HEAD `?Resolve@CClothingSuitMap_00c19ad0@@QAEJPAX00@Z`)
- 0x00C19B70 `PKCEventTriggers::GetSubEventCount` (at HEAD `?Resolve@CClothingSuitMap_00c19b70@@QAEJPAX@Z`)
- 0x00C19C10 `PKCEventTriggers::GetVariationCount` (at HEAD `?Resolve@CClothingSuitMap_00c19c10@@QAEJPAX0@Z`)
- 0x00C19CB0 `PKCEventTriggers::GetTextEventTriggerCount` (at HEAD `?Query@CClothingSuitPartMap_00c19cb0@@QAEJPAX@Z`)
- 0x00C19D20 `PKCEventTriggers::GetNumEventTriggerCount` (at HEAD `?Query@CClothingSuitPartMap_00c19d20@@QAEJPAX@Z`)
- 0x00C19E40 `PKCEventTriggers::PKCEventTriggers` (at HEAD `??0CVtable_012b2f98@@QAE@PAX@Z`)
- 0x00C26600 `CPooledResource::SetUserGain` (at HEAD `?SetDword_00c26600@CClass_00c26600@@QAEXJJ@Z`)
- 0x00C26610 `CPooledResource::QueryPlaying` (at HEAD `?ReturnTrue_00c26610@T@@QAE_NH@Z`)
- 0x00C26620 `CPooledResource::SetUserPitch` (at HEAD `?SetDword_00c26620@CClass_00c26620@@QAEXJJ@Z`)
- 0x00C26650 `CPooledResource::Set3DPosition` (at HEAD `?SetRecord54@CPooledResource@@UAEXJABUSUnprovenRecord_00c26650@@@Z`)
- 0x00C26670 `CPooledResource::GetPositionFlag` (at HEAD `?Get@T@@QAEDH@Z`)
- 0x00C26680 `CPooledResource::SetPositionParameters` (at HEAD `?SetStateValues@CPooledResource@@UAEXJII@Z`)
- 0x00C266A0 `CPooledResource::ApplyPan` (at HEAD `?SetDword_00c266a0@CClass_00c266a0@@QAEXJJ@Z`)
- 0x00C266B0 `CPooledResource::GetPosition` (at HEAD `?Evaluate@CDefaultStateResponse@NUnprovenLibraryResponse@@UAEMPAXPAH@Z`)
- 0x00C266D0 `CPooledResource::GetPlaybackKind` (at HEAD `?ReturnZero_00c266d0@T@@QAEHH@Z`)
- 0x00C26740 `CPooledResource::GetIndexSlot` (at HEAD `?GetMemberAddress_00c26740@T@@QAEPAUSub@@XZ`)
- 0x00C26A30 `CStreamLoadQueue::CStreamLoadQueue` (at HEAD `??0CVtable_012b401c@@QAE@PAX@Z`)
- 0x00C26A60 `CStreamLoadQueue::PostRequest` (at HEAD `?PostRequest@CVtable_012b401c@@UAEXEPAUPKCRequest@@@Z`)
- 0x00C26CD0 `CRequestWorker::Push` (at HEAD `?PostMessage@CMailboxQueue_00c26cd0@@QAEXPAUCMailboxMessage_00c26cd0@@@Z`)
- 0x00C26E90 `CStreamCompletionQueue::CStreamCompletionQueue` (at HEAD `??0CVtable_012b4030@@QAE@PAX@Z`)
- 0x00C26EC0 `CStreamCompletionQueue::PostRequest` (at HEAD `?PostRequest@CVtable_012b4030@@UAEXEPAUPKCStreamRequest@@@Z`)
- 0x00C27130 `CStreamRequestWorker::Push` (at HEAD `?PostMessage@CMailboxQueue_00c27130@@QAEXPAUCMailboxMessage_00c27130@@@Z`)
- 0x00C34320 `CQuadHolder::CQuadHolder` (at HEAD `??0COcclusion_00c21ba0@@QAE@XZ`)

## Headers

New: libpk/PKCEventTriggers.h (the class; `CNamedEntry` and `CSoundDriverList` move into it from libpk/CSoundEventManager.h), libpk/PKCRequestHandlers.h (the two handlers and their interfaces) and libpk/CStreamQueues.h (the two queues and the two workers).

Changed, by switches that are off by default: libpk/CSoundEventManager.h gets FABLE_RETAIL_CSOUNDEVENTMANAGER_TABLE (the 37 slots) and FABLE_RETAIL_CSOUNDEVENTMANAGER_ENGINE_SLOT_NAMES (the names of the slots 20, 21 and 27 to 31), libpk/CSoundEventSet.h uses the first of the two for the constructor with whole numbers, libpk/CPooledResource.h gets FABLE_RETAIL_CPOOLEDRESOURCE_TABLE (slots 9 to 11), libpk/CSoundEventGroup.h FABLE_RETAIL_CSOUNDEVENT_STATE_TESTS, libpk/DinkumwareVector.h FABLE_RETAIL_DINKUMWARE_VECTOR_INSERT and libpk/PKCThread.h FABLE_RETAIL_PKCTHREAD_JOIN.

Changed without a switch: libpk/CSoundEventManager.h names the two queues and the event triggers by their classes; these are pointers to declared classes, and every row that includes the header is in the check of the includers.

libpk/CObjectMap.h has no user after the kit. The class it declares is now the one of libpk/PKCEventTriggers.h. The header stays until it is decided whether it goes.

The kit needs no kit that waits: the shared headers it uses are landed (C_PKLISTS_1, C_PKTABLES_2, C_PKLISTS_2).

Headers that another kit of account C changes too, with the order: libpk/CSoundEventManager.h (before C_PKTABLES_7, C_BANK_CLASS_1).

**The table of the interface.** The object of 0x00C19E40 also holds the table of `LHA::CEventTriggers`, the base class: 0x012B2F68, eight pure slots, stored at 0x00C19E62 by its constructor 0x00C19E60, which has no row. No row bound it at HEAD. TABLE_CHANGES.tsv binds `??_7CEventTriggers@LHA@@6B@` to it, and VT_ACCEPT.tsv has the record for the row: no landed row binds the address, there is no type descriptor, and every slot was read and is equal.

The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Compiler flags

4 rows get new flags in the catalog (CATALOG_EDITS.tsv):

- from `none` to `/O2 /Oy /W3 /EHsc`: 0x00C14700, 0x00C14710, 0x00C14720, 0x00C14740

Four rows get the flags /O2 /Oy /W3 /EHsc of the file they stand in, 0x00C13470: the destructors 0x00C14700 and 0x00C14710 and the deleting destructors 0x00C14720 and 0x00C14740. The unwind code of 0x00C13470 and its body delete the two queues. None of the four has an EH frame of its own.

The own function of each of these rows is byte-equal to Fable.exe with the flags, and no other function of the files changes. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.

## Callers

OPEN_CALLERS.tsv names the landed callers outside the kit that bind another name for a function of this kit. All of these names stood there at HEAD.

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x00C14700, 0x00C14710, 0x00C14720, 0x00C14740 of 0x00C13470
- 0x00C19680 of 0x00C196A0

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

**Open work.** - The class table 0x012B1AA0 keeps its name with an address here; it gets its one name, `PKSerialiseCWriter`, in the kit C_BANK_CLASS_1.
- An entry that `PKCEventTriggers::Find` returns has two landed names: `CNamedEntry` with `CSoundDriverList` here, `CItem` with `CItemTable` in libpk/CItem.h. The second pair is the one held to be right, because the entries are built by the constructors of these classes; that is naming work for a later kit.
- 0x00C094A0 (the constructor of the sound system) and the unwind rows of its file keep local models of two classes whose tables are wrong at HEAD too: 0x012B1E24 (1 slot of 15, slot 0 is `CSoundSystem::Process` 0x00C09270, not a deleting destructor) and 0x012B1C98 (1 slot of 17, slot 0 is the list's `IsEqual` 0x00C0A220). The kit only changes the types of two members in this row. C_BANK_CLASS_1 cures both, the first with the shared class of libpk/CSoundSystemOwner.h; until then both have a line in VT_ACCEPT.tsv, and the two tables do not count as finished.
- `CRequestWorker` and `CStreamRequestWorker` have no shared header. 0x00C26CD0 and 0x00C27130 keep a class of their own for them, and so do the landed constructors 0x00C26C10 and 0x00C27070. Here the rows only take the name of the class. The four rows go together into a later names kit, which gives the two classes a shared header.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the sound event manager, its event triggers and its stream queues write whole class tables, 109 rows
- Body: 109 rows, 52 of them edited. The sound event manager, the event triggers, the pooled resource and the two stream queues of the audio library stand on shared classes, so VC7.1 writes all slots of their class tables. The slots of the manager and of the event triggers have the names of LHA::CEngine and LHA::CEventTriggers from both PDBs; the other names are descriptive, since the library has no PDB. 4 rows get the /EHsc flag of the file they stand in.
