TITLE='the atmosphere system, its channels and its map registry write whole class tables'
MORE=[('012b2888', '??_7?$PKCTRList@VCSoundAtmos@@@@6B@', '00c14e40'), ('012b463c', 'CAtmos@LHA', '00c147d0 00c2c700 00c2c710'), ('012b27e0', 'CAtmosSystem@LHA', '00c14e40 00c14f90'), ('012b53a0', 'CChannel@LHA', '00c38470 00c38570 00c38680'), ('012b4630', 'CFlagOverride', '00c147b0 00c2c6b0 00c2c6e0'), ('012b2828', 'CMixerConfiguration@LHA', '00c147b0 00c147d0 00c14e40 00c14f90 00c2c6b0 00c2c6e0 00c2c700 00c2c710 00c38470'), ('012b46fc', 'CSoundAtmos', '00c147d0 00c2c700 00c2c710'), ('012b28d8', 'CSoundAtmosBankChannelList', '00c14e40 00c14f90'), ('012b53b0', 'CSoundAtmosChannel', '00c38470 00c38570 00c38680'), ('012b46b8', 'CSoundAtmosChannelList', '00c147d0 00c2c700 00c2c710'), ('012b29b0', 'CSoundAtmosList', '00c14e40 00c14f90'), ('012b1ab0', 'CTypedListBase', '00c147d0 00c14e40 00c14f90 00c2c700 00c2c710'), ('012b29f8', 'PKCDeferredBank', '00c14e40 00c14f90'), ('012b2920', '??_7?$PKCTRUnkeyedList@VCSoundAtmos@@@@6B@', '00c14e40'), ('012b4670', '??_7?$PKCTRUnkeyedList@VCSoundAtmosChannel@@@@6B@', '00c147d0 00c2c700 00c2c710'), ('012b2968', '??_7?$PKCTRMultiKeyedList@VCSoundAtmosChannel@@PAVCBank@LHA@@$1?GetBank@1@QBEABQAV23@XZ@@6B@', '00c14e40')]
TN={'??_7?$PKCTRItemAdapter@VCSoundAtmos@@@@6B@': 'PKCTRItemAdapter<CSoundAtmos>', '??_7?$PKCTRItemAdapter@VCSoundAtmosChannel@@@@6B@': 'PKCTRItemAdapter<CSoundAtmosChannel>', '??_7?$PKCTRList@VCSoundAtmos@@@@6B@': 'PKCTRList<CSoundAtmos>', 'CAtmos@LHA': 'LHA::CAtmos', 'CAtmosChannelUpdateVisitor': 'CAtmosChannelUpdateVisitor', 'CAtmosSystem@LHA': 'LHA::CAtmosSystem', 'CAtmosUpdateVisitor': 'CAtmosUpdateVisitor', 'CAtmosVisitor': 'CAtmosVisitor', 'CChannel@LHA': 'LHA::CChannel', 'CFlagOverride': 'CFlagOverride', 'CMixerConfiguration@LHA': 'LHA::CMixerConfiguration', 'CSoundAtmos': 'CSoundAtmos', 'CSoundAtmosBankChannelList': 'CSoundAtmosBankChannelList', 'CSoundAtmosChannel': 'CSoundAtmosChannel', 'CSoundAtmosChannelList': 'CSoundAtmosChannelList', 'CSoundAtmosList': 'CSoundAtmosList', 'CTypedListBase': 'CTypedListBase', 'CVtable_012b1c90': 'CVtable_012b1c90', 'CVtable_012b465c': 'CVtable_012b465c', 'PKCDeferredBank': 'PKCDeferredBank', '??_7?$PKCTRUnkeyedList@VCSoundAtmos@@@@6B@': 'PKCTRUnkeyedList<CSoundAtmos>', '??_7?$PKCTRUnkeyedList@VCSoundAtmosChannel@@@@6B@': 'PKCTRUnkeyedList<CSoundAtmosChannel>', '??_7?$PKCTRMultiKeyedList@VCSoundAtmosChannel@@PAVCBank@LHA@@$1?GetBank@1@QBEABQAV23@XZ@@6B@': 'PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>'}
WHY='''This kit finishes the atmosphere system of the audio library (libpk), whose lists C_EVENT_LISTS_1 lands. At HEAD the classes stood in other systems: the camera (`CTCCameraPointFixedPoint`), combat (`CCombat`, `CCombatEventSource`), dice games (`CDiceQuadBase`), particles, and a constraint `CConstraintRepeat_00c38470`. Their class tables had one slot, or no slot of the right name.

- **The system** (`PKCDeferredBank`, table 0x012B29F8) implements `LHA::CAtmosSystem` slot for slot, 18 slots. Its constructor 0x00C14E40 and destructor 0x00C14F90 stand on the shared class now.
- **`CSoundAtmosChannel`** (0x012B53B0) implements `LHA::CChannel` (0x012B53A0): `DeleteMe`, `SetGain`, `GetMixerConfiguration` and the destructor.
- **`CFlagOverride`** (0x012B4630) implements `LHA::CMixerConfiguration` (0x012B2828): `SetGainFaderSend`, `SetPitchFaderSend` and the destructor.
- **`LHA::CAtmos`** (0x012B463C) has seven pure slots and a destructor.
- **The two registries**, `CResourceRegistry` and `CInstanceRegistry`, hold what the atmospheres have put into the maps and what still plays. Six functions of them stood on classes of the game.'''
OUTTEXT='''The destructor of the sound system, 0x00C09380, also writes tables of this library with too few slots. It belongs to the group of `CSoundSystem` and `CItemDispatcher` and is cured in C_BANK_CLASS_1.'''
ITEMS=['''## The table of the system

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
| 17 | 0x00C15A10 | the deleting destructor (a row that is right at HEAD) |''','''## What changes in the code

- **Calls that named something else.** 0x00C148C0, 0x00C14970 and 0x00C149E0 called 0x00C2A300, 0x00C2A320 and 0x00C2A6D0 through three classes `CTarget_<address>`. They are members of `CResourceRegistry`: `SetEntryValue`, `HasEntry`, `ReleaseByKey`. 0x00C14C40 called the constructor 0x00C2CBD0 as the copy constructor of a combat action.
- **0x00C088D0 had three names**: `Sub::Run_00c088d0` in 0x00C14C30, `CSoundSystem::ReleaseDevice` in 0x00C09380, and a class of the input manager in its own row. Under the lock it deletes the object at +0x64 of the sound system, which `LHA::CSystem::GetAtmosSystem` returns, and clears the pointer. Its name is `CSoundSystem::DeleteAtmosSystem`, descriptive.
- **0x00C14AD0 is `PKCDeferredBank::DeleteBankChannels`** (descriptive). It looks up, again and again, a channel whose driver group belongs to the bank, and has its atmosphere delete it. Its only caller, 0x00C08940, is in the kit.
- **The registries.** 0x00C2A490 `AddEntry` and 0x00C2BB10 `CreateInstance` stood on the game classes `CTCPropertyContainer` and `CTCMapwho`. Both are called by the slots `AddToMapSystem` 0x00C2CA40 and `Play` 0x00C2CAD0 of the atmosphere. 0x00C2A5C0, 0x00C2A640, 0x00C2A6D0, 0x00C2AA70, 0x00C2AA90 and 0x00C2BEA0 had a class model each; they use libpk/CResourceRegistry.h and the headers of the entries now. The entry of the registry has one name, `CResourceWorld`, as in the landed lists.
- **One parameter type corrected.** 0x00C2A300 was `SetEntryValue(unsigned long, long)`. Its only caller passes the float of `SetMapHandleGain(unsigned int, float)` on, so the second parameter is a float.''']
NAMETEXT='''The interfaces `LHA::CAtmosSystem`, `LHA::CAtmos`, `LHA::CChannel` and `LHA::CMixerConfiguration` and the names of their slots come from the class records of FableWin.pdb and Ego_r.pdb. libpk itself has no PDB record and no RTTI, so the names of its own classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The class name `PKCDeferredBank` stays, by the owner's decision of 2026-11-01. No address has two names, and no name stands on two addresses.'''
HDRTEXT='''Changed: libpk/CResourceRegistry.h gets FABLE_RETAIL_CRESOURCEREGISTRY_RELEASE_ENTRY, off by default. libpk/CSoundSystemOwner.h loses its own two-member model of `PKCDeferredBank`, whose class stands in libpk/CSoundAtmos.h; the line numbers stay, and every row that includes the header is in the check of the includers.

After this kit two landed headers have no user any more: libpk/CEventScript.h and libpk/CConstraintRepeat_00c38470.h. They stay where they are; account A decides about them at the landing.

The kit uses headers of C_PKLISTS_1, C_PKTABLES_2, C_PKLISTS_2, C_PKTABLES_3, C_SOUNDMGR_1, C_PKTABLES_7 and C_EVENT_LISTS_1, which land before it.'''
FLAGTEXT='''Five rows get the flags /O2 /Oy /W3 /EHsc of the file they stand in (CATALOG_EDITS.tsv; A's yes of 2026-12-26 01:32 UTC). 0x00C2C6B0 is called by 0x00C14E40, 0x00C2CBD0 and 0x00C38570, all with a frame; 0x00C38680 calls 0x00C38470, which has a frame; 0x00C2C6E0 calls 0x00C147D0, which has the flag at HEAD. 0x00C147B0 and 0x00C2C710 are thin rows of files with the flag: their own bytes are the same with and without it, so they prove nothing by themselves; the tables of their classes, 0x012B2828 and 0x012B463C, are stored in functions of the same file group.'''
CALLERS='''OPEN_CALLERS.tsv names the landed callers outside the kit that bind another name for a function of this kit. All of these names stood there at HEAD.'''
OPEN='''- 0x00C09380, the destructor of the sound system, still calls 0x00C088D0 by its old name `CSoundSystem::ReleaseDevice`; it is a row of C_BANK_CLASS_1.
- 0x00C2C7E0 and 0x00C2C8F0 call 0x00C2A7F0, 0x00C2BCF0, 0x00C2A840 and 0x00C2BD40 by stand-in names, as at HEAD.
- The lock 0x0143BB14 is `g_lock_0143bb14` in these rows, as in the other landed rows; a better name for all of them together comes in a later kit.'''
SUBJECT='the atmosphere system, its channels and its map registry write whole class tables'
BODY='The atmosphere system of the audio library implements LHA::CAtmosSystem slot for slot, its channels LHA::CChannel and its mixer flags LHA::CMixerConfiguration, all on shared classes, so VC7.1 writes every slot of their class tables. The interface names come from both PDBs, the names of the library classes are descriptive. 5 rows get the /EHsc flag of the file they stand in.'
