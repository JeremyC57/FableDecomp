# NE3_ATMOS_2: the class table 0x012B29F8 is LHA::CAtmosSystem, slot for slot, and its functions stand in one shared class

Built at BASE with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`). Names and class models only; no function byte changes and no behaviour change is known. (no home change in this kit.)

**The table.** 0x012B29F8 has 18 slots, like LHA::CAtmosSystem in the type records of FableWin.pdb (70afa) and Ego_r.pdb (62bce). Every slot, with its name before and now:

| slot | function | self at HEAD | member of LHA::CAtmosSystem, the name now |
|---|---|---|---|
| 0 | 0x00C14B20 | the same | UpdateMaps |
| 1 | 0x00C14B50 | `?SetOptionCC@PKCDeferredBank@@UAEX_N@Z` | MuteMaps |
| 2 | 0x00C14BC0 | `?SetOptionCD@PKCDeferredBank@@UAEX_N@Z` | FreezeMaps |
| 3 | 0x00C14930 | the same | SetMapSFXRangeOverrides |
| 4 | 0x00C148C0 | `?Transfer@CPersistContext_00c148c0@@QAEXPAX0@Z` | SetMapHandleGain |
| 5 | 0x00C14970 | the same | IsMapHandleActive |
| 6 | 0x00C149E0 | the same | RemoveMapHandle |
| 7 | 0x00C14820 | the same | SetMapBlendTime |
| 8 | 0x00C14860 | the same | SetSFXDampingDistance |
| 9 | 0x00C14890 | the same | SetSFXDampingWeight |
| 10 | 0x00C14C30 | `?ForwardToMember_00c14c30@T@@QAEXXZ` | DeleteMe |
| 11 | 0x00C147F0 | `?GetMemberAddress_00c147f0@T@@QAEPAUSub@@XZ` | GetGeneralMixerConfiguration |
| 12 | 0x00C14800 | `?GetMemberAddress_00c14800@T@@QAEPAUSub@@XZ` | GetAmbientMixerConfiguration |
| 13 | 0x00C14810 | `?GetMemberAddress_00c14810@T@@QAEPAUSub@@XZ` | GetSFXMixerConfiguration |
| 14 | 0x00C14C40 | `?Clone@CCombatActionBase@N_00c2cbd0@@QAEPAU12@XZ` | NewAtmos |
| 15 | 0x00C14CA0 | the same | GetAtmosCount |
| 16 | 0x00C14D00 | the same | GetAtmos |
| 17 | 0x00C15A10 | not in this kit | the deleting destructor |

**Calls that named something else.** Six functions called a function under a name that no row defines, or that another row's class has. They use the row's name now:
- 0x00C148C0 called 0x00C2A300 as `CTarget_00c148c0::Transfer`, 0x00C14970 called 0x00C2A320 as `CTarget_00c14970::Has`, 0x00C149E0 called 0x00C2A6D0 as `CTarget_00c149e0::Add`. They are members of CResourceRegistry: SetEntryValue, HasEntry, ReleaseByKey.
- 0x00C14C30 called 0x00C088D0 as `Sub::Run_00c088d0`, the destructor of the sound system 0x00C09380 called it as `CSoundSystem::ReleaseDevice`, and its own row was `CInputManagerDX_00c088d0::ReleaseDevice`. It is one function: under the lock it deletes the object at +0x64 of the sound system, which LHA::CSystem::GetAtmosSystem returns, and clears the pointer. Name now: CSoundSystem::DeleteAtmosSystem, descriptive.
- 0x00C14C40 called the constructor 0x00C2CBD0 as the copy constructor of a combat action.
- The lock 0x0143BB14 had three names in these rows (g_lock_0143bb14, g_settingsLock, g_AtmosProfileSection_0143bb14); they use the first one now.

**One parameter type corrected.** 0x00C2A300 was SetEntryValue(unsigned long, long). Its only caller passes the float of LHA::CAtmosSystem::SetMapHandleGain(uint, float) on, so the second parameter is a float. The other registry members keep their landed types: they agree with their callers, or the conversion is the language's own (unsigned int to unsigned long, a pointer to void*).

**The class.** libpk/CSoundAtmos.h has PKCDeferredBank with all its overrides, its constructor and its destructor declared, and the parts of CResourceRegistry and CInstanceRegistry that these rows use. The view of PKCDeferredBank in libpk/CSoundSystemOwner.h is gone; 0x00C08B80 (EnableAtmosSystem) uses the shared class and needs no reinterpret_cast any more.

**The constructor's parameters** (0x00C14E40, declared here, its row is not in this kit). Its only caller 0x00C08B80 passes three values:
- CSoundSystem*: `this` of 0x00C08B80, slot 2 of CSoundSystem's table 0x012B1E24. The constructor stores it at +0x04 (0x00C14E62), and DeleteMe calls a member of the sound system on it.
- const LHA::CInitialiseAtmosOptions&: the parameter of 0x00C08B80 itself, passed on unchanged; LHA::CSystem::EnableAtmosSystem(const LHA::CInitialiseAtmosOptions&) in both PDBs' type records. The constructor reads its first word (0x00C14F1D) and hands it to 0x00C2A8C0, which stores it at +0xD0; 0x00C08B80 stores GameMap, an LHA::CGameMap*, in the same place when the system already exists.
- int: the member of the sound system that its constructor fills from the setup; 0x00C14E40 stores it at +0x74 as the upper of the two words (0, limit).

**Names.** The member names come from the interface (basis one-source, as the nine landed ones have it). The class name PKCDeferredBank stays, by an owner decision of 2026-11-01; the finding that it implements LHA::CAtmosSystem is with the coordinator.

**Tests.** The 20 rows that changed their class run their own code now; before, all tested a copy of the model or only printed PASS. 60 wrong bodies were tried and none passes (logs/mutants.log). The nine unwind funclets run their parent's test.

**Left open.** The constructor 0x00C14E40, the destructor 0x00C14F90 and slot 17 0x00C15A10: they build and destroy the two registries, whose constructors and destructors (0x00C2A8C0, 0x00C2A9B0, 0x00C2BD90, 0x00C2BE10) store six more list tables inline. The rows of the registry members 0x00C2A320, 0x00C2A5C0, 0x00C2A640, 0x00C2A6D0, 0x00C2BAF0 and 0x00C2BC10 keep their own models; their names are right. 0x00C14A80 (ApplyTo) uses the view in libpk/CAmbientEvent.h.

**Tracker.** MOVES

## Landing
- Queue subject: `land: the atmosphere system's class table is LHA::CAtmosSystem slot for slot, 22 rows (NE3_ATMOS_2)`
- Body: `Its functions stand in one shared class; six of them called other functions under names that no row defines. No byte changes.`
