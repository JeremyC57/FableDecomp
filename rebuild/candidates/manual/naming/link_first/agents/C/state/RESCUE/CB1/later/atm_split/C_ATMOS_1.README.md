# C_ATMOS_1: the atmospheres of the sound library are CSoundAtmos and CSoundAtmosChannel, on the interfaces of LHA

Account C link-first kit, 88 rows: 60 rows with code of their own and 28 rows that are unwind code of some of them. Built from account A's hand-over (NE4, agents/A/WIP/NE4/ATMOS_1) and the reader's replay of it, on the landed C_BANK_LISTS_1. Names and class models only: the function of every row keeps its bytes.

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

SELX

## Flags

Five rows get `/EHsc` (CATALOG_EDITS.tsv: old value none, new `/O2 /Oy /W3 /EHsc`): 0x00C147B0, 0x00C2C6B0, 0x00C2C6E0, 0x00C2C710 and 0x00C38680. They are deleting destructors that call the destructor in Fable.exe; without the flag VC7.1 writes it out. The builder reads flags from the committed catalog, so the five catalog lines stood in one local commit during the build. That commit is dropped and was never pushed; pre-check and gate ran on plain FullDecomp-C.

**Destructors.** All are written out. ~CFlagOverride 0x00C147D0 was landed as an implicit one and stays so.

## Headers

- libpk/CSoundAtmos.h: no row, test or header of the repository included it before this kit. So its text changes without a switch: the channel class stands before the lists, and the three lists stand on PKCTRUnkeyedList or PKCTRMultiKeyedList with their real container in place of raw bytes.
- libpk/PKCTRKeyedList.h: `FABLE_RETAIL_PKCTRUNKEYEDLIST` (off by default) adds PKCTRUnkeyedList, the class between PKCTRList and a list whose items have no key.
- libpk/LHA_CChannel.h: `FABLE_RETAIL_LHA_CCHANNEL_MIXER` (off by default) gives slot 2 the result type of the type records, LHA::CMixerConfiguration*. A's draft changed the line for all.
- libpk/CSoundSystemOwner.h: a guard round its declaration of the class that libpk/CSoundAtmos.h describes. It acts only where both are included.

**Without users after this kit:** libpk/CEventScript.h and libpk/CConstraintRepeat_00c38470.h. Six rows (0x00C2CBD0, 0x00C2CDC0, 0x00C38400, 0x00C38410, 0x00C38570, 0x00C38600) and five tests included them, and nine more rows and five tests named them in a comment. All of these are in the kit. The two files stay as they are.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Class tables.** TABLES
- **Copies.** usedcopies.py finds no used copy in the objects that differs from its home.
- **Copies outside the kit (step 6b).** OUTSIDE
- **Tests.** 59 of the 60 rows have tests that run their own code, with one array container and stand-ins that write down what they were asked; before, most only printed their line or tested a model. The test of 0x00C08940 is unchanged. The 28 unwind rows run the test of their parent. A's agent tried 111 wrong bodies on them, and none passed (agents/A/WIP/NE4/ATMOS_1/mutants.log; not repeated here). TESTX
- **Including rows (--headers).** INCL
- **Local models.** LOCALS

**Names closed.** EXPECTED_MOVES.tsv: MOVES. No name of A's wait list.

**LEFT.tsv.** LEFTX

## Open work

- Ten slots of the tables name list functions that have no name of their class yet: 0x00C15270, 0x00C2CFC0, 0x00C15200, 0x00C151C0, 0x00C151A0, 0x00C151B0, 0x00C2CE30, 0x00C2CE50, 0x00C2CE60, 0x00C2CF10. They come with C_EVENT_LISTS_1.
- 0x00C383D0, 0x00C2C7B0 and 0x00C38510 use CAmbientDef, CAmbientBankLayer and PKCFlagPatch, which are CSoundAtmosChannel, CSoundAtmos and CFlagOverride.
- The rows call two parts of the system by stand-ins, as before: CResourceRegistry (0x00C2A490, 0x00C2A7F0, 0x00C2A840, 0x00C2A8C0) and CInstanceRegistry (0x00C2BB10, 0x00C2BCF0, 0x00C2BD40, 0x00C2BD90).
- `CVtable_012b1c90` in libpk/PKCTRList.h is PKCTRVisitor by the reading of R1; that is a kit of its own.
- PKCDeferredBank keeps its name (owner, 2026-11-01). It implements LHA::CAtmosSystem, not a bank: its table 0x012B29F8 has the slots of that interface, and the atmospheres and all their channels are its two lists (+0x10, +0x40).

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the atmospheres of the sound library are CSoundAtmos and CSoundAtmosChannel on LHA's interfaces
- Body: 60 functions and 28 unwind rows stood in camera, combat, particle and landscape classes. The type records of FableWin and Ego_r give the interfaces and the names of their slots; the implementing classes are descriptive. Five deleting destructors get /EHsc. Every own function still equals Fable.exe. Lands after C_BANK_LISTS_1.
