# C_ATMOS_1: the atmosphere system, its channels and its map registry write whole class tables

Account C link-first kit, 123 rows. 39 are edited. 35 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys; 0x01215000 gets the `// Leaf:` line that it lacked. 49 are not edited and their own code is the same: 18 of them are unwind rows, and the text of an included header, libpk/CSoundSystemOwner.h, changes.

## Why

This kit finishes the atmosphere system of the audio library (libpk), whose lists, atmosphere class and mixer flags landed with C_EVENT_LISTS_1. At HEAD the classes stood in other systems: the camera (`CTCCameraPointFixedPoint`), combat, dice games (`CDiceQuadBase`), particles, and a constraint `CConstraintRepeat_00c38470`. Their class tables had one slot, or no slot of the right name.

- **The system** (`PKCDeferredBank`, table 0x012B29F8) implements `LHA::CAtmosSystem` slot for slot, 18 slots. Its constructor 0x00C14E40 and destructor 0x00C14F90 stand on the shared class now.
- **`CSoundAtmosChannel`** (0x012B53B0) implements `LHA::CChannel` (0x012B53A0): `DeleteMe`, `SetGain`, `GetMixerConfiguration` and the destructor.
- **The two registries**, `CResourceRegistry` and `CInstanceRegistry`, hold what the atmospheres have put into the maps and what still plays. Their functions here stood on class models of their own.
- **`CCoda3DSource`** (0x012B5AB0) belongs to the mixer below, not to the atmosphere system. 0x00C3DB80 creates one and wrote its table with four slots in place of nine. The switches it sets now are all in landed headers; C_PKTABLES_7 named the slots and left this row to this kit.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `CTypedListBase` | 0x012B1AB0 | 5 | 1 | 5 | 0x00C14E40 0x00C14F90 0x00C15A10 |
| `LHA::CAtmosSystem` | 0x012B27E0 | 18 | 1 | 18 | 0x00C14E40 0x00C14F90 0x00C15A10 |
| `LHA::CMixerConfiguration` | 0x012B2828 | 3 | 1,3 | 3 | 0x00C14E40 0x00C14F90 0x00C15A10 0x00C38470 |
| `PKCTRList<CSoundAtmos>` | 0x012B2888 | 16 | not on the list | 16 | 0x00C14E40 0x00C15A10 |
| `CSoundAtmosBankChannelList` | 0x012B28D8 | 18 | 1 | 18 | 0x00C14E40 0x00C14F90 0x00C15A10 |
| `PKCTRUnkeyedList<CSoundAtmos>` | 0x012B2920 | 17 | not on the list | 17 | 0x00C14E40 0x00C15A10 |
| `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>` | 0x012B2968 | 18 | not on the list | 18 | 0x00C14E40 0x00C15A10 |
| `CSoundAtmosList` | 0x012B29B0 | 17 | 1 | 17 | 0x00C14E40 0x00C14F90 0x00C15A10 |
| `PKCDeferredBank` | 0x012B29F8 | 18 | 1 | 18 | 0x00C14E40 0x00C14F90 0x00C15A10 |
| `LHA::CChannel` | 0x012B53A0 | 4 | 1 | 4 | 0x00C38470 0x00C38570 0x00C38680 |
| `CSoundAtmosChannel` | 0x012B53B0 | 4 | 1,4 | 4 | 0x00C38470 0x00C38570 0x00C38680 |
| `CCoda3DSource` | 0x012B5AB0 | 9 | 4 | 9 | 0x00C3DB80 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `CTypedListBase` 0x012B1AB0: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00C09890
- `LHA::CAtmosSystem` 0x012B27E0: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00BFEA08, 5 0x00BFEA08, 6 0x00BFEA08, 7 0x00BFEA08, 8 0x00BFEA08, 9 0x00BFEA08, 10 0x00BFEA08, 11 0x00BFEA08, 12 0x00BFEA08, 13 0x00BFEA08, 14 0x00BFEA08, 15 0x00BFEA08, 16 0x00BFEA08, 17 0x00C14780
- `LHA::CMixerConfiguration` 0x012B2828: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00C147B0
- `PKCTRList<CSoundAtmos>` 0x012B2888: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00C15380, 5 0x00C152B0, 6 0x00C152C0, 7 0x00C152D0, 8 0x00C152F0, 9 0x00C15310, 10 0x00C15450, 11 0x00C15330, 12 0x00C15340, 13 0x00C15350, 14 0x00C15360, 15 0x00C15370
- `CSoundAtmosBankChannelList` 0x012B28D8: 0 0x00C155D0, 1 0x00C155F0, 2 0x00C15620, 3 0x00C15640, 4 0x00C15660, 5 0x00C151A0, 6 0x00C151B0, 7 0x00C151C0, 8 0x00C151E0, 9 0x00C15200, 10 0x00C153A0, 11 0x00C15220, 12 0x00C15230, 13 0x00C15240, 14 0x00C15250, 15 0x00C15260, 16 0x00C15540, 17 0x00C155B0
- `PKCTRUnkeyedList<CSoundAtmos>` 0x012B2920: 0 0x00C15710, 1 0x00C15730, 2 0x00C15740, 3 0x00C157F0, 4 0x00C158A0, 5 0x00C152B0, 6 0x00C152C0, 7 0x00C152D0, 8 0x00C152F0, 9 0x00C15310, 10 0x00C15450, 11 0x00C15330, 12 0x00C15340, 13 0x00C15350, 14 0x00C15360, 15 0x00C15370, 16 0x00C156A0
- `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>` 0x012B2968: 0 0x00C155D0, 1 0x00C155F0, 2 0x00C15620, 3 0x00C15640, 4 0x00C158E0, 5 0x00C151A0, 6 0x00C151B0, 7 0x00C151C0, 8 0x00C151E0, 9 0x00C15200, 10 0x00C153A0, 11 0x00C15220, 12 0x00C15230, 13 0x00C15240, 14 0x00C15250, 15 0x00C15260, 16 0x00C15540, 17 0x00C155B0
- `CSoundAtmosList` 0x012B29B0: 0 0x00C15710, 1 0x00C15730, 2 0x00C15740, 3 0x00C157F0, 4 0x00C159F0, 5 0x00C152B0, 6 0x00C152C0, 7 0x00C152D0, 8 0x00C152F0, 9 0x00C15310, 10 0x00C15450, 11 0x00C15330, 12 0x00C15340, 13 0x00C15350, 14 0x00C15360, 15 0x00C15370, 16 0x00C156A0
- `PKCDeferredBank` 0x012B29F8: 0 0x00C14B20, 1 0x00C14B50, 2 0x00C14BC0, 3 0x00C14930, 4 0x00C148C0, 5 0x00C14970, 6 0x00C149E0, 7 0x00C14820, 8 0x00C14860, 9 0x00C14890, 10 0x00C14C30, 11 0x00C147F0, 12 0x00C14800, 13 0x00C14810, 14 0x00C14C40, 15 0x00C14CA0, 16 0x00C14D00, 17 0x00C15A10
- `LHA::CChannel` 0x012B53A0: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00C383B0
- `CSoundAtmosChannel` 0x012B53B0: 0 0x00C38410, 1 0x00C38600, 2 0x00C38400, 3 0x00C38680
- `CCoda3DSource` 0x012B5AB0: 0 0x00C3D910, 1 0x00C3D990, 2 0x00C3CFB0, 3 0x00C41060, 4 0x00C44170, 5 0x00C412D0, 6 0x00C41880, 7 0x00C418A0, 8 0x00C418C0

**Rows outside the kit that hold one of these tables.** Every place in Fable.exe's code that holds one of the twelve addresses was looked up, and the landed row there compiled from HEAD and its table read (vtgate2.py). That is 146 rows. 141 write every slot, among them 0x00C473F0, 0x00C2C6B0, 0x00C2CC60, 0x00C154F0, 0x00C159A0, 0x00C15900 and 0x00C15950. Five do not:

| Row | Table | At HEAD | Cured in |
|---|---|---|---|
| 0x00C09380, the destructor of the sound system | 0x012B1AB0 | 1 slot, `CRoot_00c09380` | C_BANK_CLASS_1 |
| 0x00C0A160 | 0x012B1AB0 | 1 slot, `CBase_012b1ab0` | C_BANK_CLASS_1 |
| 0x00C098D0, 0x00C09DB0 | 0x012B1AB0 | under the stand-in name `??_7T@@6B@` | C_BANK_CLASS_1 |
| 0x00C3D970 | 0x012B5AB0 | 1 slot, `C3DAnimationUtil` | open work, see below |

Three more places lie in small functions that have no row: 0x00C09880, 0x00C09AC0 (0x012B1AB0) and 0x00C14760 (0x012B27E0).

## The table of the system

0x012B29F8 has 18 slots, like `LHA::CAtmosSystem` in the class records of FableWin.pdb and Ego_r.pdb. The names of the slots are those of the interface:

| Slot | Function | Member |
|---|---|---|
| 0 | 0x00C14B20 | UpdateMaps |
| 1 | 0x00C14B50 | MuteMaps |
| 2 | 0x00C14BC0 | FreezeMaps |
| 3 | 0x00C14930 | SetMapSFXRangeOverrides |
| 4 | 0x00C148C0 | SetMapHandleGain |
| 5 | 0x00C14970 | IsMapHandleActive |
| 6 | 0x00C149E0 | RemoveMapHandle |
| 7 | 0x00C14820 | SetMapBlendTime |
| 8 | 0x00C14860 | SetSFXDampingDistance |
| 9 | 0x00C14890 | SetSFXDampingWeight |
| 10 | 0x00C14C30 | DeleteMe |
| 11 | 0x00C147F0 | GetGeneralMixerConfiguration |
| 12 | 0x00C14800 | GetAmbientMixerConfiguration |
| 13 | 0x00C14810 | GetSFXMixerConfiguration |
| 14 | 0x00C14C40 | NewAtmos |
| 15 | 0x00C14CA0 | GetAtmosCount |
| 16 | 0x00C14D00 | GetAtmos |
| 17 | 0x00C15A10 | the deleting destructor (at HEAD `T::VecDel`; now a thin row of 0x00C14E40) |

## What changes in the code

- **Calls that named something else.** 0x00C148C0, 0x00C14970 and 0x00C149E0 called 0x00C2A300, 0x00C2A320 and 0x00C2A6D0 through three classes `CTarget_<address>`. They are members of `CResourceRegistry`: `SetEntryValue`, `HasEntry`, `ReleaseByKey`. 0x00C14C40 called the constructor 0x00C2CBD0 as the copy constructor of a combat action.
- **0x00C088D0 had three names**: `Sub::Run_00c088d0` in 0x00C14C30, `CSoundSystem::ReleaseDevice` in 0x00C09380, and a class of the input manager in its own row. Under the lock it deletes the object at +0x64 of the sound system, which `LHA::CSystem::GetAtmosSystem` returns, and clears the pointer. Its name is `CSoundSystem::DeleteAtmosSystem`, descriptive.
- **0x00C14AD0 is `PKCDeferredBank::DeleteBankChannels`** (descriptive). It looks up, again and again, a channel whose driver group belongs to the bank, and has its atmosphere delete it. Its only caller, 0x00C08940, is in the kit.
- **The registries.** 0x00C2A300, 0x00C2A320, 0x00C2A5C0, 0x00C2A640, 0x00C2A6D0, 0x00C2AA70, 0x00C2AA90 and 0x00C2BEA0 had a class model each; they use libpk/CResourceRegistry.h and the headers of the entries now. The entry of the registry has one name, `CResourceWorld`, as in the landed lists; the local `CResourceEntry` is gone from these rows.
- **One parameter type corrected.** 0x00C2A300 was `SetEntryValue(unsigned long, long)`. Its only caller passes the float of `SetMapHandleGain(unsigned int, float)` on, so the second parameter is a float.

## The tests

27 tests change. "HEAD" says what the test was before:

- **A**, 5 rows: it had no check; it created an object at most and printed the pass text.
- **B**, 22 rows: it held a copy of the function on classes of its own and checked that copy, not the row.

A new test includes the row's file and calls the row's function; the functions that one calls are recorders in the test. What the old test asked of the function is asked again, now of the row itself. The pass text is the one in the catalog.

| Row | HEAD | What the test checks now |
|---|---|---|
| 0x00C088D0 | B | the system at +0x64 is deleted through its slot 17 and the pointer cleared, under the lock; without one nothing happens |
| 0x00C147F0 | A | the settings are the member at +0x78 |
| 0x00C14800 | A | the settings are the member at +0x84 |
| 0x00C14810 | A | the settings are the member at +0x90 |
| 0x00C14820 | B | the time goes to +0xc8 of the map system, and nothing else changes |
| 0x00C14860 | B | the value goes to +0x9c of the system, under the lock, and nothing else changes |
| 0x00C14890 | B | the value goes to +0xa0 of the system, under the lock, and nothing else changes |
| 0x00C148C0 | B | the handle and the gain go to the map system, under the lock |
| 0x00C14930 | B | the flag at +0xce of the map system takes the value, and nothing else changes |
| 0x00C14970 | B | the map system is asked for the handle, under the lock, and its answer comes back |
| 0x00C149E0 | B | the map system releases the handle, under the lock |
| 0x00C14A50 | B | the map system lets go of the atmosphere first, then what plays, then the atmosphere is deleted |
| 0x00C14AD0 | B | every channel of the bank is deleted by its own atmosphere; the channels of another bank stay |
| 0x00C14B20 | B | UpdateMaps sets the flag at +4 of the map system, under the lock, and nothing else |
| 0x00C14B50 | B | MuteMaps stores a new state and marks the maps as changed; the state it already has changes nothing |
| 0x00C14BC0 | B | FreezeMaps stores a new state and marks the maps as changed; the state it already has changes nothing |
| 0x00C14C30 | A | DeleteMe goes to the sound system at +4 |
| 0x00C14C40 | B | a new atmosphere of 0x44 bytes that knows this system |
| 0x00C14CA0 | B | the count of the list at +0x10, under the lock |
| 0x00C14D00 | B | the atmosphere at that place of the list at +0x10, under the lock |
| 0x00C2A300 | B | the entry that the list at +0x68 finds for the handle gets the gain at +0x160; without an entry nothing is written |
| 0x00C38400 | A | the mixer settings are the member at +0x40 |
| 0x00C38410 | B | DeleteMe asks the atmosphere, under the lock, to delete this channel |
| 0x00C38470 | B | the destructor takes the channel out of the system's list and out of its atmosphere's, and leaves the others |
| 0x00C38570 | B | a new channel keeps its atmosphere and group, sets its gain at once and joins both lists |
| 0x00C38600 | B | SetGain gives the gain at +0xc a new target to reach within the time, under the lock |
| 0x00C38680 | B | through slot 3 the destructor runs, and the object is freed only when it is deleted |


## Names

The interfaces `LHA::CAtmosSystem`, `LHA::CAtmos`, `LHA::CChannel` and `LHA::CMixerConfiguration` and the names of their slots come from the class records of FableWin.pdb and Ego_r.pdb. libpk itself has no PDB record and no RTTI, so the names of its own classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The class name `PKCDeferredBank` stays, by the owner's decision of 2026-11-01. No address has two names, and no name stands on two addresses.

Renamed functions of the kit:

- 0x00C088D0 `CSoundSystem::DeleteAtmosSystem` (at HEAD `?ReleaseDevice@CInputManagerDX_00c088d0@@QAEXXZ`)
- 0x00C147F0 `PKCDeferredBank::GetGeneralMixerConfiguration` (at HEAD `?GetMemberAddress_00c147f0@T@@QAEPAUSub@@XZ`)
- 0x00C14800 `PKCDeferredBank::GetAmbientMixerConfiguration` (at HEAD `?GetMemberAddress_00c14800@T@@QAEPAUSub@@XZ`)
- 0x00C14810 `PKCDeferredBank::GetSFXMixerConfiguration` (at HEAD `?GetMemberAddress_00c14810@T@@QAEPAUSub@@XZ`)
- 0x00C148C0 `PKCDeferredBank::SetMapHandleGain` (at HEAD `?Transfer@CPersistContext_00c148c0@@QAEXPAX0@Z`)
- 0x00C14AD0 `PKCDeferredBank::DeleteBankChannels` (at HEAD `?ReleaseTarget@CEntryOwner_00c14ad0@@QAEXPAX@Z`)
- 0x00C14B50 `PKCDeferredBank::MuteMaps` (at HEAD `?SetOptionCC@PKCDeferredBank@@UAEX_N@Z`)
- 0x00C14BC0 `PKCDeferredBank::FreezeMaps` (at HEAD `?SetOptionCD@PKCDeferredBank@@UAEX_N@Z`)
- 0x00C14C30 `PKCDeferredBank::DeleteMe` (at HEAD `?ForwardToMember_00c14c30@T@@QAEXXZ`)
- 0x00C14C40 `PKCDeferredBank::NewAtmos` (at HEAD `?Clone@CCombatActionBase@N_00c2cbd0@@QAEPAU12@XZ`)
- 0x00C14E40 `PKCDeferredBank::PKCDeferredBank` (at HEAD `??0PKCDeferredBank@@QAE@PAVCThing@@PBUCDiceGameSetup@@J@Z`)
- 0x00C15A10 `PKCDeferredBank::`scalar_deleting_destructor'` (at HEAD `?VecDel@T@@QAEPAXI@Z`)
- 0x00C2A300 `CResourceRegistry::SetEntryValue` (at HEAD `?SetEntryValue@CResourceRegistry@@QAEXKJ@Z`)
- 0x00C2A5C0 `CResourceRegistry::ReleaseEntry` (at HEAD `?ReleaseEntry@CResourceRegistry@@QAEXPAUCResourceEntry@@@Z`)
- 0x00C2AA70 `CResourceWorld::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2AA90 `CGridCursor::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2BEA0 `CSoundEmitter::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2bea0@T@@QAEPAXI@Z`)
- 0x00C38400 `CSoundAtmosChannel::GetMixerConfiguration` (at HEAD `?GetMixerConfiguration@CConstraintRepeat_00c38470@@UAEPAXXZ`)
- 0x00C38410 `CSoundAtmosChannel::DeleteMe` (at HEAD `?DeleteMe@CConstraintRepeat_00c38470@@UAEXXZ`)
- 0x00C38470 `CSoundAtmosChannel::~CSoundAtmosChannel` (at HEAD `??1CConstraintRepeat_00c38470@@QAE@XZ`)
- 0x00C38570 `CSoundAtmosChannel::CSoundAtmosChannel` (at HEAD `??0CConstraintRepeat_00c38470@@QAE@PAUCProgram_00c38470@@PAXM@Z`)
- 0x00C38600 `CSoundAtmosChannel::SetGain` (at HEAD `?SetGain@CConstraintRepeat_00c38470@@UAEXMM@Z`)
- 0x00C38680 `CSoundAtmosChannel::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)

## Headers

Changed: libpk/CResourceRegistry.h gets FABLE_RETAIL_CRESOURCEREGISTRY_RELEASE_ENTRY, off by default. libpk/CSoundSystemOwner.h: the member function at 0x00C088D0 is declared as `DeleteAtmosSystem` in place of `ReleaseDevice`; the only landed callers are rows of this kit and 0x00C09380 (OPEN_CALLERS.tsv), which does not include the header.

**49 rows are in the kit only because the text of an included header, libpk/CSoundSystemOwner.h, changes for them; their own code is the same:** 0x00C089F0 0x00C08B70 0x00C08C50 0x00C091A0 0x00C09270 0x00C092D0 0x00C0A550 0x00C0A560 0x00C0A570 0x00C0A580 0x00C0A590 0x00C0A5A0 0x00C0A5B0 0x00C15C70 0x00C19680 0x00C196A0 0x00C1C110 0x00C34410 and the unwind rows 0x01210A77 0x01210A7F 0x01210B36 0x01210B5A 0x01210B6C 0x01211C18 0x01212100 0x01212460. Twenty-three more read the same header through rows of C_PKTABLES_7 and C_EVENT_LISTS_1, which have both landed: 0x00C08B80 0x00C09110 0x00C09860 0x00C09AD0 0x00C0AB60 0x00C0AF20 0x00C0B380 0x00C11180 0x00C111C0 0x00C15A70 0x00C15C00 0x00C16050 0x00C2CAD0 and the unwind rows 0x01210A5A 0x01210A62 0x01210B1C 0x01210B24 0x01210E3E 0x01210F03 0x01211C06 0x01211C72 0x01211C7A 0x012139B7. None of their files changes.

**0x00C3DB80 and the deleting destructor of the 3D source.** Slot 0 of the class table 0x012B5AB0 is 0x00C3D910, the vector form of the deleting destructor (87 bytes). At HEAD the object of this row held the scalar form instead (30 bytes), and its class table went to that copy. VC7.1 writes the vector form only in a file that makes an array of the class. Retail's file does: `CCodaContext::Create` 0x00C3DFD0, a member of the same class, makes one. The row has a helper now that is never called and makes such an array, marked as scaffolding, as 0x00C3D910 has. The copy in the object is identical to 0x00C3D910, and Create3DSource itself is unchanged.

**0x01215000, the unwind row of 0x00C3DB80.** It is in the kit because it includes the file of 0x00C3DB80, which is edited. Its own change is one comment line: it gets the `// Leaf:` line that it lacked, with the name of its parent. The name tracker can read the row's name from that line now, so its state goes from "unmeasured" to "agree_unverified" (EXPECTED_MOVES.tsv). Its line in self_symbols.tsv says `DIFFER(335v21)` with the section `.text$x`, and it stays so. Measured with this kit's text: the row's own block, 21 bytes in `.text$x`, equals Fable.exe with the relocation fields masked, before and after the kit, and its two calls go to 0x00C33100 (CCodaObjectBase::operator delete) and to the frame handler. The two numbers of the line are something else: the check that wrote it compares the function whose name the row carries, `CCodaContext::Create3DSource` with 335 bytes, with the 21 bytes of the unwind code. The function has 335 bytes here too. 0x01214FE0, the unwind row of Create2DSource, has a line of the same kind.

**Two headers end with this kit** (`delete` lines in FILES.tsv): libpk/CConstraintRepeat_00c38470.h, whose only users were 0x00C38400, 0x00C38410, 0x00C38570 and 0x00C38600, all rows of this kit, and libpk/CEventScript.h, which after C_EVENT_LISTS_1 only that header included. A search over rebuild/src, rebuild/tests and rebuild/include, on the tree with this kit in it, finds no other include.

The kit uses headers of C_PKLISTS_1, C_PKTABLES_2, C_PKLISTS_2, C_PKTABLES_3, C_SOUNDMGR_1 and C_PKTABLES_7, and of C_EVENT_LISTS_1; all have landed.

Headers that another kit of account C changes too, with the order: libpk/CSoundSystemOwner.h (after C_EVENT_LISTS_1, before C_BANK_CLASS_1).

## Compiler flags

2 rows get new flags in the catalog (CATALOG_EDITS.tsv):

- from `none` to `/O2 /Oy /W3 /EHsc`: 0x00C15A10, 0x00C38680

Two rows get the flags /O2 /Oy /W3 /EHsc of the file they stand in (CATALOG_EDITS.tsv; A's yes of 2026-12-26, 01:32 and 01:58 UTC). 0x00C38680 calls 0x00C38470 and 0x00C15A10 calls 0x00C14F90 (at 0x00C15A13); both callees have a frame.

The own function of each of these rows is byte-equal to Fable.exe with the flags, and no other function of the files changes. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.

## Callers

OPEN_CALLERS.tsv names the landed callers outside the kit that bind another name for a function of this kit. All of these names stood there at HEAD.

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x00C15A10 of 0x00C14E40
- 0x00C38680 of 0x00C38570

## Unwind code: LEAFEQ_SITE.tsv

LEAFEQ_SITE.tsv has 18 lines for 18 unwind rows of 2 functions. At HEAD each of these functions calls several different destructors in its unwind code by one made-up name. Fable.exe calls a different one at each place. A rename has one new name per old name, so the file names each place, and the gate (leafeq_site.py) reads the target of each one in Fable.exe. The unwind rows of one function all hold its whole unwind block, therefore the same places come once per row: the 18 lines are 4 places. The lines were written by a script from the jump targets in Fable.exe. The tables below show the unwind code of each function in the order of Fable.exe, with every jump of its unwind rows; the target can be read at the address of the jump. "No" in the last column: the rename itself gives the name there, or the function called has another old name.

**0x00C14E40, PKCDeferredBank::PKCDeferredBank.** Name at HEAD: `??1CDiceRuleHolderBase@@UAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x012119FA | 0x00C14770 | `LHA::CAtmosSystem::~CAtmosSystem` | no |
| 2 | 0x01211A02 | 0x00C15440 | `PKCTRUnkeyedList<CSoundAtmos>::~PKCTRUnkeyedList` | yes |
| 3 | 0x01211A0D | 0x00C15950 | `CSoundAtmosList::~CSoundAtmosList` | no |
| 4 | 0x01211A15 | 0x00C15170 | `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::~PKCTRMultiKeyedList` | yes |
| 5 | 0x01211A20 | 0x00C154F0 | `CSoundAtmosBankChannelList::~CSoundAtmosBankChannelList` | no |
| 6 | 0x01211A2B | 0x00C147D0 | `CFlagOverride::~CFlagOverride` | no |
| 7 | 0x01211A39 | 0x00C147D0 | `CFlagOverride::~CFlagOverride` | no |
| 8 | 0x01211A47 | 0x00C147D0 | `CFlagOverride::~CFlagOverride` | no |
| 9 | 0x01211A67 | 0x00BFEB34 | `__CxxFrameHandler, the frame handler of the runtime library` | no |
| | the unwind rows, each with its number of lines | 0x012119F7: 1, 0x012119FF: 1, 0x01211A07: 1, 0x01211A12: 1, 0x01211A1A: 1, 0x01211A25: 1, 0x01211A30: 1, 0x01211A3E: 1, 0x01211A4C: 1, 0x01211A57: 1 | | |

**0x00C14F90, PKCDeferredBank::~PKCDeferredBank.** Name at HEAD: `??1CDiceRuleHolderBase@@UAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x01211A6F | 0x00C14770 | `LHA::CAtmosSystem::~CAtmosSystem` | no |
| 2 | 0x01211A7A | 0x00C15950 | `CSoundAtmosList::~CSoundAtmosList` | no |
| 3 | 0x01211A85 | 0x00C154F0 | `CSoundAtmosBankChannelList::~CSoundAtmosBankChannelList` | no |
| 4 | 0x01211A90 | 0x00C147D0 | `CFlagOverride::~CFlagOverride` | no |
| 5 | 0x01211A9E | 0x00C147D0 | `CFlagOverride::~CFlagOverride` | no |
| 6 | 0x01211AAC | 0x00C147D0 | `CFlagOverride::~CFlagOverride` | no |
| 7 | 0x01211AB4 | 0x00C15170 | `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::~PKCTRMultiKeyedList` | yes |
| 8 | 0x01211ABC | 0x00C15440 | `PKCTRUnkeyedList<CSoundAtmos>::~PKCTRUnkeyedList` | yes |
| | the unwind rows, each with its number of lines | 0x01211A6C: 1, 0x01211A74: 1, 0x01211A7F: 1, 0x01211A8A: 1, 0x01211A95: 1, 0x01211AA3: 1, 0x01211AB1: 1, 0x01211AB9: 1 | | |

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** 40 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 5 homes, 0x00C15A10, 0x00C2AA70, 0x00C2AA90, 0x00C2BEA0, 0x00C38680, go from strong to pick-any. 5 of them are deleting destructors (0x00C15A10 0x00C2AA70 0x00C2AA90 0x00C2BEA0 0x00C38680), which VC7.1 always makes pick-any. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 123 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers or a changed source (--headers).** 253 landed rows outside the kit include one of the 2 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 74 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 94 addresses that got a name: 52 end as agree_std, 37 end as agree_descriptive, 5 end as agree_unverified.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names have another signature in a PDB.

**LEFT.tsv.** No line: all 123 rows proved.

**Open work.**

- 0x00C3D970 is the constructor of `CCoda3DSource`: it calls 0x00C42D60 and stores the table 0x012B5AB0, and the landed row 0x00C3DFD0 calls it as `??0CCoda3DSource@@QAE@XZ`. Its own row still has the class `C3DAnimationUtil` with one virtual function, so its object writes the table with one slot. Found when this kit was checked; it needs a kit of its own.
- 0x00C09380, the destructor of the sound system, still calls 0x00C088D0 by its old name `CSoundSystem::ReleaseDevice`; it is a row of C_BANK_CLASS_1.
- The lock 0x0143BB14 is `g_lock_0143bb14` in these rows, as in the other landed rows; a better name for all of them together comes in a later kit.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 0dfa92fefc; stage sha 02c76f4ebdd748159bce6b063484f38840a1bd2c.

## Landing

- Queue subject: land: the atmosphere system, its channels and its map registry write whole class tables, 123 rows
- Body: 123 rows, 39 of them edited. The atmosphere system of the audio library implements LHA::CAtmosSystem slot for slot, its channels LHA::CChannel, all on shared classes, so VC7.1 writes every slot of their class tables. The interface names come from both PDBs, the names of the library classes are descriptive. 2 rows get the /EHsc flag of the file they stand in.
