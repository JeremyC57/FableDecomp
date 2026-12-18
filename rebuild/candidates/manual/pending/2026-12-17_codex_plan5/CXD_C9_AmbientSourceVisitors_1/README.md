# CXD_C9_AmbientSourceVisitors_1

Base: facaa7c9690491b1b445ba6164a25c54ad4b69f7

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 55 proposed names. No earlier source patch is included.

The following previous self names are excluded. Their prior evidence is retained here only to explain the hold. Do not apply them from these notes.

- 00c44ab0 (g26). The prior unit lacked a descriptive record at 00c0b420. Check its evidence and the complete caller set together.
- 00c44dc0 (g12). The prior proof gained 1 reachable pick-any copy that differed. Resolve the emitting owners before a new port.

**Caller corrections only**

- 00c621b0. Keep the current CAmbientChannel::Update self and resolve the old Receive binding at 00c46f60. The prior refusal involved the separate CSoundPosition constructor. It is outside this action.

## Original review

## Scope

This is a decisions-only return for the libpk ambient sound module. The 57 proposals cover emitter and source methods, list classes, callbacks and their dispatch tables. The 23 excluded records are in LEFT.tsv. No staged files, header claims or tracker moves.

The pending check passed 57 decisions against 77 ledger lines using the 86 homes and prospective binding rows. Each proposed address is free under the Codex reservation check. Thirteen other rows required for binding changes are parked shared deleting destructors. These include 00c45080, 00c450b0, 00c457a0, 00c457c0, 00c47520, 00c47570, 00c475c0, 00c47e50 and 00c47e70. Keep those with the coordinator. The five existing self spellings at 00c44d80, 00c47300, 00c61f60, 00c621b0 and 00c624c0 need changes to callers. Four callers are members of the classes proposed here and 00c37970 is in an earlier package. The other provisional routes comprise 21 missing shared models, 20 changes across multiple rows and 11 data records.

## Three independent checks on identity

* CAmbientEmitter at 00c44eb0 constructs event and sound lists at +0x20 and +0x50. CAmbientSource at 00c47340 constructs trigger and channel lists at +8 and +0x38. Retail 00c2c895 constructs a CEvent via 00c38570, and 00c2c8b8 registers it through 00c2bcf0. Table 012b44b8 slot 0 is 00c2bab0, which passes the same event to 00c37990. The allocator calls the source constructor with its CSoundEmitter and event at 00c379cb. The emitter table 012b5370 contains methods 00c37a00, 00c37a10 and 00c37a40. The emitter removes this entry by key and destructs it at 00c37baf. These caller types supersede the local set and definition names used in 00c47300. The emitter gain and volume declarations are in libpk/CAmbientEvent.h.
* For each list the retail table gives a deleting destructor at slot 4, a typed ForEach at slot 10 and a transfer method at slot 16. The list names and element types follow the prior AmbientLists and PKCTRList decisions. The constructor argument follows the CRegionList allocator spelling at 00c46ce0, which forwards to the same tree constructor at 00c194f0.

| List | Table | Slot 4 | Slot 10 | Slot 16 |
|---|---|---|---|---|
| CAmbientEventList | 012b7ca0 | 00c457a0 | 00c45220 | 00c452f0 |
| CAmbientSoundList | 012b7ce8 | 00c457c0 | 00c2b030 | 00c45440 |
| CAmbientTriggerList | 012b7f88 | 00c47e50 | 00c47830 | 00c479a0 |
| CAmbientChannelList | 012b7fd0 | 00c47e70 | 00c478e0 | 00c47af0 |

* The caller selects the list and visitor. The constructor records its owner at +4. Slot 0 sends that owner to the operation on the current element. The destructor restores the abstract table. The two trigger operations share a base. The gain visitor carries a float instead of a pointer.

| Caller | Table | Visit | Target | Restored table |
|---|---|---|---|---|
| 00c44dc0 | 012b7bb4 | 00c44bc0 | 00c377b0 | 012b4150 |
| 00c44e30 | 012b7bbc | 00c44c40 | 00c61f60 | 012b7bac |
| 00c47210 | 012b7e50 | 00c46f60 | 00c621b0 | 012b7e40 |
| 00c47260 | 012b7e58 | 00c46f70 | 00c62460 | 012b7e48 |
| 00c472b0 | 012b7e60 | 00c46f80 | 00c624c0 | 012b7e48 |

The names are descriptive. DECISIONS.tsv records the basis and evidence for each address. Preserve earlier work on the emitters, source visitors, resource list and region allocator when the shared declarations become available.

## Additional address references

- 00c44ab0  `?GetAdjustedVolume@CAmbientEmitter@@QAEMXZ`  
  one-source:libpk/CAmbientEvent.h and CAmbientEmitter layout at 00c44eb0. The guarded gain declaration explicitly identifies this address. It calls GetVolume and the result remains in ST0 for multiplication by the ambient cube level at 00c44dc0.
- 00c44b40  `?ClearCells@CAmbientEmitter@@QAEXXZ`  
  one-source:libpk/CAmbientEvent.h and CAmbientEmitter layout at 00c44eb0. Visitor 00c36240 reaches this tail jump to the +0x80 Cells array reset.
- 00c44b50  `?AddCell@CAmbientEmitter@@QAEXK@Z`  
  one-source:libpk/CAmbientEvent.h and CAmbientEmitter layout at 00c44eb0. Visitor 00c36250 forwards the cell ID. The method tests capacity and appends the unsigned index on the array at +0x80.
- 00c44da0  `??0CAmbientEventFinishVisitor@@QAE@PAVCAmbientEmitter@@@Z`  
  one-source:libpk 00c44e30 ForEach and table 012b7bbc. Sets table 012b7bbc and saves the caller at +4. CAmbientEmitter method 00c44e30 traverses its event list. Slot 0 forwards the captured CAmbientEmitter pointer to UpdateScaledParameter at 00c61f60.
- 00c45070  `??1CAmbientVolumeVisitor@@UAE@XZ`  
  one-source:libpk/CAmbientEvent.h and 012b7bb4 slot 1. Deleting destructor 00c45080 calls this method, which restores the abstract base table 012b4150.
- 00c450a0  `??1CAmbientEventFinishVisitor@@UAE@XZ`  
  one-source:libpk 00c44e30 ForEach and table 012b7bbc. The deleting destructor in slot 1 calls this body, which restores the abstract event visitor table 012b7bac.
- 00c45660  `??0CAmbientEventList@@QAE@PAVCNodeAllocator@@@Z`  
  one-source:libpk 012b7ca0 slots 4 and 10, owner 00c44eb0. The list at +0x20 in 00c44eb0 uses table 012b7ca0. Slot 10 is the typed ForEach at 00c45220. The constructor forwards the node allocator to the embedded tree at +8 via 00c194f0.
- 00c456b0  `??1CAmbientEventList@@UAE@XZ`  
  one-source:libpk 012b7ca0 slots 4 and 10, owner 00c44eb0. The list at +0x20 in 00c44eb0 uses table 012b7ca0. Slot 10 is the typed ForEach at 00c45220. Slot 4 calls this destructor, which destroys the embedded list tree and restores the base table.
- 00c45700  `??0CAmbientSoundList@@QAE@PAVCNodeAllocator@@@Z`  
  one-source:libpk 012b7ce8 slots 4 and 10, owner 00c44eb0. The list at +0x50 in 00c44eb0 uses table 012b7ce8. Slot 10 is the typed ForEach at 00c2b030. The constructor forwards the node allocator to the embedded tree at +8 via 00c194f0.
- 00c45750  `??1CAmbientSoundList@@UAE@XZ`  
  one-source:libpk 012b7ce8 slots 4 and 10, owner 00c44eb0. The list at +0x50 in 00c44eb0 uses table 012b7ce8. Slot 10 is the typed ForEach at 00c2b030. Slot 4 calls this destructor, which destroys the embedded list tree and restores the base table.
- 00c46f40  `?GetVolume@CAmbientSource@@QAEMXZ`  
  one-source:CAmbientSource::Update at 00c47300 and ProcessTriggers at 00c46f90. The definition at +4 supplies the value via 00c38510. Scales it by the emitter volume at +0x10, and UpdateVolume at 00c624c0 consumes the float result.
- 00c46ff0  `??0CAmbientChannelUpdateVisitor@@QAE@PAVCAmbientSource@@@Z`  
  one-source:libpk 00c47210 ForEach and table 012b7e50. Sets table 012b7e50 and saves the caller at +4. CAmbientSource method 00c47210 traverses its channel list. Slot 0 forwards the captured CAmbientSource pointer to Update at 00c621b0.
- 00c47010  `??0CAmbientTriggerUpdateVisitor@@QAE@PAVCAmbientSource@@@Z`  
  one-source:libpk 00c47260 ForEach and table 012b7e58. Sets table 012b7e58 and saves the caller at +4. CAmbientSource method 00c47260 traverses its trigger list. Slot 0 forwards the captured CAmbientSource pointer to PlaceAt at 00c62460.
- 00c47030  `??0CAmbientTriggerFinishVisitor@@QAE@PAVCAmbientSource@@@Z`  
  one-source:libpk 00c472b0 ForEach and table 012b7e60. Sets table 012b7e60 and saves the caller at +4. CAmbientSource method 00c472b0 traverses its trigger list. Slot 0 forwards the captured CAmbientSource pointer to UpdateVolume at 00c624c0.
- 00c47170  `?ClearTriggers@CAmbientSource@@QAEXXZ`  
  one-source:CAmbientSource::Update at 00c47300 and ProcessTriggers at 00c46f90. Destructor 00c473f0 calls this method before destroying list +0x08. It drains CAmbientTrigger entries and releases their live handles through 00c62500.
- 00c471c0  `?ClearChannels@CAmbientSource@@QAEXXZ`  
  one-source:CAmbientSource::Update at 00c47300 and ProcessTriggers at 00c46f90. Destructor 00c473f0 calls this method before destroying list +0x38. It drains CAmbientChannel entries and releases their live handles through 00c62180.
- 00c473f0  `??1CAmbientSource@@QAE@XZ`  
  one-source:CAmbientSource construction 00c47340 and deletion 00c37b90. Drains the two lists, unregisters with the owner and tears down the channel and trigger trees in reverse order.
- 00c47510  `??1CAmbientChannelUpdateVisitor@@UAE@XZ`  
  one-source:libpk 00c47210 ForEach and table 012b7e50. The deleting destructor in slot 1 calls this body, which restores the abstract channel visitor table 012b7e40.
- 00c47560  `??1CAmbientTriggerUpdateVisitor@@UAE@XZ`  
  one-source:libpk 00c47260 ForEach and table 012b7e58. The deleting destructor in slot 1 calls this body, which restores the abstract trigger visitor table 012b7e48.
- 00c475b0  `??1CAmbientTriggerFinishVisitor@@UAE@XZ`  
  one-source:libpk 00c472b0 ForEach and table 012b7e60. The deleting destructor in slot 1 calls this body, which restores the abstract trigger visitor table 012b7e48.
- 00c47d10  `??0CAmbientTriggerList@@QAE@PAVCNodeAllocator@@@Z`  
  one-source:libpk 012b7f88 slots 4 and 10, owner 00c47340. The list at +0x08 in 00c47340 uses table 012b7f88. Slot 10 is the typed ForEach at 00c47830. The constructor forwards the node allocator to the embedded tree at +8 via 00c194f0.
- 00c47d60  `??1CAmbientTriggerList@@UAE@XZ`  
  one-source:libpk 012b7f88 slots 4 and 10, owner 00c47340. The list at +0x08 in 00c47340 uses table 012b7f88. Slot 10 is the typed ForEach at 00c47830. Slot 4 calls this destructor, which destroys the embedded list tree and restores the base table.
- 00c47db0  `??0CAmbientChannelList@@QAE@PAVCNodeAllocator@@@Z`  
  one-source:libpk 012b7fd0 slots 4 and 10, owner 00c47340. The list at +0x38 in 00c47340 uses table 012b7fd0. Slot 10 is the typed ForEach at 00c478e0. The constructor forwards the node allocator to the embedded tree at +8 via 00c194f0.
- 00c47e00  `??1CAmbientChannelList@@UAE@XZ`  
  one-source:libpk 012b7fd0 slots 4 and 10, owner 00c47340. The list at +0x38 in 00c47340 uses table 012b7fd0. Slot 10 is the typed ForEach at 00c478e0. Slot 4 calls this destructor, which destroys the embedded list tree and restores the base table.
- 00c61be0  `?Add@CPKArray@@QAEXK@Z`  
  one-source:libpk/CAmbientEvent.h Cells array at +0x80. AddCell 00c44b50 calls after comparing the unsigned index with CPKArray::GetCapacity. Writes Data[Count] and increments Count at +8.
- 00c61c90  `??1CPKVoiceHandle@@QAE@XZ`  
  one-source:ClearEvents at 00c44d30. The method is a no-op. ClearEvents binds this destructor after Release on each list entry and before deletion. CAmbientEvent derives from CPKVoiceHandle.
- 00c62140  `??1CAmbientChannel@@QAE@XZ`  
  one-source:00c471c0 list drain and 00c62120 constructor. ClearChannels calls this empty destructor on the same list element after removing the handle and before freeing its storage.
- 00c62150  `?GetHandleTable@CAmbientChannel@@QAEPAVCHandleTable@@PAVCAmbientSource@@@Z`  
  one-source:00c621b0 CAmbientChannel::Update. Update already uses this spelling for the lookup through the source, set, bank and sound system. ReleaseHandle at 00c62180 dispatches slot 22 on its result.
- 00c62180  `?ReleaseHandle@CAmbientChannel@@QAEXPAVCAmbientSource@@@Z`  
  one-source:ClearChannels at 00c471c0. Channel at source list +0x38 receives the source pointer. If handle +4 is valid, releases via slot 22 of the table from 00c62150.
- 00c62320  `??0CAmbientTrigger@@QAE@K@Z`  
  one-source:CreateTriggers at 00c47050. CreateTriggers passes an unsigned sound ID. The constructor stores it at +0, marks the handle at +8 invalid and clears the offset vector.
- 00c62340  `??1CAmbientTrigger@@QAE@XZ`  
  one-source:00c47170 list drain and 00c62320 constructor. ClearTriggers calls this empty destructor on the same list element after removing the handle and before freeing its storage.
- 00c62500  `?RemoveHandle@CAmbientTrigger@@QAEXPAVCAmbientSource@@@Z`  
  one-source:CAmbientTrigger in ProcessTriggers at 00c46f90 and CreateTriggers at 00c47050. Play at 00c62530 binds this spelling. The same trigger in ClearTriggers at 00c47170 releases its handle before the empty destructor.
