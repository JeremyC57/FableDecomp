TITLE='the atmosphere system, its channels and its map registry write whole class tables'
MORE=[('012b5ab0', 'CCoda3DSource', '00c3db80'), ('012b2888', '??_7?$PKCTRList@VCSoundAtmos@@@@6B@', '00c14e40 00c15a10'), ('012b27e0', 'CAtmosSystem@LHA', '00c14e40 00c14f90 00c15a10'), ('012b53a0', 'CChannel@LHA', '00c38470 00c38570 00c38680'), ('012b2828', 'CMixerConfiguration@LHA', '00c14e40 00c14f90 00c15a10 00c38470'), ('012b28d8', 'CSoundAtmosBankChannelList', '00c14e40 00c14f90 00c15a10'), ('012b53b0', 'CSoundAtmosChannel', '00c38470 00c38570 00c38680'), ('012b29b0', 'CSoundAtmosList', '00c14e40 00c14f90 00c15a10'), ('012b1ab0', 'CTypedListBase', '00c14e40 00c14f90 00c15a10'), ('012b29f8', 'PKCDeferredBank', '00c14e40 00c14f90 00c15a10'), ('012b2920', '??_7?$PKCTRUnkeyedList@VCSoundAtmos@@@@6B@', '00c14e40 00c15a10'), ('012b2968', '??_7?$PKCTRMultiKeyedList@VCSoundAtmosChannel@@PAVCBank@LHA@@$1?GetBank@1@QBEABQAV23@XZ@@6B@', '00c14e40 00c15a10')]
TN={'CCoda3DSource': 'CCoda3DSource', '??_7?$PKCTRItemAdapter@VCSoundAtmos@@@@6B@': 'PKCTRItemAdapter<CSoundAtmos>', '??_7?$PKCTRItemAdapter@VCSoundAtmosChannel@@@@6B@': 'PKCTRItemAdapter<CSoundAtmosChannel>', '??_7?$PKCTRList@VCSoundAtmos@@@@6B@': 'PKCTRList<CSoundAtmos>', 'CAtmos@LHA': 'LHA::CAtmos', 'CAtmosChannelUpdateVisitor': 'CAtmosChannelUpdateVisitor', 'CAtmosSystem@LHA': 'LHA::CAtmosSystem', 'CAtmosUpdateVisitor': 'CAtmosUpdateVisitor', 'CAtmosVisitor': 'CAtmosVisitor', 'CChannel@LHA': 'LHA::CChannel', 'CFlagOverride': 'CFlagOverride', 'CMixerConfiguration@LHA': 'LHA::CMixerConfiguration', 'CSoundAtmos': 'CSoundAtmos', 'CSoundAtmosBankChannelList': 'CSoundAtmosBankChannelList', 'CSoundAtmosChannel': 'CSoundAtmosChannel', 'CSoundAtmosChannelList': 'CSoundAtmosChannelList', 'CSoundAtmosList': 'CSoundAtmosList', 'CTypedListBase': 'CTypedListBase', 'CVtable_012b1c90': 'CVtable_012b1c90', 'CVtable_012b465c': 'CVtable_012b465c', 'PKCDeferredBank': 'PKCDeferredBank', '??_7?$PKCTRUnkeyedList@VCSoundAtmos@@@@6B@': 'PKCTRUnkeyedList<CSoundAtmos>', '??_7?$PKCTRUnkeyedList@VCSoundAtmosChannel@@@@6B@': 'PKCTRUnkeyedList<CSoundAtmosChannel>', '??_7?$PKCTRMultiKeyedList@VCSoundAtmosChannel@@PAVCBank@LHA@@$1?GetBank@1@QBEABQAV23@XZ@@6B@': 'PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>'}
WHY='''This kit finishes the atmosphere system of the audio library (libpk), whose lists, atmosphere class and mixer flags C_EVENT_LISTS_1 lands. At HEAD the classes stood in other systems: the camera (`CTCCameraPointFixedPoint`), combat, dice games (`CDiceQuadBase`), particles, and a constraint `CConstraintRepeat_00c38470`. Their class tables had one slot, or no slot of the right name.

- **The system** (`PKCDeferredBank`, table 0x012B29F8) implements `LHA::CAtmosSystem` slot for slot, 18 slots. Its constructor 0x00C14E40 and destructor 0x00C14F90 stand on the shared class now.
- **`CSoundAtmosChannel`** (0x012B53B0) implements `LHA::CChannel` (0x012B53A0): `DeleteMe`, `SetGain`, `GetMixerConfiguration` and the destructor.
- **The two registries**, `CResourceRegistry` and `CInstanceRegistry`, hold what the atmospheres have put into the maps and what still plays. Their functions here stood on class models of their own.
- **`CCoda3DSource`** (0x012B5AB0) belongs to the mixer below, not to the atmosphere system. 0x00C3DB80 creates one and wrote its table with four slots in place of nine. The switches it sets now are all in landed headers; C_PKTABLES_7 names the slots and leaves this row to this kit, because its unwind row 0x01215000 needed the comment line that C_PKTABLES_7 gives it.'''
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
| 17 | 0x00C15A10 | the deleting destructor (at HEAD `T::VecDel`; now a thin row of 0x00C14E40) |''','''## What changes in the code

- **Calls that named something else.** 0x00C148C0, 0x00C14970 and 0x00C149E0 called 0x00C2A300, 0x00C2A320 and 0x00C2A6D0 through three classes `CTarget_<address>`. They are members of `CResourceRegistry`: `SetEntryValue`, `HasEntry`, `ReleaseByKey`. 0x00C14C40 called the constructor 0x00C2CBD0 as the copy constructor of a combat action.
- **0x00C088D0 had three names**: `Sub::Run_00c088d0` in 0x00C14C30, `CSoundSystem::ReleaseDevice` in 0x00C09380, and a class of the input manager in its own row. Under the lock it deletes the object at +0x64 of the sound system, which `LHA::CSystem::GetAtmosSystem` returns, and clears the pointer. Its name is `CSoundSystem::DeleteAtmosSystem`, descriptive.
- **0x00C14AD0 is `PKCDeferredBank::DeleteBankChannels`** (descriptive). It looks up, again and again, a channel whose driver group belongs to the bank, and has its atmosphere delete it. Its only caller, 0x00C08940, is in the kit.
- **The registries.** 0x00C2A300, 0x00C2A320, 0x00C2A5C0, 0x00C2A640, 0x00C2A6D0, 0x00C2AA70, 0x00C2AA90 and 0x00C2BEA0 had a class model each; they use libpk/CResourceRegistry.h and the headers of the entries now. The entry of the registry has one name, `CResourceWorld`, as in the landed lists; the local `CResourceEntry` is gone from these rows.
- **One parameter type corrected.** 0x00C2A300 was `SetEntryValue(unsigned long, long)`. Its only caller passes the float of `SetMapHandleGain(unsigned int, float)` on, so the second parameter is a float.''']
NAMETEXT='''The interfaces `LHA::CAtmosSystem`, `LHA::CAtmos`, `LHA::CChannel` and `LHA::CMixerConfiguration` and the names of their slots come from the class records of FableWin.pdb and Ego_r.pdb. libpk itself has no PDB record and no RTTI, so the names of its own classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. The class name `PKCDeferredBank` stays, by the owner's decision of 2026-11-01. No address has two names, and no name stands on two addresses.'''
HDRTEXT='''Changed: libpk/CResourceRegistry.h gets FABLE_RETAIL_CRESOURCEREGISTRY_RELEASE_ENTRY, off by default. libpk/CSoundSystemOwner.h: the member function at 0x00C088D0 is declared as `DeleteAtmosSystem` in place of `ReleaseDevice`; the only landed callers are rows of this kit and 0x00C09380 (OPEN_CALLERS.tsv), which does not include the header.

**46 rows are in the kit only because the text of an included header, libpk/CSoundSystemOwner.h, changes for them; their own code is the same:** 0x00C089F0 0x00C08B70 0x00C08C50 0x00C091A0 0x00C09270 0x00C092D0 0x00C0A550 0x00C0A560 0x00C0A570 0x00C0A580 0x00C0A590 0x00C0A5A0 0x00C0A5B0 0x00C15C70 0x00C1C110 0x00C34410 and the unwind rows 0x01210A77 0x01210A7F 0x01210B36 0x01210B5A 0x01210B6C 0x01211C18 0x01212460. Twenty-three more read the same header through rows of C_PKTABLES_7 and C_EVENT_LISTS_1, which land before this kit: 0x00C08B80 0x00C09110 0x00C09860 0x00C09AD0 0x00C0AB60 0x00C0AF20 0x00C0B380 0x00C11180 0x00C111C0 0x00C15A70 0x00C15C00 0x00C16050 0x00C2CAD0 and the unwind rows 0x01210A5A 0x01210A62 0x01210B1C 0x01210B24 0x01210E3E 0x01210F03 0x01211C06 0x01211C72 0x01211C7A 0x012139B7. None of their files changes. The unwind row 0x01215000 is in the kit too, because it includes the file of 0x00C3DB80; its text and its code stay the same.

After this kit two landed headers have no user any more: libpk/CEventScript.h and libpk/CConstraintRepeat_00c38470.h. They stay where they are; account A decides about them at the landing.

The kit uses headers of C_PKLISTS_1, C_PKTABLES_2, C_PKLISTS_2, C_PKTABLES_3, C_SOUNDMGR_1, C_PKTABLES_7 and C_EVENT_LISTS_1, which land before it.

Headers that another kit of account C changes too, with the order: libpk/CSoundSystemOwner.h (after C_PKTABLES_7, C_EVENT_LISTS_1; before C_BANK_CLASS_1), libpk/CResourceRegistry.h (after C_PKTABLES_3).'''
FLAGTEXT='''Two rows get the flags /O2 /Oy /W3 /EHsc of the file they stand in (CATALOG_EDITS.tsv; A's yes of 2026-12-26, 01:32 and 01:58 UTC). 0x00C38680 calls 0x00C38470 and 0x00C15A10 calls 0x00C14F90 (at 0x00C15A13); both callees have a frame.'''
CALLERS='''OPEN_CALLERS.tsv names the landed callers outside the kit that bind another name for a function of this kit. All of these names stood there at HEAD.'''
OPEN='''- 0x00C3DB80 creates a `CCoda3DSource`, so VC7.1 writes a scalar deleting destructor of the class into its file, as at HEAD. Slot 0 of the class table names the vector form `??_E`, a weak external with that copy as its default. The landed 0x00C3D910 is the vector form and strong, so the linker takes it, and slot 0 is 0x00C3D910 as in Fable.exe.
- 0x00C09380, the destructor of the sound system, still calls 0x00C088D0 by its old name `CSoundSystem::ReleaseDevice`; it is a row of C_BANK_CLASS_1.
- The lock 0x0143BB14 is `g_lock_0143bb14` in these rows, as in the other landed rows; a better name for all of them together comes in a later kit.'''
SUBJECT='the atmosphere system, its channels and its map registry write whole class tables'
BODY='The atmosphere system of the audio library implements LHA::CAtmosSystem slot for slot, its channels LHA::CChannel, all on shared classes, so VC7.1 writes every slot of their class tables. The interface names come from both PDBs, the names of the library classes are descriptive. 2 rows get the /EHsc flag of the file they stand in. Lands directly after C_EVENT_LISTS_1.'
ITEMS=ITEMS+[open(__import__('os').environ['L']+'/v12/am/tests_table.md').read()]
