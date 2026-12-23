# NE3_ATMOS_1: the atmospheres of the sound library are CSoundAtmos and CSoundAtmosChannel, on the interfaces of LHA

Built at BASE with `respell_batch.py prep / build --headers` (hand row edits: `logs/edits.patch`). Names and class models only; no function byte changes and no behaviour change is known.

**For the coordinator to decide: one home change** (HOME_CHANGE.tsv, from strong to pick-any): 0x00C2CFE0, ??0CSoundAtmosChannelList. It is an inline function of the shared header libpk/CSoundAtmos.h: retail has it inline in the constructor 0x00C2CBD0 (member +8) and also out of line, and nothing calls, jumps to or names the copy out of line. The pre-check refuses this line until home_change.py names it; that is the only refusal expected.

**What was wrong.** 88 functions of one small family stood in other systems: the camera (CTCCameraPointFixedPoint), combat (CCombat, CCombatEventSource, "parry block event"), particles, the headquarters' executioner, the landscape (deleting destructors in CLandscapeBackgroundPatch), and a constraint called CConstraintRepeat_00c38470; the main class was a "script", CEventScript on CScriptRoot. The same channel class was called UCEvent in one unit, CEvent_00c2c7e0 in the next and CConstraintRepeat_00c38470 in the third.

**Proof.** The type records of FableWin.pdb and Ego_r.pdb have the interfaces LHA::CAtmos, LHA::CChannel and LHA::CMixerConfiguration with their virtual functions in order.
- Table 0x012B463C has seven pure slots and a destructor, the shape of LHA::CAtmos: DeleteMe, NewChannel, Play, GetChannelCount, GetChannel, GetMixerConfiguration, AddToMapSystem. The implementing table 0x012B46FC has in these slots functions that do just that, with the same number of argument bytes.
- Table 0x012B53A0 is LHA::CChannel (landed): DeleteMe, SetGain, GetMixerConfiguration. Its implementation is table 0x012B53B0.
- Table 0x012B2828 is LHA::CMixerConfiguration: SetGainFaderSend, SetPitchFaderSend. Its implementation is CFlagOverride, table 0x012B4630.

| was | is | table |
|---|---|---|
| CEventScript | CSoundAtmos (descriptive) | 0x012B46FC |
| CScriptRoot, CVtable_012b463c | LHA::CAtmos (type records) | 0x012B463C |
| CConstraintRepeat_00c38470, UCEvent of the list | CSoundAtmosChannel (descriptive) | 0x012B53B0 |
| CConstraintBase_00c38470 | LHA::CChannel (type records) | 0x012B53A0 |
| CFlagOverrideBase, CConstraintSlot_00c38470, CVtable_012b2828 | LHA::CMixerConfiguration (type records) | 0x012B2828 |
| CEventContainer, CVtable_012b46b8 | CSoundAtmosChannelList (descriptive), on PKCTRUnkeyedList<CSoundAtmosChannel> | 0x012B46B8, base 0x012B4670 |
| CEventIndex | CSoundAtmosBankChannelList (descriptive), on PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank> | 0x012B28D8, base 0x012B2968 |

libpk has no PDB or RTTI, so the implementing classes are descriptive (DESCRIPTIVE.tsv). They follow the library's pattern: CSoundSystem implements LHA::CSystem. The game's own CSoundAtmosLH and CSoundAtmosChannelLH are other classes; the header says so.

**0x00C14AD0 is PKCDeferredBank::DeleteBankChannels.** Before, it was `?ReleaseTarget@CEntryOwner_00c14ad0@@QAEXPAX@Z`, and its only caller, 0x00C08940, called it as `COptionalHandler_00c08940::Handle`. The function looks up, again and again, a channel whose driver group belongs to the bank and has its atmosphere delete it. The caller is in the kit and calls it by the new name.

**PKCDeferredBank keeps its name.** That name rests on a decision of the owner of 2026-11-01. A finding for the owner: this class implements LHA::CAtmosSystem, not a bank; its table 0x012B29F8 has the slots of that interface, and the atmospheres and all their channels are its two lists (+0x10, +0x40).

**Headers.** engine/LHA_CAtmos.h and libpk/CSoundAtmos.h are on origin already; this kit gives them their users. libpk/PKCTRKeyedList.h gets PKCTRUnkeyedList<T> (opt-in FABLE_RETAIL_PKCTRUNKEYEDLIST), the class between PKCTRList<T> and a list whose items have no key. The three lists of libpk/CSoundAtmos.h now stand on it or on PKCTRMultiKeyedList (kit NE3_BANK_LISTS_1). So 0x00C2CD90, 0x00C2CDC0 and 0x00C15540 are members of these classes: 0x00C2CDC0 and 0x00C15540 stand in slot 16 of both tables of their list, and 0x00C2CD90 is called by 0x00C2CFC0, the deleting destructor in the table 0x012B4670. ~PKCTRList<CSoundAtmosChannel> is 0x00C15150, called by the deleting destructor 0x00C15270 in the table 0x012B2848. In libpk/CSoundAtmos.h and libpk/LHA_CChannel.h slot 2 of the channel now returns LHA::CMixerConfiguration*, as the type records say. libpk/CSoundSystemOwner.h gets a guard round its own small view of PKCDeferredBank. libpk/CEventScript.h and libpk/CConstraintRepeat_00c38470.h are deleted: no file includes them any more.

**Destructors.** All are written out. ~CFlagOverride 0x00C147D0 was landed as an implicit one and stays so.

**Tables as emitted.** Every entry of the class tables that the units emit was compared with Fable.exe (13 tables, all copies equal). Ten entries name list functions that have no name of their class yet (0x00C15270, 0x00C2CFC0, 0x00C15200, 0x00C151C0, 0x00C151A0, 0x00C151B0, 0x00C2CE30, 0x00C2CE50, 0x00C2CE60, 0x00C2CF10); they did before too. They come with the next kit, NE3_EVENT_LISTS_1.

**Tests.** 59 rows run their own code now, with one array container and stand-ins that write down what they were asked; before, most only printed PASS or tested a model. 111 wrong bodies were tried and none passes (logs/mutants.log). The 28 unwind funclets run their parent's test. The test of 0x00C08940 is unchanged.

**Left open.** 0x00C383D0 and 0x00C2C7B0 (their classes CAmbientDef and CAmbientBankLayer are CSoundAtmosChannel and CSoundAtmos, PKCFlagPatch is CFlagOverride) and 0x00C38510. The two parts of the system that hear of every new and deleted channel: CResourceRegistry (the map system: 0x00C2A490, 0x00C2A7F0, 0x00C2A840, 0x00C2A8C0) and CInstanceRegistry (0x00C2BB10, 0x00C2BCF0, 0x00C2BD40, 0x00C2BD90) keep their landed names, and the rows here call them by their stand-ins as before.

**Tracker.** MOVES

## Landing
- Queue subject: `land: the atmospheres of the sound library are CSoundAtmos and CSoundAtmosChannel on LHA's interfaces, 60 rows and 28 funclets (NE3_ATMOS_1)`
- Body: `These functions stood in camera, combat, particle and landscape classes. The type records of FableWin and Ego_r give the interfaces and the slot names; no byte changes.`
