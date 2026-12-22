# NE3_SOUND_PARAMS_1: the sound library's play parameters, driver groups and ambient scheduling take their names

40 rows, 46 tracker moves: 1 agree_unverified -> agree_descriptive, 1 generated_linkonly -> agree_descriptive, 34 split_unknown -> agree_descriptive, 2 agree_unverified -> agree_std, 4 standin -> agree_std, 3 split_unknown -> agree_unverified, 1 split_unknown -> standin (27 descriptive lines, 0 placement lines).

**Problem.** The getters and setters of the play-parameter record were landed under names of unrelated classes (CChickenSign, CGraphicFrameData, CGenericVertex, CTCPhysicsStandard) while callers bind up to four names for one of them (0x00C1BA70: GetMaxDist, GetMaximum, GetLoopEnd, GetDamage). The same holds for the driver group of a sound bank (CBlendOwner, CSeaQuadElement, CEngineScreenEffectOutlineGlow) and for two scheduling functions that both defined CInitialiser::ResolveMovementBandType.

**Names.** Account B's research sheet SOUNDPARAMS_GET, Codex units of pass 32 and research of this lane, checked again for each row.
- **CSoundPlayParameters** (libpk/CSoundPlayParameters.h, landed): the 20-byte record that PKCCustomDrivers::Add16BitDriver 0x00C16310 fills from LHA::CResourceOptions; FableWin.pdb and Ego_r.pdb have the field names of that class. Each getter reads the field that the setter of the same name writes.
- **CDriverGroup** (new libpk/CDriverGroup.h): CBankProcessor::AddDriverToGroup 0x00C2E5A0 (string "Could not find driver number ") finds the bank's group by number or creates it, and calls AddDriver. The names CDriverGroup, AddDriver, CreateGroup and FindGroup are landed; RemoveDriver, RemoveAllDrivers, DeleteGroup and DeleteAllGroups follow them.
- **CScriptHost** for the bank in FindGroup and AddDriverToGroup: the landed class of the class table 0x012B25A8, which CreateGroup already has.
- **CAmbientEvent::Reschedule**, **CAmbientTrigger::Schedule**, GetHandleTable: the names that the landed callers bind. GetContext is the twin of CPKVoiceHandle::GetContext 0x00C61CE0.
- **StartEvent** 0x00C12940: its first parameter is the sample, which it hands to CSoundEvent::Initialise 0x00C21C20; that landed name has CSample*. The library has a second StartEvent, the driver overload 0x00C12CD0, which calls this one with the sample at driver +4.
- The pointer-array functions that the group calls (0x00C1E600, 0x00C1E640, 0x00C1E900) keep their landed element type CBlendEntry; the array of 0x00C34C80 shares them.
- Two names stay split after this kit: 0x00C62440, until NE3_AMBIENT_1 respells its caller 0x00C62500, and 0x00C0EB40, whose caller 0x00C0ECE0 is in GEN5's kit GEN_CTR_1.


**Edit.** New headers libpk/CDriverGroup.h, libpk/CAmbientSchedule.h and libpk/CAmbientSource.h. Opt-ins, all off by default: FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS in libpk/CScriptHost.h and libpk/CBankProcessor.h (agreed with GEN5; the list class there is a view named CDriverGroupList, because GEN5's keyed-list kit brings CGroupRegistry), FABLE_RETAIL_AMBIENT_TRIGGER_SCHEDULE in libpk/CAmbientTrigger.h, FABLE_RETAIL_AMBIENT_EVENT_RESCHEDULE in libpk/CAmbientEvent.h. 0x00C1BC90 holds the bodies of the six setters 0x00C1BBC0 to 0x00C1BC10 and these rows include it (Option S): retail's Initialise calls them without reloading ecx, which VC7.1 does only when it has compiled their bodies in the same unit. This text comes from account B's drafts. The deleting destructor 0x00C0EF10 comes from the source of 0x00C0EB20, whose `delete` emits it; no scaffolding is needed.

**Funclets of edited parents.** 12 EH unwind funclet rows only include the source of a row that this kit edits: 0x01211046 (0x00C0E8E0), 0x012115F0 (0x00C119D0), 0x012115F8 (0x00C119D0), 0x0121176F (0x00C12940), 0x01211781 (0x00C12CD0), 0x01212148 (0x00C199A0), 0x01212640 (0x00C1E6D0), 0x0121264B (0x00C1E6D0), 0x01212660 (0x00C1E850), 0x0121266B (0x00C1E850), 0x01213952 (0x00C2C7E0), 0x0121395A (0x00C2C7E0). They are in INCL.tsv and THIN.tsv: the own function equals HEAD's and the whole object equals the parent's new object.

**Class tables.** Read with the vtgate2.py / vtbetter.py of 8d2fcbe635 beforehand (vtb.py: the tree with this kit's class-table bindings): no object of the kit defines a class table.

**Tests.** One test is replaced, 00c1bb80: HEAD's version linked the row's object under its old name. The new one (from the Codex unit) keeps its checks.

| test | checks at HEAD | new checks |
|---|---|---|
| 00c1bb80 | the word at +0x10 takes the encoded value (two values); the argument reaches the encoder | the same through the class for 65,536 values, one encoder call each, every other byte of the record unchanged |

The other tests are unchanged. All pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00C0E8E0 | caller | `?CreateGroup@CScriptHost@@QAEPAUCDriverGroup@@K@Z` | its name stays; the row takes the shared classes |
| 0x00C0E950 | descriptive | `?FindGroup@CScriptHost@@QAEPAUCDriverGroup@@K@Z` | looks the group up in the list at +0x74 of the bank; class CScriptHost is the landed class of the bank (class table 0x012B25A8), as in its neighbour CreateGroup 0x00C0E8E0 |
| 0x00C0EB20 | descriptive | `?DeleteGroup@CScriptHost@@QAEXPAUCDriverGroup@@@Z` | deletes one CDriverGroup (destructor 0x00C1E850); called by 0x00C0EB40 for each entry of the group list at bank +0x74 |
| 0x00C0EB40 | descriptive | `?DeleteAllGroups@CScriptHost@@QAEXXZ` | empties the group list at bank +0x74 (class table 0x012B23F0) through DeleteGroup 0x00C0EB20; called by the bank's destructor |
| 0x00C0EF10 | descriptive | `??_GCDriverGroup@@QAEPAXI@Z` | compiler-generated: calls the destructor 0x00C1E850, then operator delete; the copy that `delete` in 0x00C0EB20 emits |
| 0x00C119D0 | caller | `?FindEvent@CSoundEventManager@@UAEHIPAVCDriver@LHA@@@Z` | calls GetGroup 0x00C1BAC0 by its name; its own name stays |
| 0x00C12940 | descriptive | `?StartEvent@CSoundEventManager@@QAEPAUCSoundEvent@@PAUCSample@@PBUCSoundPlayParameters@@JPAUCDriver@@PBUCPKVoiceParams@@PAJ@Z` | takes the sample (first parameter CSample*, which it hands to CSoundEvent::Initialise 0x00C21C20 in that type); called by the driver overload 0x00C12CD0 with the sample at driver +4 |
| 0x00C12CD0 | caller | `?StartEvent@CSoundEventManager@@QAEPAUCSoundEvent@@PAUCDriver@@JPBUCPKVoiceParams@@PAJ@Z` | passes the sample as CSample* to 0x00C12940; its own name stays |
| 0x00C199A0 | caller | `?GetMaxDamageInAnimation@CAnimationTable_00c199a0@@QAEMPAX@Z` | calls GetMaxDist 0x00C1BA70 by its name, nothing else changes (agreed with account B, whose claim the row was) |
| 0x00C1B9C0 | descriptive | `?GetGain@CSoundPlayParameters@@QBEMXZ` | the 20-byte play-parameter record that 0x00C16310 fills from LHA::CResourceOptions (FableWin.pdb, Ego_r.pdb field names); reads byte +0x00 / 127, written by SetGain 0x00C1BB20; the landed 0x00C20580 spells it so |
| 0x00C1B9E0 | descriptive | `?GetPitch@CSoundPlayParameters@@QBEMXZ` | the 20-byte play-parameter record that 0x00C16310 fills from LHA::CResourceOptions (FableWin.pdb, Ego_r.pdb field names); reads word +0x08 / 100, written by SetPitch 0x00C1BB40; the landed 0x00C20580 spells it so |
| 0x00C1BA00 | descriptive | `?GetPitchVar@CSoundPlayParameters@@QBEMXZ` | the 20-byte play-parameter record that 0x00C16310 fills from LHA::CResourceOptions (FableWin.pdb, Ego_r.pdb field names); reads byte +0x01 / 100, written by SetPitchVar 0x00C1BB60; the landed 0x00C20580 spells it so |
| 0x00C1BA60 | descriptive | `?GetMinDist@CSoundPlayParameters@@QBEMXZ` | the 20-byte play-parameter record that 0x00C16310 fills from LHA::CResourceOptions (FableWin.pdb, Ego_r.pdb field names); reads decodes the word at +0x10, written by SetMinDist 0x00C1BB80; the landed 0x00C20580 spells it so |
| 0x00C1BA70 | descriptive | `?GetMaxDist@CSoundPlayParameters@@QBEMXZ` | the 20-byte play-parameter record that 0x00C16310 fills from LHA::CResourceOptions (FableWin.pdb, Ego_r.pdb field names); reads decodes the word at +0x12, written by SetMaxDist 0x00C1BBA0; the landed 0x00C20580 spells it so |
| 0x00C1BA80 | descriptive | `?GetPriority@CSoundPlayParameters@@QBEIXZ` | the 20-byte play-parameter record that 0x00C16310 fills from LHA::CResourceOptions (FableWin.pdb, Ego_r.pdb field names); reads word +0x0A, written by SetPriority 0x00C1BBC0; the landed 0x00C20580 spells it so |
| 0x00C1BA90 | descriptive | `?GetLoopCount@CSoundPlayParameters@@QBEHXZ` | the 20-byte play-parameter record that 0x00C16310 fills from LHA::CResourceOptions (FableWin.pdb, Ego_r.pdb field names); reads signed word +0x04, written by SetLoopCount 0x00C1BBD0; the landed 0x00C20580 spells it so |
| 0x00C1BAC0 | descriptive | `?GetGroup@CSoundPlayParameters@@QBEIXZ` | the 20-byte play-parameter record that 0x00C16310 fills from LHA::CResourceOptions (FableWin.pdb, Ego_r.pdb field names); reads word +0x0C, written by SetGroup 0x00C1BC00; the landed 0x00C20580 spells it so |
| 0x00C1BAD0 | descriptive | `?GetInterruptable@CSoundPlayParameters@@QBE_NXZ` | the 20-byte play-parameter record that 0x00C16310 fills from LHA::CResourceOptions (FableWin.pdb, Ego_r.pdb field names); reads bit 0 of the flags at +0x02, written by SetInterruptable 0x00C1BC10; the landed 0x00C20580 spells it so |
| 0x00C1BB00 | descriptive | `?GetProbability@CSoundPlayParameters@@QBEMXZ` | the 20-byte play-parameter record that 0x00C16310 fills from LHA::CResourceOptions (FableWin.pdb, Ego_r.pdb field names); reads word +0x0E / 65535, written by SetProbability 0x00C1BC70; the landed 0x00C20580 spells it so |
| 0x00C1BB80 | descriptive | `?SetMinDist@CSoundPlayParameters@@QAEXM@Z` | the 20-byte play-parameter record that 0x00C16310 fills from LHA::CResourceOptions (FableWin.pdb, Ego_r.pdb field names); 0x00C16310 passes MinDist to it; the landed 0x00C20580 spells it so |
| 0x00C1BBA0 | descriptive | `?SetMaxDist@CSoundPlayParameters@@QAEXM@Z` | the 20-byte play-parameter record that 0x00C16310 fills from LHA::CResourceOptions (FableWin.pdb, Ego_r.pdb field names); 0x00C16310 passes MaxDist to it; the landed 0x00C20580 spells it so |
| 0x00C1BBC0 | caller | `?SetPriority@CSoundPlayParameters@@QAEXI@Z` | its name stays; the row takes its function from the file of 0x00C1BC90 (Option S) |
| 0x00C1BBD0 | caller | `?SetLoopCount@CSoundPlayParameters@@QAEXH@Z` | its name stays; the row takes its function from the file of 0x00C1BC90 (Option S) |
| 0x00C1BBE0 | caller | `?SetGainSendFaders@CSoundPlayParameters@@QAEXG@Z` | its name stays; the row takes its function from the file of 0x00C1BC90 (Option S) |
| 0x00C1BBF0 | caller | `?SetPitchSendFaders@CSoundPlayParameters@@QAEXG@Z` | its name stays; the row takes its function from the file of 0x00C1BC90 (Option S) |
| 0x00C1BC00 | caller | `?SetGroup@CSoundPlayParameters@@QAEXI@Z` | its name stays; the row takes its function from the file of 0x00C1BC90 (Option S) |
| 0x00C1BC10 | caller | `?SetInterruptable@CSoundPlayParameters@@QAEX_N@Z` | its name stays; the row takes its function from the file of 0x00C1BC90 (Option S) |
| 0x00C1BC90 | descriptive | `?Initialise@CSoundPlayParameters@@QAEXXZ` | sets every field of the record to its default through the twelve setters; the landed 0x00C12940 calls it so when a sound has no parameters of its own |
| 0x00C1E6D0 | descriptive | `??0CDriverGroup@@QAE@PAVCScriptHost@@K@Z` | the sound bank's numbered driver group: CBankProcessor::AddDriverToGroup 0x00C2E5A0 ("Could not find driver number ") creates it through CreateGroup 0x00C0E8E0, which spells the constructor so |
| 0x00C1E780 | descriptive | `?AddDriver@CDriverGroup@@QAEXPAUCDriver@@@Z` | the sound bank's numbered driver group: CBankProcessor::AddDriverToGroup 0x00C2E5A0 ("Could not find driver number ") calls it with the driver, under this name |
| 0x00C1E7D0 | descriptive | `?RemoveDriver@CDriverGroup@@QAEXPAUCDriver@@@Z` | the remove counterpart of CDriverGroup::AddDriver 0x00C1E780 over the same two lists |
| 0x00C1E800 | descriptive | `?RemoveAllDrivers@CDriverGroup@@QAEXXZ` | removes every driver of both lists through 0x00C1E7D0; called by the destructor 0x00C1E850 |
| 0x00C1E850 | descriptive | `??1CDriverGroup@@QAE@XZ` | removes the group from the list at bank +0x74 to which the constructor 0x00C1E6D0 adds it, and frees its two arrays |
| 0x00C2C7E0 | caller | `?CreateParryBlockEvent@CCombatEventSource_00c2c7e0@@QAEPAUCEvent_00c2c7e0@@PAUCTarget_00c2c7e0@@PAX1@Z` | calls FindGroup 0x00C0E950 on the bank by its name; its own names stay |
| 0x00C2E5A0 | caller | `?AddDriverToGroup@CBankProcessor@@QAEXKK@Z` | calls FindGroup and CreateGroup on CScriptHost and CIndexMap_00c3abd0::Get 0x00C3ABD0 by their landed names; the row takes libpk/CBankProcessor.h |
| 0x00C61CA0 | descriptive | `?Reschedule@CAmbientEvent@@QAEXPAVCAmbientEmitter@@@Z` | the landed callers 0x00C44BD0 and 0x00C44C50 spell it so; sets the due time at +4 of the event record (constructor 0x00C61C70) and adds the record to the emitter's list |
| 0x00C623F0 | descriptive | `?GetContext@CAmbientTrigger@@QAEPAUCGridListenerLink@@PAVCAmbientSource@@@Z` | the twin of CPKVoiceHandle::GetContext 0x00C61CE0: 0x00C62440 reads the event manager through it as 0x00C61CF0 does |
| 0x00C62400 | descriptive | `?Schedule@CAmbientTrigger@@QAEXPAVCAmbientSource@@@Z` | the landed callers 0x00C46F90 and 0x00C47050 spell it so; sets the due time at +4 of the trigger and adds the trigger to the source's list |
| 0x00C62440 | descriptive | `?GetHandleTable@CAmbientTrigger@@QAEPAVCHandleTable@@PAVCAmbientSource@@@Z` | the landed callers 0x00C62460, 0x00C624C0 and 0x00C62530 spell it so; returns the event manager of the source's bank |
| 0x00C62530 | caller | `?Play@CAmbientTrigger@@QAEXPAVCAmbientSource@@@Z` | calls GetMinDist and GetMaxDist by name; its own name stays |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 40 rows, none new.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

## Landing
- Queue subject: `land: the sound library's play parameters, driver groups and ambient scheduling take their names, 46 tracker moves (kit NE3_SOUND_PARAMS_1)`
- Body: `CSoundPlayParameters with its getters and setters, the sound bank's CDriverGroup, StartEvent with its sample type, and the ambient Reschedule, Schedule and GetContext.`
