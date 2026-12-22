# NE3_EVENT_SET_1: the sound library's event set, its three object pools and its sound list take one name each

29 rows, 53 tracker moves: 2 split_fixable -> agree_descriptive, 19 split_unknown -> agree_descriptive, 4 standin -> agree_descriptive, 1 agree_unverified -> agree_std, 14 standin -> agree_std, 6 split_unknown -> agree_unverified, 7 split_unknown -> standin (22 descriptive lines, 0 placement lines).

**Problem.** The event set of libpk's sound event manager hands events, playbacks and event groups out of three pools of one class template. The rows were landed under names of unrelated classes (CEventSubscription, CTCInventoryAbilities, CSteeringGroup, CNavigationHost), one per address or shared by three addresses, so the callers cannot join them.

**Names.** Codex units of pass 32 and 33, account B's sheet for 0x00C21F30, and research of this lane, checked again for each row.
- **PKCFrallocStatic<T>**: the pool's own messages name the file libpk\PKCFrallocStatic.h (lines 31, 63, 65, 85). Three instances, told apart by class table and element size: CSoundEvent (0x012B3A94, 0xB4 bytes), CCodaPlayback (0x012B3A9C, 0x2C bytes), CSoundEventGroup (0x012B3AA4, 0x0C bytes). Return, Take, Get and Free name the members; Free is the one that clears the caller's pointer.
- The library has the same signature for the three instances of each member; which row is which follows from the pool that its only caller passes (set +0x30, +0x1F8, +0x318), not from the bytes.
- **CSoundEventSet**: ReturnEvent, ReturnPlayback, ReturnGroup, AllocateGroup and RemovePlayback. Account B's research reached ReturnEvent on its own (sheet LIBPK_RETURNEVENT). The constructor takes three integers: they are pushed as pool sizes.
- **CSoundEventManager::PlaySoundList** has two overloads, 0x00C131C0 with the voice parameters and 0x00C13310 with the event play options. 0x00C13310 is the one that slot 16 (0x00C133D0) calls; it converts the options and calls the other.
- **CCodaPlayback** is the class of the table 0x012B4034. libpk/CPlaybackSlot.h was a second model of the same 0x2C bytes; the pool uses CCodaPlayback now.
- **CSoundEventGroup::RemoveEvent**, **CCodaPlayback::Detach** and **GetStatus** are the names that the landed callers use.


**Edit.** libpk/PKCFrallocStatic.h gets Free (opt-in FABLE_RETAIL_PK_FRALLOC_FREE) and one opt-in body per member, so that only the row of a member emits it. libpk/CSoundEventSet.h gets the four pool methods under the same opt-in, integer counts in the constructor, the three pools in the owner layout, and CCodaPlayback in place of CPlaybackSlot. libpk/CCodaPlayback.h names its member at +0x08 (PSample) and gets Update and Detach under FABLE_RETAIL_CCODAPLAYBACK_UPDATE, and GetStatus under FABLE_RETAIL_CCODAPLAYBACK_GETSTATUS. The rows 0x00C127C0, 0x00C133D0, 0x00C20B50, 0x00C21EA0 and 0x00C27760 drop their local copies of these classes and of CSoundEventManager for the headers.

The constructor 0x00C222D0 and the destructor 0x00C22520 of the set keep HEAD's row-local list classes on purpose: with the shared list classes their objects would emit ten class tables whose slots still have wrong landed names, and gate step 6 rightly refuses that. Only their pools change to PKCFrallocStatic, and in 0x00C222D0 the five lists over the node pools take the names of their landed constructors (CVtable_012b3f10, _012b3f58, _012b3ac8, _012b3b10, _012b3b58), so they are local classes with the name of a class in libpk/CSoundEventSet.h, without a class table of their own. GEN5's kits of these tables move both rows to the header.

**Funclets of edited parents.** 85 EH unwind funclet rows only include the source of a row that this kit edits: 0x0121167D (0x00C11F50), 0x01211743 (0x00C127C0), 0x0121174B (0x00C127C0), 0x012117D4 (0x00C131C0), 0x012117E6 (0x00C13310), 0x012117F8 (0x00C133D0), 0x01211860 (0x00C13700), 0x01212472 (0x00C1C460), 0x01212AB0 (0x00C22A40), 0x01212AD0 (0x00C22B40), 0x01212B4A (0x00C222D0), 0x01212B52 (0x00C222D0), 0x01212B5A (0x00C222D0), 0x01212B65 (0x00C222D0), 0x01212B70 (0x00C222D0), 0x01212B7B (0x00C222D0), 0x01212B86 (0x00C222D0), 0x01212B94 (0x00C222D0), 0x01212BA2 (0x00C222D0), 0x01212BB0 (0x00C222D0), 0x01212BBE (0x00C222D0), 0x01212BCC (0x00C222D0), 0x01212BDA (0x00C222D0), 0x01212BE8 (0x00C222D0), 0x01212BF6 (0x00C222D0), 0x01212C04 (0x00C222D0), 0x01212C12 (0x00C222D0), 0x01212C20 (0x00C222D0), 0x01212C2E (0x00C222D0), 0x01212C36 (0x00C222D0), 0x01212C44 (0x00C222D0), 0x01212C4C (0x00C222D0), 0x01212C5A (0x00C222D0), 0x01212C62 (0x00C222D0), 0x01212C70 (0x00C222D0), 0x01212C78 (0x00C222D0), 0x01212C86 (0x00C222D0), 0x01212C94 (0x00C222D0), 0x01212CAC (0x00C22520), 0x01212CB4 (0x00C22520), 0x01212CBF (0x00C22520), 0x01212CCA (0x00C22520), 0x01212CD5 (0x00C22520), 0x01212CE0 (0x00C22520), 0x01212CEE (0x00C22520), 0x01212CFC (0x00C22520), 0x01212D0A (0x00C22520), 0x01212D18 (0x00C22520), 0x01212D26 (0x00C22520), 0x01212D34 (0x00C22520), 0x01212D42 (0x00C22520), 0x01212D50 (0x00C22520), 0x01212D5E (0x00C22520), 0x01212D6C (0x00C22520), 0x01212D7A (0x00C22520), 0x01212D88 (0x00C22520), 0x01212D96 (0x00C22520), 0x01212DA4 (0x00C22520), 0x01212DB2 (0x00C22520), 0x01212DC0 (0x00C22520), 0x01212DCE (0x00C22520), 0x01212DD6 (0x00C22520), 0x01212DDE (0x00C22520), 0x01212DE6 (0x00C22520), 0x01212DEE (0x00C22520), 0x01212DF6 (0x00C22520), 0x01212DFE (0x00C22520), 0x01212E06 (0x00C22520), 0x01212E0E (0x00C22520), 0x01212E16 (0x00C22520), 0x01212E1E (0x00C22520), 0x01212E26 (0x00C22520), 0x01212EE0 (0x00C239B0), 0x01212EEB (0x00C239B0), 0x01212EF3 (0x00C239B0), 0x01212F30 (0x00C23E00), 0x01212F3B (0x00C23E00), 0x01212F43 (0x00C23E00), 0x01212F60 (0x00C24050), 0x01212F6B (0x00C24050), 0x01212F73 (0x00C24050), 0x012133F6 (0x00C27760), 0x012133FE (0x00C27760), 0x01213406 (0x00C27760), 0x0121343B (0x00C27A60). They are in INCL.tsv and THIN.tsv: the own function equals HEAD's and the whole object equals the parent's new object.

**Moves that the first prediction missed.** 35 differences; no row ends worse than at HEAD, and EXPECTED_MOVES holds the corrected list. The coordinator accepted the first three on 2026-12-22.
- Three end worse than predicted. 0x00C131C0 and 0x00C13310 go from split_unknown to standin, not to agree_descriptive: every caller uses PlaySoundList@CSoundEventManager now, but the signature holds the class CObject_00c196a0 of libpk/CSoundEventManager.h, which account B respells with the row 0x00C196A0. 0x00C13700 stays split_unknown: the landed row 0x00C12000 still calls it as CCheckedArray::Get, and it settles in the kit that takes 0x00C12000 (NE3_EVENT_UPDATE_1).
- Six more go to agree_descriptive (0x00C271D0 0x00C27C10 0x00C29EB0 0x00C29EC0 0x00C29F50 0x00C29F70): the edited rows were the last ones that used another name for them.
- Six go from split_unknown to agree_unverified (0x00C22840 0x00C276B0 0x00C27AF0 and the class tables 0x012B3A94 0x012B3A9C 0x012B3AA4): one name each now, without a proof line of their own.
- Five go from split_unknown to standin (0x00C252D0 0x00C25370 0x00C25410 0x00C25460 0x00C254B0): 0x00C222D0 calls the list constructors by their landed names, which still hold the address of the class table; the kits of these tables name them.
- 15 EH unwind funclets go to agree_std (0x01212AB0 0x01212AD0 0x01212EE0 0x01212EEB 0x01212EF3 0x01212F30 0x01212F3B 0x01212F43 0x01212F60 0x01212F6B 0x01212F73 0x012133F6 0x012133FE 0x01213406 0x0121343B): their parents have one name now.

**Class tables.** Read with the vtgate2.py / vtbetter.py of 8d2fcbe635 beforehand (vtb.py: the tree with this kit's class-table bindings): 81 objects define a class table; 16 are OK slot by slot, 65 have HEAD's verdict. VT_ACCEPT.tsv has no line: the tables without type records are found by their landed bindings.

**Tests.** Nine tests are replaced. The pass texts stay those of the build table.

| test | checks at HEAD | new checks |
|---|---|---|
| 00c21ea0 | a copy of the function calls slot 8 of the member at +0x228 | the row's own source: slot 8 and no other slot, once, with the list at +0x228 and the playback that was passed |
| 00c21f20 | a model of the function hands out two elements in order, then 0 twice | the row's own source, the same sequence, and the pool address set +0x318 |
| 00c21f30 | the pool at +0x30 and the value reach the callee (linked with the row under its old name) | the same under the new names; one call; the caller's own pointer is not cleared |
| 00c22040 | a copy of the function: value and the address +0x1F8 reach the callee | the same with the row's own source; one call; the caller's own pointer is not cleared |
| 00c222b0 | a copy of the function: value and the address +0x318 reach the callee | the same with the row's own source; one call; the caller's own pointer is not cleared |
| 00c22820, 00c22a20, 00c22b20 | none (they only printed their pass text) | the row's own source: slot 0 once with the object, slot 1 never, the caller's pointer is cleared; a null pointer is handed on |
| 00c1c460 | the update over eight playbacks in every flag pattern | the same text on the class CCodaPlayback; its members are stubs that abort when they are called |

The other tests are unchanged. All pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00C11F50 | caller | `?UpdatePlaybacks@CSoundEventManager@@QAEXXZ` | walks the playback pool (+0x224) under the module lock, updates each playing slot and stops events that have ended; the method name is the declared one of libpk/CSoundEventManager.h |
| 0x00C127C0 | caller | `?TracePlaybacks@CSoundEventManager@@QAEXXZ` | prints a line per playback of the pool with its status string; the one caller-side trace of the manager |
| 0x00C131C0 | descriptive | `?PlaySoundList@CSoundEventManager@@QAEJPAUCObject_00c196a0@@PBUCPKVoiceParams@@@Z` | plays every sound of a sound list; the second overload 0x00C13310 converts the play options and calls it |
| 0x00C13310 | descriptive | `?PlaySoundList@CSoundEventManager@@QAEJPAUCObject_00c196a0@@ABVCEventPlayOptions@LHA@@@Z` | converts the event play options to a CPKVoiceParams and calls the first overload 0x00C131C0; called by slot 16 of the manager, 0x00C133D0 |
| 0x00C133D0 | caller | `?ResolveSuitEntry@CTCHeroExperience_00c133d0@@QAEJPAX0@Z` | its name stays; its one call of 0x00C13310 takes the name PlaySoundList, nothing else changes (agreed with account B, whose claim the row was) |
| 0x00C13700 | descriptive | `?Get@?$PKCFrallocStatic@UCCodaPlayback@@@@QAEPAUCCodaPlayback@@K@Z` | bounds-checked element access; its warning names PKCFrallocStatic.h line 31; elements of 0x2C bytes, the playbacks |
| 0x00C1C460 | caller | `?UpdateSourcePositions@CAudioResources@@QAEXXZ` | its name stays; the pool element class is CCodaPlayback instead of the second model CPlaybackSlot |
| 0x00C20B50 | caller | `?StopPhysical@CSoundEvent@@QAEPAUCStreamBuffer@@PAUCSoundEventManager@@@Z` | its name stays; calls CCodaPlayback::Detach 0x00C27A60 under the class that owns it |
| 0x00C21EA0 | descriptive | `?RemovePlayback@CSoundEventSet@@QAEXPAUCCodaPlayback@@@Z` | takes a playback off the list at set +0x228 (slot 8, Remove); called by 0x00C27A60 on the manager's set |
| 0x00C21F20 | descriptive | `?AllocateGroup@CSoundEventSet@@QAEPAVCSoundEventGroup@@XZ` | the next free group of the pool at set +0x318 (slot 1); called by CSoundEventManager::PlaySoundList 0x00C131C0 |
| 0x00C21F30 | descriptive | `?ReturnEvent@CSoundEventSet@@QAEXPAVCSoundEvent@@@Z` | gives an event back to the pool at set +0x30; the landed caller 0x00C21620 spells it so |
| 0x00C22040 | descriptive | `?ReturnPlayback@CSoundEventSet@@QAEXPAUCCodaPlayback@@@Z` | gives a playback back to the pool at set +0x1F8; called by 0x00C27A60 after it has released the playback |
| 0x00C222B0 | descriptive | `?ReturnGroup@CSoundEventSet@@QAEXPAVCSoundEventGroup@@@Z` | gives a group back to the pool at set +0x318; called by 0x00C29EE0 when the last event has left the group |
| 0x00C222D0 | caller | `??0CSoundEventSet@@QAE@JJJ@Z` | constructor of the event set at manager +0x2C; the three counts are integers: they are pushed as pool sizes |
| 0x00C22520 | caller | `??1CSoundEventSet@@QAE@XZ` | its name stays; destroys the three pools as PKCFrallocStatic<CSoundEvent>, <CCodaPlayback> and <CSoundEventGroup> |
| 0x00C22820 | descriptive | `?Free@?$PKCFrallocStatic@VCSoundEvent@@@@QAEXAAPAVCSoundEvent@@@Z` | hands the object to slot 0 of the pool and clears the caller's pointer; CSoundEvent pool, caller 0x00C21F30 |
| 0x00C22A20 | descriptive | `?Free@?$PKCFrallocStatic@UCCodaPlayback@@@@QAEXAAPAUCCodaPlayback@@@Z` | hands the object to slot 0 of the pool and clears the caller's pointer; CCodaPlayback pool, caller 0x00C22040 |
| 0x00C22A40 | descriptive | `?Return@?$PKCFrallocStatic@UCCodaPlayback@@@@UAEXPAUCCodaPlayback@@@Z` | slot 0 of the class table 0x012B3A9C: puts an object into the ring of free pointers; its report names line 85 of the header |
| 0x00C22B20 | descriptive | `?Free@?$PKCFrallocStatic@VCSoundEventGroup@@@@QAEXAAPAVCSoundEventGroup@@@Z` | hands the object to slot 0 of the pool and clears the caller's pointer; CSoundEventGroup pool, caller 0x00C222B0 |
| 0x00C22B40 | descriptive | `?Return@?$PKCFrallocStatic@VCSoundEventGroup@@@@UAEXPAVCSoundEventGroup@@@Z` | slot 0 of the class table 0x012B3AA4: puts an object into the ring of free pointers; its report names line 85 of the header |
| 0x00C239B0 | descriptive | `??0?$PKCFrallocStatic@VCSoundEvent@@@@QAE@K@Z` | constructor of the event pool (class table 0x012B3A94, 0xB4-byte elements); its reports name lines 63 and 65 of the header |
| 0x00C23BA0 | descriptive | `??1?$PKCFrallocStatic@VCSoundEvent@@@@QAE@XZ` | destructor of the event pool (class table 0x012B3A94) |
| 0x00C23E00 | descriptive | `??0?$PKCFrallocStatic@UCCodaPlayback@@@@QAE@K@Z` | constructor of the playback pool (class table 0x012B3A9C, 0x2C-byte elements); its reports name lines 63 and 65 of the header |
| 0x00C23FE0 | descriptive | `??1?$PKCFrallocStatic@UCCodaPlayback@@@@QAE@XZ` | destructor of the playback pool (class table 0x012B3A9C) |
| 0x00C24050 | descriptive | `??0?$PKCFrallocStatic@VCSoundEventGroup@@@@QAE@K@Z` | constructor of the group pool (class table 0x012B3AA4, 0x0C-byte elements); its reports name lines 63 and 65 of the header |
| 0x00C24240 | descriptive | `??1?$PKCFrallocStatic@VCSoundEventGroup@@@@QAE@XZ` | destructor of the group pool (class table 0x012B3AA4) |
| 0x00C27760 | descriptive | `?GetStatus@CCodaPlayback@@QAE?AVCString@@XZ` | returns "CODA reports source IS playing(position/length)" or "... NOT playing"; the landed caller 0x00C127C0 spells it GetStatus |
| 0x00C27A60 | descriptive | `?Detach@CCodaPlayback@@QAEXPAUCSoundEventManager@@@Z` | takes the playback off the active list, releases its source and sample and gives it back to the pool; the landed caller 0x00C20B50 spells it Detach |
| 0x00C29EE0 | descriptive | `?RemoveEvent@CSoundEventGroup@@QAEXPAUCSoundEventManager@@PAVCSoundEvent@@@Z` | unlinks an event from its group; an emptied group leaves the active list and goes back to its pool; the landed caller 0x00C21620 spells it so |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 29 rows, none new.

## Landing
- Queue subject: `land: the sound library's event set, its three object pools and its sound list take one name each, 53 tracker moves (kit NE3_EVENT_SET_1)`
- Body: `PKCFrallocStatic for events, playbacks and groups, CSoundEventSet's pool methods, and CSoundEventManager::PlaySoundList.`
