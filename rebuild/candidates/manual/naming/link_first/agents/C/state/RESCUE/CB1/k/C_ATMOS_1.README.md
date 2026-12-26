# C_ATMOS_1: the atmosphere system, its channels and its map registry write whole class tables

Account C link-first kit, 105 rows. 55 are edited. 50 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. @@THINJOIN@@

## Why

This kit finishes the atmosphere system of the audio library (libpk), whose lists C_EVENT_LISTS_1 lands. At HEAD the classes stood in other systems: the camera (`CTCCameraPointFixedPoint`), combat (`CCombat`, `CCombatEventSource`), dice games (`CDiceQuadBase`), particles, and a constraint `CConstraintRepeat_00c38470`. Their class tables had one slot, or no slot of the right name.

- **The system** (`PKCDeferredBank`, table 0x012B29F8) implements `LHA::CAtmosSystem` slot for slot, 18 slots. Its constructor 0x00C14E40 and destructor 0x00C14F90 stand on the shared class now.
- **`CSoundAtmosChannel`** (0x012B53B0) implements `LHA::CChannel` (0x012B53A0): `DeleteMe`, `SetGain`, `GetMixerConfiguration` and the destructor.
- **`CFlagOverride`** (0x012B4630) implements `LHA::CMixerConfiguration` (0x012B2828): `SetGainFaderSend`, `SetPitchFaderSend` and the destructor.
- **`LHA::CAtmos`** (0x012B463C) has seven pure slots and a destructor.
- **The two registries**, `CResourceRegistry` and `CInstanceRegistry`, hold what the atmospheres have put into the maps and what still plays. Six functions of them stood on classes of the game.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `CTypedListBase` | 0x012B1AB0 | 5 | 1 | 5 | 0x00C147D0 0x00C14E40 0x00C14F90 0x00C2C700 0x00C2C710 |
| `LHA::CAtmosSystem` | 0x012B27E0 | 18 | 1 | 18 | 0x00C14E40 0x00C14F90 |
| `LHA::CMixerConfiguration` | 0x012B2828 | 3 | 1,3 | 3 | 0x00C147B0 0x00C147D0 0x00C14E40 0x00C14F90 0x00C2C6B0 0x00C2C6E0 0x00C2C700 0x00C2C710 0x00C38470 |
| `PKCTRList<CSoundAtmos>` | 0x012B2888 | 16 | not on the list | 16 | 0x00C14E40 |
| `CSoundAtmosBankChannelList` | 0x012B28D8 | 18 | 1 | 18 | 0x00C14E40 0x00C14F90 |
| `PKCTRUnkeyedList<CSoundAtmos>` | 0x012B2920 | 17 | not on the list | 17 | 0x00C14E40 |
| `PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>` | 0x012B2968 | 18 | not on the list | 18 | 0x00C14E40 |
| `CSoundAtmosList` | 0x012B29B0 | 17 | 1 | 17 | 0x00C14E40 0x00C14F90 |
| `PKCDeferredBank` | 0x012B29F8 | 18 | 1 | 18 | 0x00C14E40 0x00C14F90 |
| `CFlagOverride` | 0x012B4630 | 3 | 1 | 3 | 0x00C147B0 0x00C2C6B0 0x00C2C6E0 |
| `LHA::CAtmos` | 0x012B463C | 8 | 1 | 8 | 0x00C147D0 0x00C2C700 0x00C2C710 |
| `PKCTRUnkeyedList<CSoundAtmosChannel>` | 0x012B4670 | 17 | not on the list | 17 | 0x00C147D0 0x00C2C700 0x00C2C710 |
| `CSoundAtmosChannelList` | 0x012B46B8 | 17 | 12,17 | 17 | 0x00C147D0 0x00C2C700 0x00C2C710 |
| `CSoundAtmos` | 0x012B46FC | 8 | not on the list | 8 | 0x00C147D0 0x00C2C700 0x00C2C710 |
| `LHA::CChannel` | 0x012B53A0 | 4 | 1 | 4 | 0x00C38470 0x00C38570 0x00C38680 |
| `CSoundAtmosChannel` | 0x012B53B0 | 4 | 1,4 | 4 | 0x00C38470 0x00C38570 0x00C38680 |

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
- `CFlagOverride` 0x012B4630: 0 0x00C2C590, 1 0x00C2C600, 2 0x00C2C6E0
- `LHA::CAtmos` 0x012B463C: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00BFEA08, 5 0x00BFEA08, 6 0x00BFEA08, 7 0x00C2C710
- `PKCTRUnkeyedList<CSoundAtmosChannel>` 0x012B4670: 0 0x00C2CE30, 1 0x00C2CE50, 2 0x00C2CE60, 3 0x00C2CF10, 4 0x00C2CFC0, 5 0x00C151A0, 6 0x00C151B0, 7 0x00C151C0, 8 0x00C151E0, 9 0x00C15200, 10 0x00C153A0, 11 0x00C15220, 12 0x00C15230, 13 0x00C15240, 14 0x00C15250, 15 0x00C15260, 16 0x00C2CDC0
- `CSoundAtmosChannelList` 0x012B46B8: 0 0x00C2CE30, 1 0x00C2CE50, 2 0x00C2CE60, 3 0x00C2CF10, 4 0x00C2D080, 5 0x00C151A0, 6 0x00C151B0, 7 0x00C151C0, 8 0x00C151E0, 9 0x00C15200, 10 0x00C153A0, 11 0x00C15220, 12 0x00C15230, 13 0x00C15240, 14 0x00C15250, 15 0x00C15260, 16 0x00C2CDC0
- `CSoundAtmos` 0x012B46FC: 0 0x00C2C750, 1 0x00C2C7E0, 2 0x00C2CAD0, 3 0x00C2C970, 4 0x00C2C9D0, 5 0x00C2C730, 6 0x00C2CA40, 7 0x00C2D0A0
- `LHA::CChannel` 0x012B53A0: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00C383B0
- `CSoundAtmosChannel` 0x012B53B0: 0 0x00C38410, 1 0x00C38600, 2 0x00C38400, 3 0x00C38680

**Rows outside the kit that hold one of these tables and are still wrong:**

- 0x012B1AB0: 0x00C473F0
- 0x012B2828: 0x00C2CC60
- 0x012B28D8: 0x00C154F0 0x00C159A0
- 0x012B29B0: 0x00C15900 0x00C15950
- 0x012B46B8: 0x00C2CC60

The destructor of the sound system, 0x00C09380, also writes tables of this library with too few slots. It belongs to the group of `CSoundSystem` and `CItemDispatcher` and is cured in C_BANK_CLASS_1.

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
| 17 | 0x00C15A10 | the deleting destructor (a row that is right at HEAD) |

## What changes in the code

- **Calls that named something else.** 0x00C148C0, 0x00C14970 and 0x00C149E0 called 0x00C2A300, 0x00C2A320 and 0x00C2A6D0 through three classes `CTarget_<address>`. They are members of `CResourceRegistry`: `SetEntryValue`, `HasEntry`, `ReleaseByKey`. 0x00C14C40 called the constructor 0x00C2CBD0 as the copy constructor of a combat action.
- **0x00C088D0 had three names**: `Sub::Run_00c088d0` in 0x00C14C30, `CSoundSystem::ReleaseDevice` in 0x00C09380, and a class of the input manager in its own row. Under the lock it deletes the object at +0x64 of the sound system, which `LHA::CSystem::GetAtmosSystem` returns, and clears the pointer. Its name is `CSoundSystem::DeleteAtmosSystem`, descriptive.
- **0x00C14AD0 is `PKCDeferredBank::DeleteBankChannels`** (descriptive). It looks up, again and again, a channel whose driver group belongs to the bank, and has its atmosphere delete it. Its only caller, 0x00C08940, is in the kit.
- **The registries.** 0x00C2A490 `AddEntry` and 0x00C2BB10 `CreateInstance` stood on the game classes `CTCPropertyContainer` and `CTCMapwho`. Both are called by the slots `AddToMapSystem` 0x00C2CA40 and `Play` 0x00C2CAD0 of the atmosphere. 0x00C2A5C0, 0x00C2A640, 0x00C2A6D0, 0x00C2AA70, 0x00C2AA90 and 0x00C2BEA0 had a class model each; they use libpk/CResourceRegistry.h and the headers of the entries now. The entry of the registry has one name, `CResourceWorld`, as in the landed lists.
- **One parameter type corrected.** 0x00C2A300 was `SetEntryValue(unsigned long, long)`. Its only caller passes the float of `SetMapHandleGain(unsigned int, float)` on, so the second parameter is a float.

## Names

The interfaces `LHA::CAtmosSystem`, `LHA::CAtmos`, `LHA::CChannel` and `LHA::CMixerConfiguration` and the names of their slots come from the class records of FableWin.pdb and Ego_r.pdb. libpk itself has no PDB record and no RTTI, so the names of its own classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The class name `PKCDeferredBank` stays, by the owner's decision of 2026-11-01. No address has two names, and no name stands on two addresses.

Renamed functions of the kit:

- 0x00C088D0 `CSoundSystem::DeleteAtmosSystem` (at HEAD `?ReleaseDevice@CInputManagerDX_00c088d0@@QAEXXZ`)
- 0x00C147B0 `LHA::CMixerConfiguration::`scalar_deleting_destructor'` (at HEAD `??_GCVtable_012b2828@@UAEPAXI@Z`)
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
- 0x00C2A300 `CResourceRegistry::SetEntryValue` (at HEAD `?SetEntryValue@CResourceRegistry@@QAEXKJ@Z`)
- 0x00C2A490 `CResourceRegistry::AddProperty` (at HEAD `?AddProperty@CTCPropertyContainer_00c2a490@@QAEJPAXJJ0000@Z`)
- 0x00C2A5C0 `CResourceRegistry::ReleaseEntry` (at HEAD `?ReleaseEntry@CResourceRegistry@@QAEXPAUCResourceEntry@@@Z`)
- 0x00C2AA70 `CResourceEntry::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2AA90 `CGridCursor::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2BB10 `CInstanceRegistry::CreateInstance` (at HEAD `?CreateInstance@CTCMapwho_00c2bb10@@QAEPAXPAX000PBUCVector3_00c2bb10@@JJ@Z`)
- 0x00C2BEA0 `CSoundEmitter::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c2bea0@T@@QAEPAXI@Z`)
- 0x00C2C590 `CFlagOverride::SetGainFaderSend` (at HEAD `?GetLeafDataFromWindow@CTCCameraPointFixedPoint_00c2c590@@QAEXPAX_N@Z`)
- 0x00C2C600 `CFlagOverride::SetPitchFaderSend` (at HEAD `?GetLeafDataFromWindow@CTCCameraPointFixedPoint_00c2c600@@QAEXPAX_N@Z`)
- 0x00C2C6E0 `CFlagOverride::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C2C700 `LHA::CAtmos::~CAtmos` (at HEAD `??1CScriptRoot@@UAE@XZ`)
- 0x00C2C710 `LHA::CAtmos::`scalar_deleting_destructor'` (at HEAD `??_GCVtable_012b463c@@UAEPAXI@Z`)
- 0x00C2C730 `CSoundAtmos::GetMixerConfiguration` (at HEAD `?GetMemberAddress_00c2c730@T@@QAEPAUSub@@XZ`)
- 0x00C2C750 `CSoundAtmos::DeleteMe` (at HEAD `?Register@CParticleProgram_00c2c750@@QAEXXZ`)
- 0x00C2C7E0 `CSoundAtmos::NewChannel` (at HEAD `?CreateParryBlockEvent@CCombatEventSource_00c2c7e0@@QAEPAUCEvent_00c2c7e0@@PAUCTarget_00c2c7e0@@PAX1@Z`)
- 0x00C2C8F0 `CSoundAtmos::DeleteChannel` (at HEAD `?HandleBlockParryEvent@CCombat_00c2c8f0@@QAEXPAUCEvent_00c2c8f0@@@Z`)
- 0x00C2C970 `CSoundAtmos::GetChannelCount` (at HEAD `?Query@CHTE_Executioner_00c2c970@@QAEJXZ`)
- 0x00C2C9D0 `CSoundAtmos::GetChannel` (at HEAD `?Query@CHTE_Executioner_00c2c9d0@@QAEJPAX@Z`)
- 0x00C2CA40 `CSoundAtmos::AddToMapSystem` (at HEAD `?CreateParryBlockEvent@CCombat_00c2ca40@@QAEPAXPAX00000@Z`)
- 0x00C2CAD0 `CSoundAtmos::Play` (at HEAD `?CreateInstance@CCombat_00c2cad0@@QAEPAXPAX0PBUC3DVector_00c2cad0@@00@Z`)
- 0x00C38400 `CSoundAtmosChannel::GetMixerConfiguration` (at HEAD `?GetMixerConfiguration@CConstraintRepeat_00c38470@@UAEPAXXZ`)
- 0x00C38410 `CSoundAtmosChannel::DeleteMe` (at HEAD `?DeleteMe@CConstraintRepeat_00c38470@@UAEXXZ`)
- 0x00C38470 `CSoundAtmosChannel::~CSoundAtmosChannel` (at HEAD `??1CConstraintRepeat_00c38470@@QAE@XZ`)
- 0x00C38570 `CSoundAtmosChannel::CSoundAtmosChannel` (at HEAD `??0CConstraintRepeat_00c38470@@QAE@PAUCProgram_00c38470@@PAXM@Z`)
- 0x00C38600 `CSoundAtmosChannel::SetGain` (at HEAD `?SetGain@CConstraintRepeat_00c38470@@UAEXMM@Z`)
- 0x00C38680 `CSoundAtmosChannel::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)

## Headers

Changed: libpk/CResourceRegistry.h gets FABLE_RETAIL_CRESOURCEREGISTRY_RELEASE_ENTRY, off by default. libpk/CSoundSystemOwner.h loses its own two-member model of `PKCDeferredBank`, whose class stands in libpk/CSoundAtmos.h; the line numbers stay, and every row that includes the header is in the check of the includers.

After this kit two landed headers have no user any more: libpk/CEventScript.h and libpk/CConstraintRepeat_00c38470.h. They stay where they are; account A decides about them at the landing.

The kit uses headers of C_PKLISTS_1, C_PKTABLES_2, C_PKLISTS_2, C_PKTABLES_3, C_SOUNDMGR_1, C_PKTABLES_7 and C_EVENT_LISTS_1, which land before it.

The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Compiler flags

5 rows get new flags in the catalog (CATALOG_EDITS.tsv; before: no /EHsc): 0x00C147B0, 0x00C2C6B0, 0x00C2C6E0, 0x00C2C710, 0x00C38680.

Five rows get the flags /O2 /Oy /W3 /EHsc of the file they stand in (CATALOG_EDITS.tsv; A's yes of 2026-12-26 01:32 UTC). 0x00C2C6B0 is called by 0x00C14E40, 0x00C2CBD0 and 0x00C38570, all with a frame; 0x00C38680 calls 0x00C38470, which has a frame; 0x00C2C6E0 calls 0x00C147D0, which has the flag at HEAD. 0x00C147B0 and 0x00C2C710 are thin rows of files with the flag: their own bytes are the same with and without it, so they prove nothing by themselves; the tables of their classes, 0x012B2828 and 0x012B463C, are stored in functions of the same file group.

The own function of each of these rows is byte-equal to Fable.exe with the flag, and no other function of the files changes. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.

## Callers

OPEN_CALLERS.tsv names the landed callers outside the kit that bind another name for a function of this kit. All of these names stood there at HEAD.

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x00C147B0, 0x00C2C6E0 of 0x00C2C6B0
- 0x00C147D0, 0x00C2C700, 0x00C2C710 of 0x00C2CBD0
- 0x00C38680 of 0x00C38570

## Unwind code: LEAFEQ_SITE.tsv

LEAFEQ_SITE.tsv has 18 lines for 18 unwind rows of 2 functions. At HEAD each of these functions calls several different destructors in its unwind code by one made-up name. Fable.exe calls a different one at each place. A rename has one new name per old name, so the file names each place, and the gate (leafeq_site.py) reads the target of each one in Fable.exe. The unwind rows of one function all hold its whole unwind block, therefore the same places come once per row: the 18 lines are 4 places. The lines were written by a script from the jump targets in Fable.exe. The tables below show the unwind code of each function in the order of Fable.exe, with every jump of its unwind rows; the target can be read at the address of the jump. "No" in the last column: the rename itself gives the name there, or the function called has another old name.

**0x00C14E40, PKCDeferredBank::PKCDeferredBank.** Name at HEAD: `??1CDiceRuleHolderBase@@UAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x012119FA | 0x00C14770 | `LHA::CAtmosSystem::~CAtmosSystem` | no |
| 2 | 0x01211A02 | 0x00C15440 | `Destructor of a polymorphic class with no members to release: MSVC still` | yes |
| 3 | 0x01211A0D | 0x00C15950 | `CVtable_012b29b0::~CVtable_012b29b0` | no |
| 4 | 0x01211A15 | 0x00C15170 | `Destructor of a polymorphic class with no members to release: MSVC still` | yes |
| 5 | 0x01211A20 | 0x00C154F0 | `CVtable_012b28d8::~CVtable_012b28d8` | no |
| 6 | 0x01211A2B | 0x00C147D0 | `CFlagOverride::~CFlagOverride` | no |
| 7 | 0x01211A39 | 0x00C147D0 | `CFlagOverride::~CFlagOverride` | no |
| 8 | 0x01211A47 | 0x00C147D0 | `CFlagOverride::~CFlagOverride` | no |
| 9 | 0x01211A67 | 0x00BFEB34 | `__CxxFrameHandler import thunk: linker-synthesised from an import-library record, not Fable source` | no |
| | the unwind rows, each with its number of lines | 0x012119F7: 1, 0x012119FF: 1, 0x01211A07: 1, 0x01211A12: 1, 0x01211A1A: 1, 0x01211A25: 1, 0x01211A30: 1, 0x01211A3E: 1, 0x01211A4C: 1, 0x01211A57: 1 | | |

**0x00C14F90, PKCDeferredBank::~PKCDeferredBank.** Name at HEAD: `??1CDiceRuleHolderBase@@UAE@XZ`.

| Order | Jump at | goes to | the destructor | named in the file |
|---|---|---|---|---|
| 1 | 0x01211A6F | 0x00C14770 | `LHA::CAtmosSystem::~CAtmosSystem` | no |
| 2 | 0x01211A7A | 0x00C15950 | `CVtable_012b29b0::~CVtable_012b29b0` | no |
| 3 | 0x01211A85 | 0x00C154F0 | `CVtable_012b28d8::~CVtable_012b28d8` | no |
| 4 | 0x01211A90 | 0x00C147D0 | `CFlagOverride::~CFlagOverride` | no |
| 5 | 0x01211A9E | 0x00C147D0 | `CFlagOverride::~CFlagOverride` | no |
| 6 | 0x01211AAC | 0x00C147D0 | `CFlagOverride::~CFlagOverride` | no |
| 7 | 0x01211AB4 | 0x00C15170 | `Destructor of a polymorphic class with no members to release: MSVC still` | yes |
| 8 | 0x01211ABC | 0x00C15440 | `Destructor of a polymorphic class with no members to release: MSVC still` | yes |
| | the unwind rows, each with its number of lines | 0x01211A6C: 1, 0x01211A74: 1, 0x01211A7F: 1, 0x01211A8A: 1, 0x01211A95: 1, 0x01211AA3: 1, 0x01211AB1: 1, 0x01211AB9: 1 | | |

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

**Open work.** - 0x00C09380, the destructor of the sound system, still calls 0x00C088D0 by its old name `CSoundSystem::ReleaseDevice`; it is a row of C_BANK_CLASS_1.
- 0x00C2C7E0 and 0x00C2C8F0 call 0x00C2A7F0, 0x00C2BCF0, 0x00C2A840 and 0x00C2BD40 by stand-in names, as at HEAD.
- The lock 0x0143BB14 is `g_lock_0143bb14` in these rows, as in the other landed rows; a better name for all of them together comes in a later kit.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the atmosphere system, its channels and its map registry write whole class tables, 105 rows
- Body: 105 rows, 55 of them edited. The atmosphere system of the audio library implements LHA::CAtmosSystem slot for slot, its channels LHA::CChannel and its mixer flags LHA::CMixerConfiguration, all on shared classes, so VC7.1 writes every slot of their class tables. The interface names come from both PDBs, the names of the library classes are descriptive. 5 rows get the /EHsc flag of the file they stand in.
