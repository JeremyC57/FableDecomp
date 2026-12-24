# C_ATMOS_2: the class table 0x012B29F8 is LHA::CAtmosSystem, slot for slot, and its functions stand in one shared class

Account C link-first kit, 31 rows: 22 rows with code of their own and 9 rows that are unwind code of some of them. Built from account A's hand-over (NE4, agents/A/WIP/NE4/ATMOS_2) and the reader's replay of it, on the landed C_EVENT_LISTS_1. Names and class models only: the function of every row keeps its bytes. No home change and no flag change.

## The table

0x012B29F8 has 18 slots, like LHA::CAtmosSystem in the type records of FableWin.pdb (70afa) and Ego_r.pdb (62bce).

| slot | function | before | member of LHA::CAtmosSystem, the name now |
|---|---|---|---|
| 0 | 0x00C14B20 | the same | UpdateMaps |
| 1 | 0x00C14B50 | SetOptionCC | MuteMaps |
| 2 | 0x00C14BC0 | SetOptionCD | FreezeMaps |
| 3 | 0x00C14930 | the same | SetMapSFXRangeOverrides |
| 4 | 0x00C148C0 | `CPersistContext_00c148c0`, Transfer | SetMapHandleGain |
| 5 | 0x00C14970 | the same | IsMapHandleActive |
| 6 | 0x00C149E0 | the same | RemoveMapHandle |
| 7 | 0x00C14820 | the same | SetMapBlendTime |
| 8 | 0x00C14860 | the same | SetSFXDampingDistance |
| 9 | 0x00C14890 | the same | SetSFXDampingWeight |
| 10 | 0x00C14C30 | a stand-in of `T` with the address | DeleteMe |
| 11 | 0x00C147F0 | a stand-in of `T` with the address | GetGeneralMixerConfiguration |
| 12 | 0x00C14800 | a stand-in of `T` with the address | GetAmbientMixerConfiguration |
| 13 | 0x00C14810 | a stand-in of `T` with the address | GetSFXMixerConfiguration |
| 14 | 0x00C14C40 | Clone of a combat action | NewAtmos |
| 15 | 0x00C14CA0 | the same | GetAtmosCount |
| 16 | 0x00C14D00 | the same | GetAtmos |
| 17 | 0x00C15A10 | not in this kit | the deleting destructor |

The member names come from the interface (basis one-source, as the nine landed ones have it). The class name PKCDeferredBank stays, by the owner's decision of 2026-11-01.

## Calls that named something else

- 0x00C148C0, 0x00C14970 and 0x00C149E0 called 0x00C2A300, 0x00C2A320 and 0x00C2A6D0 through three classes `CTarget_<address>`. They are members of CResourceRegistry: SetEntryValue, HasEntry, ReleaseByKey, the names of their rows.
- 0x00C088D0 had three names: `Sub::Run_00c088d0` in 0x00C14C30, `CSoundSystem::ReleaseDevice` in the destructor 0x00C09380, and a class of the input manager in its own row. It is one function: under the lock it deletes the object at +0x64 of the sound system, which LHA::CSystem::GetAtmosSystem returns, and clears the pointer. Its name now is CSoundSystem::DeleteAtmosSystem, descriptive.
- 0x00C14C40 called the constructor 0x00C2CBD0 as the copy constructor of a combat action.
- The lock 0x0143BB14 had three names in these rows; they use g_lock_0143bb14 now, which 128 landed rows have. A better name for all of them together comes in a later kit.

**One parameter type corrected.** 0x00C2A300 was SetEntryValue(unsigned long, long). Its only caller passes the float of LHA::CAtmosSystem::SetMapHandleGain(uint, float) on, so the second parameter is a float.

**The constructor's parameters** (0x00C14E40, declared here, its row is not in this kit). Its only caller 0x00C08B80 passes three values: `this` of the sound system, which the constructor stores at +0x04; its own parameter `const LHA::CInitialiseAtmosOptions&`, whose first word goes to +0xD0 of the map system; and an int member of the sound system, which goes to +0x74.

## Headers

- libpk/CSoundAtmos.h: PKCDeferredBank gets all its overrides, its constructor and its destructor, declared, and the header gets the parts of CResourceRegistry and CInstanceRegistry that these rows use. The rows that include the header are named under "Including rows".
- libpk/CSoundSystemOwner.h: its own view of PKCDeferredBank is gone, 0x00C08B80 uses the shared class; and the declaration ReleaseDevice became DeleteAtmosSystem. All rows that call it are in the kit.

SELX

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 22 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Class tables.** TABLES
- **Copies.** One used copy differs, in 0x00C09380: the row has its own small model of CSoundSystem with one virtual function, so its object holds a class table and a deleting destructor of that model. That is so today; the kit changes only a call name in the row. C_SYSTEM_INIT_1, two kits later, gives the row the shared class.
- **Copies outside the kit (step 6b).** OUTSIDE
- **Tests.** The 20 rows that changed their class run their own code; before, they tested a copy of the model or only printed their line. The test of 0x00C08B80 got the 0xA4-byte stand-in that stood in libpk/CSoundSystemOwner.h: its own constructor writes down the three parameters. The 9 unwind rows run the test of their parent. A's agent tried 60 wrong bodies, and none passed (agents/A/WIP/NE4/ATMOS_2/mutants.log; not repeated here). TESTX
- **Including rows (--headers).** INCL
- **Local models.** LOCALS

**Names closed.** EXPECTED_MOVES.tsv: MOVES. No name of A's wait list.

**LEFT.tsv.** LEFTX

## Open work

- The constructor 0x00C14E40, the destructor 0x00C14F90 and slot 17 0x00C15A10: they build and destroy the two registries, whose constructors and destructors (0x00C2A8C0, 0x00C2A9B0, 0x00C2BD90, 0x00C2BE10) store six more list tables inline.
- The rows of the registry members 0x00C2A320, 0x00C2A5C0, 0x00C2A640, 0x00C2A6D0, 0x00C2BAF0 and 0x00C2BC10 keep their own models; their names are right.
- 0x00C14A80 (ApplyTo) uses the view in libpk/CAmbientEvent.h.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the atmosphere system's class table is LHA::CAtmosSystem slot for slot
- Body: 22 functions and 9 unwind rows. The type records of FableWin and Ego_r give the names of the 18 slots; five functions called others under names that no row has. Every own function still equals Fable.exe. Lands after C_EVENT_LISTS_1.
