# NE3_VIS_A: four libpk visitors of the ambient sound code take one name per class table

21 rows, 28 tracker moves: 4 generated_linkonly -> agree_descriptive, 8 split_unknown -> agree_descriptive, 12 standin -> agree_descriptive, 1 split_unknown -> agree_unverified, 3 split_unknown -> standin (17 descriptive lines, 0 placement lines).

**Problem.** Each of these four small classes had up to four names: `CClass_<address>` at its member function, `CVtable_<table>` at its constructor, `T` at its destructor and deleting destructor. The destructor rows bound the vtable of the base under the shared stand-in name `??_7T`, and the deleting destructors called their destructor under names that nothing defines.

**Names.** From the bytes of each row, its table and its only sender:
- libpk has no PDB names and no RTTI, so the names are descriptive. Slot 0 of each class calls exactly one member function, and one function sends the visitor over one list; the class is named after the two: CAmbientVoiceGainVisitor, CAmbientChannelUpdateVisitor, CAmbientTriggerPlaceVisitor, CAmbientTriggerVolumeVisitor.
- 0x00C62460 was CHandleOwner_00c62460::PlaceAt. Its only caller is slot 0 of the visitor that CAmbientSource::UpdateTriggers sends over the trigger list, whose items are CAmbientTrigger (landed CAmbientTrigger::UpdateVolume 0x00C624C0 and Play 0x00C62530).
- The abstract bases keep the names of their landed deleting destructors (CVtable_012b7bac, CVtable_012b7e40, CVtable_012b7e48), as in the kits GEN_VIS_1 and GEN_GDP_V.


**Edit.** Two new headers: libpk/CAmbientVisitors.h (the four visitors and their three bases) and libpk/CAmbientTrigger.h (the two list items). No existing header changes.

**Class tables.** libpk is built without RTTI, so gate step 6 finds no table for these classes. Each table was read slot by slot against the retail table that the constructor stores (logs/vtnortti_<address>.txt); all agree. VT_ACCEPT.tsv has one line for each of the 16 rows, with the expected verdict in logs/vt_<address>.expected. RETAIL_LONGER in some of them means that the next dword in retail is slot 0 of the next class table.

**/EHsc.** Retail's deleting destructors of the four classes are the 30-byte form that calls the destructor; VC7.1 emits it only under /EHsc, which is set for each row that needs it.

**Include-only rows.** The constructors 0x00C44DA0, 0x00C46FF0, 0x00C47010 and 0x00C47030 come from the unit of their caller, which needs the body for its register use (Option S). The unwind funclets 0x01215357, 0x0121563A, 0x0121564C and 0x0121565E include their parents; they are listed because they call the destructors that change their name, and their own selves stay.

**Moves that the first prediction missed.** 11 more moves came out of the build's simulation and one starts from another status; none ends worse.
- 0x00C257E0, 0x00C61F60, 0x00C621B0 and 0x00C624C0 are landed callees that keep their names; their last callers under another name are in this kit.
- 0x012B7BBC, 0x012B7E50, 0x012B7E58 and 0x012B7E60 are the class tables of the visitors that this kit names.
- 0x012B7BAC, 0x012B7E40 and 0x012B7E48 are the tables of the visitors' base classes. Each had two names and now has one, the landed address-based one (split_unknown -> standin); no evidence for a real name was found.
- 0x00C475C0 is a generated link-only name at HEAD by now, no longer a stand-in.

**File-local classes.** 0x00C62460 declares CAmbientOwner_00c62530, CAmbientSource (one member) and CHandleTable in its own text. HEAD has the same three there under other names (STarget_00c62460, SContext_00c62460, CHandleTable_00c62460); no shared header holds any of them.

**Tests.** Eight tests are replaced; the others are unchanged. Seven of the eight (0x00C450A0, 0x00C450B0, 0x00C47510, 0x00C47520, 0x00C47560, 0x00C47570, 0x00C475B0) only printed PASS; they now check the class shape. The eighth, 0x00C475C0, had both paths and keeps them:

| HEAD's 0x00C475C0 test | the new test |
|---|---|
| flags 0: the destructor ran on the object, not freed | `base->~CBase()` through the class table: one destructor run, free count 0 |
| flags 1: the destructor ran on the object, freed | `delete base` through the class table: one destructor run, this block freed once |
| both: the object is returned | the slot called by hand with flags 0 and 1: the result is the object |

The three other deleting destructors (0x00C450B0, 0x00C47520, 0x00C47570) have the same checks. The counters start at 0 for each path. logs/test_paths_broken.log shows every path failing alone when its expectation is broken in a scratch copy.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00C44C40 | descriptive | `?Visit@CAmbientVoiceGainVisitor@@UAEXPAVCPKVoiceHandle@@@Z` | slot 0 of the vtable 0x012B7BBC; CAmbientEmitter::Finish 0x00C44E30 builds the visitor with itself and hands it to its list. Callee: CPKVoiceHandle::UpdateScaledParameter 0x00C61F60. |
| 0x00C44DA0 | descriptive | `??0CAmbientVoiceGainVisitor@@QAE@PAVCAmbientEmitter@@@Z` | stores the vtable 0x012B7BBC; the only caller is CAmbientEmitter::Finish 0x00C44E30. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C44E30 | caller | `?Finish@CAmbientEmitter@@QAEXXZ` | calls 0x00C44DA0 by name |
| 0x00C450A0 | descriptive | `??1CAmbientVoiceGainVisitor@@UAE@XZ` | called by the deleting destructor 0x00C450B0, slot 1 of the vtable 0x012B7BBC, whose slot 0 0x00C44C40 is CAmbientVoiceGainVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C450B0 | descriptive | `??_GCAmbientVoiceGainVisitor@@UAEPAXI@Z` | slot 1 of the vtable 0x012B7BBC, whose slot 0 0x00C44C40 is CAmbientVoiceGainVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C46F60 | descriptive | `?Visit@CAmbientChannelUpdateVisitor@@UAEXPAVCAmbientChannel@@@Z` | slot 0 of the vtable 0x012B7E50; CAmbientSource::UpdateChannels 0x00C47210 builds the visitor with itself and hands it to its list. Callee: CAmbientChannel::Update 0x00C621B0. |
| 0x00C46F70 | descriptive | `?Visit@CAmbientTriggerPlaceVisitor@@UAEXPAVCAmbientTrigger@@@Z` | slot 0 of the vtable 0x012B7E58; CAmbientSource::UpdateTriggers 0x00C47260 builds the visitor with itself and hands it to its list. Callee: CAmbientTrigger::PlaceAt 0x00C62460. |
| 0x00C46F80 | descriptive | `?Visit@CAmbientTriggerVolumeVisitor@@UAEXPAVCAmbientTrigger@@@Z` | slot 0 of the vtable 0x012B7E60; CAmbientSource::Finish 0x00C472B0 builds the visitor with itself and hands it to its list. Callee: CAmbientTrigger::UpdateVolume 0x00C624C0. |
| 0x00C46FF0 | descriptive | `??0CAmbientChannelUpdateVisitor@@QAE@PAVCAmbientSource@@@Z` | stores the vtable 0x012B7E50; the only caller is CAmbientSource::UpdateChannels 0x00C47210. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C47010 | descriptive | `??0CAmbientTriggerPlaceVisitor@@QAE@PAVCAmbientSource@@@Z` | stores the vtable 0x012B7E58; the only caller is CAmbientSource::UpdateTriggers 0x00C47260. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C47030 | descriptive | `??0CAmbientTriggerVolumeVisitor@@QAE@PAVCAmbientSource@@@Z` | stores the vtable 0x012B7E60; the only caller is CAmbientSource::Finish 0x00C472B0. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C47210 | caller | `?UpdateChannels@CAmbientSource@@QAEXXZ` | calls 0x00C46FF0 by name |
| 0x00C47260 | caller | `?UpdateTriggers@CAmbientSource@@QAEXXZ` | calls 0x00C47010 by name |
| 0x00C472B0 | caller | `?Finish@CAmbientSource@@QAEXXZ` | calls 0x00C47030 by name |
| 0x00C47510 | descriptive | `??1CAmbientChannelUpdateVisitor@@UAE@XZ` | called by the deleting destructor 0x00C47520, slot 1 of the vtable 0x012B7E50, whose slot 0 0x00C46F60 is CAmbientChannelUpdateVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C47520 | descriptive | `??_GCAmbientChannelUpdateVisitor@@UAEPAXI@Z` | slot 1 of the vtable 0x012B7E50, whose slot 0 0x00C46F60 is CAmbientChannelUpdateVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C47560 | descriptive | `??1CAmbientTriggerPlaceVisitor@@UAE@XZ` | called by the deleting destructor 0x00C47570, slot 1 of the vtable 0x012B7E58, whose slot 0 0x00C46F70 is CAmbientTriggerPlaceVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C47570 | descriptive | `??_GCAmbientTriggerPlaceVisitor@@UAEPAXI@Z` | slot 1 of the vtable 0x012B7E58, whose slot 0 0x00C46F70 is CAmbientTriggerPlaceVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C475B0 | descriptive | `??1CAmbientTriggerVolumeVisitor@@UAE@XZ` | called by the deleting destructor 0x00C475C0, slot 1 of the vtable 0x012B7E60, whose slot 0 0x00C46F80 is CAmbientTriggerVolumeVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C475C0 | descriptive | `??_GCAmbientTriggerVolumeVisitor@@UAEPAXI@Z` | slot 1 of the vtable 0x012B7E60, whose slot 0 0x00C46F80 is CAmbientTriggerVolumeVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C62460 | descriptive | `?PlaceAt@CAmbientTrigger@@QAEXPAVCAmbientSource@@@Z` | the only caller is slot 0 0x00C46F70 of the visitor that CAmbientSource::UpdateTriggers 0x00C47260 sends over the trigger list; sibling of CAmbientTrigger::UpdateVolume 0x00C624C0 (same +0x08 handle and +0x0C offset). |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 21 rows, none new.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

**Names still open at the link.** 1 row(s): the callers in this kit take the right name, and the row's own source still defines a made-up one. The name did not resolve before the kit either.
| row | who changes it | callers in this kit |
|---|---|---|
| 0x00C62440 | - | 0x00C62460 |

## Landing
- Queue subject: `land: four libpk visitors of the ambient sound code take one name per class table, 28 tracker moves (kit NE3_VIS_A)`
- Body: `Constructors, member functions, destructors, deleting destructors and senders of four visitor classes; all names descriptive.`
