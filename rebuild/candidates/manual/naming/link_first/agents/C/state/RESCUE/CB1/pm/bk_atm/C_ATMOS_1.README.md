# C_ATMOS_1: the atmospheres of the sound library are CSoundAtmos and CSoundAtmosChannel, and their system is LHA::CAtmosSystem slot for slot

Account C link-first kit, 119 rows: 82 rows with code of their own and 37 rows that are unwind code of some of them. Two parts of the same class family: part 1, the atmospheres and their channels (88 rows), and part 2, the system that owns them (31 rows). They edit the same two headers, so they come in one kit. Built from account A's hand-over (NE4, agents/A/WIP/NE4/ATMOS_1 and ATMOS_2) and the reader's replay of it, on the landed C_BANK_LISTS_1. Names and class models only: the function of every row keeps its bytes.

# Part 1: the atmospheres and their channels (88 rows)

## What was wrong

One small family of classes stood in other systems: the camera (`CTCCameraPointFixedPoint`), combat (`CCombat`, `CCombatEventSource`, "parry block event"), particles, the headquarters' executioner, the landscape (deleting destructors in `CLandscapeBackgroundPatch`) and a constraint `CConstraintRepeat_00c38470`. The main class was a "script", `CEventScript` on `CScriptRoot`. The same channel class was `UCEvent` in one unit, `CEvent_00c2c7e0` in the next and `CConstraintRepeat_00c38470` in the third.

## The classes

| Was | Is | Table | Basis |
|---|---|---|---|
| CScriptRoot, CVtable_012b463c | LHA::CAtmos | 0x012B463C | type records |
| CConstraintBase_00c38470 | LHA::CChannel | 0x012B53A0 | type records |
| CFlagOverrideBase, CConstraintSlot_00c38470, CVtable_012b2828 | LHA::CMixerConfiguration | 0x012B2828 | type records |
| CEventScript | CSoundAtmos | 0x012B46FC | descriptive |
| CConstraintRepeat_00c38470, UCEvent of the list | CSoundAtmosChannel | 0x012B53B0 | descriptive |
| CEventContainer, CVtable_012b46b8 | CSoundAtmosChannelList, on PKCTRUnkeyedList | 0x012B46B8, base 0x012B4670 | descriptive |
| CEventIndex | CSoundAtmosBankChannelList, on PKCTRMultiKeyedList with the bank as key | 0x012B28D8, base 0x012B2968 | descriptive |

**The interfaces.** The type records of FableWin.pdb and Ego_r.pdb have LHA::CAtmos, LHA::CChannel and LHA::CMixerConfiguration with their virtual functions in order.
- Table 0x012B463C has seven pure slots and a destructor, the shape of LHA::CAtmos: DeleteMe, NewChannel, Play, GetChannelCount, GetChannel, GetMixerConfiguration, AddToMapSystem. The table 0x012B46FC has in these slots functions that do just that, with the same number of argument bytes.
- Table 0x012B53B0 implements LHA::CChannel: DeleteMe, SetGain, GetMixerConfiguration.
- Table 0x012B4630, class CFlagOverride, implements LHA::CMixerConfiguration: SetGainFaderSend, SetPitchFaderSend.

**The implementing classes** are in libpk, which has no PDB and no RTTI, so their names are descriptive (DESCRIPTIVE.tsv). They follow the pattern of the library: CSoundSystem implements LHA::CSystem. The game's own CSoundAtmosLH and CSoundAtmosChannelLH are other classes; the header says so.

**0x00C14AD0 is `PKCDeferredBank::DeleteBankChannels`** (descriptive). It was `CEntryOwner_00c14ad0::ReleaseTarget`. The function looks up, again and again, a channel whose driver group belongs to the bank, and has its atmosphere delete it. Its only caller, 0x00C08940, is in the kit and called it `COptionalHandler_00c08940::Handle`.

## One home change on A's MAY list (851f6d273a)

0x00C2CFE0, the constructor of CSoundAtmosChannelList, is an inline function of libpk/CSoundAtmos.h. Fable.exe has it inline in the constructor 0x00C2CBD0 (member +8) and also out of line. Nothing calls or jumps to the function out of line, and no data word names it. The home 0x00C2CFE0 goes from strong to pick-any (HOME_CHANGE.tsv). HOMEX

# Part 2: the system (31 rows)

## The table 0x012B29F8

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

# Both parts

## Flags

Five rows get `/EHsc` (CATALOG_EDITS.tsv: old value none, new `/O2 /Oy /W3 /EHsc`): 0x00C147B0, 0x00C2C6B0, 0x00C2C6E0, 0x00C2C710 and 0x00C38680. They are deleting destructors that call the destructor in Fable.exe; without the flag VC7.1 writes it out. The builder reads flags from the committed catalog, so the five catalog lines stood in one local commit during the build. That commit is dropped and was never pushed; pre-check and gate ran on plain FullDecomp-C.

**Destructors.** All are written out. ~CFlagOverride 0x00C147D0 was landed as an implicit one and stays so.

SELX

## Headers

- libpk/CSoundAtmos.h: no row, test or header of the repository included it before this kit. So its text changes without a switch: the channel class stands before the lists, and the three lists stand on PKCTRUnkeyedList or PKCTRMultiKeyedList with their real container in place of raw bytes. PKCDeferredBank gets all its overrides, its constructor and its destructor, declared, and the header gets the parts of CResourceRegistry and CInstanceRegistry that the rows of part 2 use.
- libpk/PKCTRKeyedList.h: `FABLE_RETAIL_PKCTRUNKEYEDLIST` (off by default) adds PKCTRUnkeyedList, the class between PKCTRList and a list whose items have no key.
- libpk/LHA_CChannel.h: `FABLE_RETAIL_LHA_CCHANNEL_MIXER` (off by default) gives slot 2 the result type of the type records, LHA::CMixerConfiguration*. A's draft changed the line for all.
- libpk/CSoundSystemOwner.h: a guard round its declaration of the class that libpk/CSoundAtmos.h describes. It acts only where both are included. Its own view of PKCDeferredBank is gone, 0x00C08B80 uses the shared class; and the declaration ReleaseDevice became DeleteAtmosSystem. All rows that call it are in the kit.

**Without users after this kit:** libpk/CEventScript.h and libpk/CConstraintRepeat_00c38470.h. Six rows (0x00C2CBD0, 0x00C2CDC0, 0x00C38400, 0x00C38410, 0x00C38570, 0x00C38600) and five tests included them, and nine more rows and five tests named them in a comment. All of these are in the kit. The two files stay as they are.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Class tables.** TABLES
- **Copies.** COPIES One used copy differs, in 0x00C09380: the row has its own small model of CSoundSystem with one virtual function, so its object holds a class table and a deleting destructor of that model. That is so today; the kit changes only a call name in the row. It is open work: C_SYSTEM_INIT_1 gives the row the shared class.
- **Copies outside the kit (step 6b).** OUTSIDE
- **Tests.** Part 1: 59 of the 60 rows have tests that run their own code, with one array container and stand-ins that write down what they were asked; before, most only printed their line or tested a model. The test of 0x00C08940 is unchanged. The 28 unwind rows run the test of their parent. A's agent tried 111 wrong bodies on them, and none passed (agents/A/WIP/NE4/ATMOS_1/mutants.log; not repeated here). Part 2: the 20 rows that changed their class run their own code; before, they tested a copy of the model or only printed their line. The test of 0x00C08B80 got the 0xA4-byte stand-in that stood in libpk/CSoundSystemOwner.h: its own constructor writes down the three parameters. The nine unwind rows run the test of their parent; the agent's 60 wrong bodies for part 2 were caught too (ATMOS_2/mutants.log). TESTX
- **Including rows (--headers).** INCL
- **Local models.** LOCALS

**Names closed.** EXPECTED_MOVES.tsv: MOVES. No name of A's wait list.

**LEFT.tsv.** LEFTX

## Open work

- Ten slots of the tables name list functions that have no name of their class yet: 0x00C15270, 0x00C2CFC0, 0x00C15200, 0x00C151C0, 0x00C151A0, 0x00C151B0, 0x00C2CE30, 0x00C2CE50, 0x00C2CE60, 0x00C2CF10. They come with C_EVENT_LISTS_1.
- 0x00C383D0, 0x00C2C7B0 and 0x00C38510 use CAmbientDef, CAmbientBankLayer and PKCFlagPatch, which are CSoundAtmosChannel, CSoundAtmos and CFlagOverride.
- The rows call two parts of the system by stand-ins, as before: CResourceRegistry (0x00C2A490, 0x00C2A7F0, 0x00C2A840, 0x00C2A8C0) and CInstanceRegistry (0x00C2BB10, 0x00C2BCF0, 0x00C2BD40, 0x00C2BD90).
- `CVtable_012b1c90` in libpk/PKCTRList.h is PKCTRVisitor by the reading of R1; that is a kit of its own.
- PKCDeferredBank keeps its name (owner, 2026-11-01), though it is an atmosphere system and no bank: the atmospheres and all their channels are its two lists (+0x10, +0x40).
- The constructor 0x00C14E40, the destructor 0x00C14F90 and slot 17 0x00C15A10: they build and destroy the two registries, whose constructors and destructors (0x00C2A8C0, 0x00C2A9B0, 0x00C2BD90, 0x00C2BE10) store six more list tables inline.
- The rows of the registry members 0x00C2A320, 0x00C2A5C0, 0x00C2A640, 0x00C2A6D0, 0x00C2BAF0 and 0x00C2BC10 keep their own models; their names are right.
- 0x00C14A80 (ApplyTo) uses the view in libpk/CAmbientEvent.h.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the atmospheres of the sound library and their system stand on LHA's interfaces
- Body: 82 functions and 37 unwind rows. The atmospheres stood in camera, combat, particle and landscape classes; five functions of the system called others under names that no row has. The type records of FableWin and Ego_r give the interfaces and the names of their slots; the implementing classes are descriptive. Five deleting destructors get /EHsc. Every own function still equals Fable.exe. Lands after C_BANK_LISTS_1.
