# NE3_VIS_B: seven libpk visitors, the bank release and the stream buffer rows take real names

40 rows, 57 tracker moves: 1 agree_unverified -> agree_descriptive, 7 generated_linkonly -> agree_descriptive, 18 split_unknown -> agree_descriptive, 17 standin -> agree_descriptive, 1 agree_unverified -> agree_std, 8 standin -> agree_std, 1 split_unknown -> agree_unverified, 4 split_unknown -> standin (35 descriptive lines, 0 placement lines).

**Problem.** Seven small visitor classes had up to four names each (`CVtable_<table>`, `CParam_<table>`, `CFileVisitor`, `T`), and the functions around them had propagated stand-ins: the release of a bank was ReleaseTarget, the end of a streamed read was EquipItem, the resume of waiting events was UpdateAllThemeElements. Callers in the same library already used other names for the same addresses, so none of these calls would link.

**Names.** From the reviewed research list NR6 (link_first/agents/NR/NR6), checked again for each row.
- libpk has no PDB names and no RTTI, so the names are descriptive. Each visitor is named after what its slot 0 does; the function that sends it is named after its caller's use.
- 0x00C12140 is CSoundEventManager::ReleaseBank(CStreamSoundBank*): it compares its argument with the bank pointer (+0x20) of every pooled resource and with the bank (+4) of every event's sample, and its caller 0x00C08940 deletes the argument through slot 6, the destructor of LHA::CBank. Seven of its calls now use the names of the functions they reach (CStreamBuffer::Release, ~CStreamBuffer, CPooledResource::Deactivate and the event set members).
- 0x00C26DE0 is slot 0 of the class table 0x012B402C; libpk/CStreamBuffer.h already declares CStreamCompletionHandler::Process there. Its call 0x00C11950 is CSoundEventManager::ResumeWaitingEvents, which libpk/CSoundEventManager.h already declares.
- 0x00C26060 has a destructor's look, but 0x00C21F00 calls it on a buffer that stays in the list; it is CStreamBuffer::ReleaseSample. The real ~CStreamBuffer is the empty 0x00C26400.
- 0x00C21FA0, 0x00C21FF0 and 0x00C308A0 take the names that their landed callers bind and the shared headers declare. The two finds are byte-identical in retail (both compare the emitter id at +0x40).
- The abstract bases keep the names of their landed deleting destructors (CVtable_012b1aa8, 012b3804, 012b380c, 012b465c, 012b4c20). Only 0x012B7D50 changes: the landed CRegionMap::ForEach 0x00C465B0 and constructor 0x00C46400 call it CRegionVisitor, so its deleting destructor 0x00C46520 does too.
- CScriptHost (the sample's +4) and CStreamSoundBank (the pooled resource's +0x20) are two landed descriptive models of the same bank object. The kit does not merge them; 0x00C12140 and 0x00C21F00 cast between the two and say so.


**Edit.** Five new headers under libpk/: CSoundSystemVisitors.h, CSoundEventSetVisitors.h, CLoadLogVisitor.h, CRegionVisitors.h, CAllocateVisitor.h. Five shared headers get an opt-in for members that have a retail address or offset; without the macro their text is as before, line numbers apart: CSoundEventSet.h (FindWithBank, ReleaseBankBuffers), CSoundEventManager.h (ReleaseBank), CSoundSystemOwner.h (PurgeUnreferencedOwners; its four size asserts keep their old line numbers), CStreamBuffer.h (ReleaseSample) and CStreamSoundBank.h (the sample array at +0x2C).

**Moves that the first prediction missed.** 25 of the tracker moves came out of the build and were not in my first prediction; each was read, none ends worse: split_unknown -> agree_descriptive: 0x00C21EE0 0x012B7D50; generated_linkonly -> agree_descriptive: 0x00C242B0 0x00C242D0 0x00C242F0; split_unknown -> agree_unverified: 0x00C36180; standin -> agree_std: 0x01210B36 0x012115DE 0x012116A1 0x01212AF0 0x01212B02 0x01212B14 0x01212B38 0x01213320; agree_unverified -> agree_std: 0x01213F90; split_unknown -> standin: 0x012B1AA8 0x012B3804 0x012B380C 0x012B4C20; standin -> agree_descriptive: 0x012B1B70 0x012B3840 0x012B3848 0x012B3858 0x012B4C28; agree_unverified -> agree_descriptive: 0x012B7D58. Those that end in standin or agree_unverified had two names for one address and now have one; that one is still a stand-in or unproven name of a row outside this kit.

**Local model.** 0x00C36260 declares `struct CResourceWorld` with one method, AllocateFor 0x00C36180. libpk/PKCTRRedblackTree.h has a struct of that name inside the block of the constructor 0x00C44EB0, with fields and without this method; including that block for one declaration would bring the whole constructor model into an 8-byte row. The declaration is the one of the landed home row 0x00C36180, word for word, and the landed 0x00C362F0 carries it too; ship.sh stops on it as a new local model, so the kit needs SHIP_LOCALMODEL_OK=1. One header for the class belongs in a kit that takes all its rows (0x00C36180, 0x00C36290, 0x00C362F0, 0x00C44EB0).

**Class tables.** Read with the vtgate2.py / vtbetter.py of 8d2fcbe635 beforehand (vtb.py: the tree with this kit's class-table bindings): 33 objects define a class table; 33 are OK slot by slot. VT_ACCEPT.tsv has no line: the tables without type records are found by their landed bindings.

**/EHsc.** Retail's deleting destructors of the seven classes are the 30-byte form that calls the destructor; VC7.1 emits it only under /EHsc, which is set for each row that needs it.

**Include-only rows.** The constructor 0x00C22240 comes from the unit of its caller 0x00C22260, which needs the body for its register use. The deleting destructor 0x00C135E0 comes from the unit of 0x00C12140, whose `delete buffer` emits it. The unwind funclets listed below include their parents; they are in the kit because they call or carry a name that changes.


**Funclets of edited parents.** 13 EH unwind funclet rows only include the source of a row that this kit edits: 0x01210A12 (0x00C08940), 0x01210B36 (0x00C091A0), 0x01210B48 (0x00C091F0), 0x012115DE (0x00C11950), 0x012116A1 (0x00C12140), 0x01212AF0 (0x00C21F50), 0x01212B02 (0x00C21FA0), 0x01212B14 (0x00C21FF0), 0x01212B38 (0x00C22260), 0x01213320 (0x00C26DE0), 0x01213F90 (0x00C308A0), 0x01214425 (0x00C362F0), 0x01215540 (0x00C46400). They are in INCL.tsv and THIN.tsv: the own function equals HEAD's and the whole object equals the parent's new object.

**Tests.** Fourteen tests are replaced; the others are unchanged. Eleven of them only printed PASS; they now check the class shape. The other three, 0x00C242B0, 0x00C242D0 and 0x00C242F0, had both paths of a deleting destructor and keep them:

| HEAD's test of these three | the new test |
|---|---|
| flags 0: the destructor ran on the object, not freed | `base->~CBase()` through the class table: one destructor run, free count 0 |
| flags 1: the destructor ran on the object, freed | `delete base` through the class table: one destructor run, this block freed once |
| both: the object is returned | the slot called by hand with flags 0 and 1: the result is the object |

The four other deleting destructors (0x00C09B20, 0x00C30A50, 0x00C366A0, 0x00C46500) have the same checks. The counters start at 0 for each path. logs/test_paths_broken.log shows every path failing alone when its expectation is broken in a scratch copy.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00C088C0 | descriptive | `?Visit@CPurgeOwnersVisitor@@UAEXPAVCScriptHost@@@Z` | CSoundSystem::PurgeUnreferencedOwners 0x00C091A0 builds the vtable-only visitor on the stack and hands it to virtual slot 10 |
| 0x00C08940 | caller | `?Process@CEventQueue_00c08940@@QAEXPAUCEvent_00c08940@@@Z` | calls 0x00C12140 by name |
| 0x00C091A0 | descriptive | `?PurgeUnreferencedOwners@CSoundSystem@@QAEXXZ` | the only caller is CSoundSystem::Update 0x00C091F0, on its own object; the list at +0x4 of the sound system holds the script hosts, and slot 0 of the visitor |
| 0x00C091F0 | caller | `?Update@CSoundSystem@@QAEXXZ` | calls 0x00C091A0 by name |
| 0x00C09B10 | descriptive | `??1CPurgeOwnersVisitor@@UAE@XZ` | called by the deleting destructor 0x00C09B20, slot 1 of the vtable 0x012B1B70, whose slot 0 0x00C088C0 is CPurgeOwnersVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C09B20 | descriptive | `??_GCPurgeOwnersVisitor@@UAEPAXI@Z` | slot 1 of the vtable 0x012B1B70, whose slot 0 0x00C088C0 is CPurgeOwnersVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C11950 | descriptive | `?ResumeWaitingEvents@CSoundEventManager@@QAEXPAUCSample@@@Z` | the only caller is CStreamCompletionHandler::Process 0x00C26DE0, which passes the sample of the buffer that has been read; libpk/CSoundEventManager.h declares |
| 0x00C12140 | descriptive | `?ReleaseBank@CSoundEventManager@@QAEXPAVCStreamSoundBank@@@Z` | `this` is the CSoundEventManager (vtable 0x012B2748): the +0x5C pool of 0xB4-byte CSoundEvents (IsActive 0x00C20840, Stop 0x00C21620, as in Shutdown |
| 0x00C135E0 | descriptive | `??_GCStreamBuffer@@QAEPAXI@Z` | the callee 0x00C26400 is ~CStreamBuffer. No code calls it and no table holds it: it is the pick-any copy that `delete buffer` emits next to its inlined |
| 0x00C21F00 | descriptive | `?Visit@CReleaseBankBuffersVisitor@@UAEXPAUCStreamBuffer@@@Z` | slot 0 of the two-slot vtable 0x012B3858 (slot 1 its scalar deleting destructor 0x00C242F0), sent over the loading buffers by |
| 0x00C21F50 | descriptive | `?FindWithBank@CSoundEventSet@@QAEPAVCPooledResource@@PAVCStreamSoundBank@@@Z` | the only caller CSoundEventManager::ReleaseBank 0x00C12140 repeats it on its event set until null and clears the bank pointer (+0x20) of each resource; |
| 0x00C21FA0 | descriptive | `?FindWithField24@CSoundEventSet@@QAEPAVCPooledResource@@PAX@Z` | the landed caller CSoundEventManager::StopEventsWithField24 0x00C12520 binds this name and libpk/CSoundEventSet.h declares it; the row had the stand-in |
| 0x00C21FF0 | descriptive | `?FindWithField10@CSoundEventSet@@QAEPAVCPooledResource@@PAX@Z` | the landed caller CSoundEventManager::StopEventsWithField10 0x00C12460 binds this name and libpk/CSoundEventSet.h declares it; the row had the stand-in |
| 0x00C22240 | descriptive | `??0CReleaseBankBuffersVisitor@@QAE@PAVCStreamSoundBank@@@Z` | stores the vtable 0x012B3858; the only caller is CSoundEventSet::ReleaseBankBuffers 0x00C22260. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C22260 | descriptive | `?ReleaseBankBuffers@CSoundEventSet@@QAEXPAVCStreamSoundBank@@@Z` | the only caller CSoundEventManager::ReleaseBank 0x00C12140 passes its bank on its event set (manager +0x2C). libpk has no PDB or RTTI; the names are |
| 0x00C22D90 | descriptive | `?Visit@CFindResourceByBankVisitor@@UAEXPAVCPooledResource@@@Z` | slot 0 of the two-slot vtable 0x012B3840 (slot 1 its scalar deleting destructor 0x00C242B0), sent by CSoundEventSet::FindWithBank 0x00C21F50. |
| 0x00C22DD0 | descriptive | `?Visit@CFindResourceByEmitterVisitor@@UAEXPAVCPooledResource@@@Z` | slot 0 of the two-slot vtable 0x012B3848 (slot 1 its scalar deleting destructor 0x00C242D0), sent by CSoundEventSet::FindWithField24 0x00C21FA0 and FindWithField10 0x00C21FF0. |
| 0x00C22DF0 | descriptive | `??1CFindResourceByBankVisitor@@UAE@XZ` | called by the deleting destructor 0x00C242B0, slot 1 of the vtable 0x012B3840, whose slot 0 0x00C22D90 is CFindResourceByBankVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C22E20 | descriptive | `??1CFindResourceByEmitterVisitor@@UAE@XZ` | called by the deleting destructor 0x00C242D0, slot 1 of the vtable 0x012B3848, whose slot 0 0x00C22DD0 is CFindResourceByEmitterVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C22E50 | descriptive | `??1CReleaseBankBuffersVisitor@@UAE@XZ` | called by the deleting destructor 0x00C242F0, slot 1 of the vtable 0x012B3858, whose slot 0 0x00C21F00 is CReleaseBankBuffersVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C242B0 | descriptive | `??_GCFindResourceByBankVisitor@@UAEPAXI@Z` | slot 1 of the vtable 0x012B3840, whose slot 0 0x00C22D90 is CFindResourceByBankVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C242D0 | descriptive | `??_GCFindResourceByEmitterVisitor@@UAEPAXI@Z` | slot 1 of the vtable 0x012B3848, whose slot 0 0x00C22DD0 is CFindResourceByEmitterVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C242F0 | descriptive | `??_GCReleaseBankBuffersVisitor@@UAEPAXI@Z` | slot 1 of the vtable 0x012B3858, whose slot 0 0x00C21F00 is CReleaseBankBuffersVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C26060 | descriptive | `?ReleaseSample@CStreamBuffer@@QAEXXZ` | the only caller is slot 0 of the visitor 0x012B3858 (0x00C21F00), sent over the loading buffers of the event set; the sample is the word at +0 of the |
| 0x00C26400 | descriptive | `??1CStreamBuffer@@QAE@XZ` | called before operator delete on stream buffers that CStreamBuffer::Release 0x00C26390 has let go: 0x00C12140, 0x00C21780, 0x00C22080, 0x00C267E0 and |
| 0x00C26DE0 | descriptive | `?Process@CStreamCompletionHandler@@UAEXPAUCStreamBuffer@@@Z` | slot 0 of the class table 0x012B402C, which the owner of the stream worker (0x00C26E90) stores; libpk/CStreamBuffer.h declares the class with this slot. |
| 0x00C307D0 | descriptive | `?Visit@CLoadMessageVisitor@@UAEXPAUCLoadMessage@@@Z` | slot 0 of the two-slot vtable 0x012B4C28 (slot 1 its scalar deleting destructor 0x00C30A50); CLoadLog::SetSourceName 0x00C308A0 sends the visitor over the |
| 0x00C308A0 | descriptive | `?SetSourceName@CLoadLog@@QAEXPBD@Z` | both callers, 0x00C172F0 and 0x00C17640, bind this name and pass the bank's file name in ANSI; libpk/CScriptHost.h declares it. Descriptive (libpk has no |
| 0x00C30A40 | descriptive | `??1CLoadMessageVisitor@@UAE@XZ` | called by the deleting destructor 0x00C30A50, slot 1 of the vtable 0x012B4C28, whose slot 0 0x00C307D0 is CLoadMessageVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C30A50 | descriptive | `??_GCLoadMessageVisitor@@UAEPAXI@Z` | slot 1 of the vtable 0x012B4C28, whose slot 0 0x00C307D0 is CLoadMessageVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C36260 | descriptive | `?Visit@CAllocateVisitor@@UAEXPAX@Z` | slot 0 of the two-slot vtable 0x012B50CC (slot 1 its scalar deleting destructor 0x00C366A0); the landed constructor 0x00C36270 stores that table and |
| 0x00C36270 | caller | `??0CAllocateVisitor@@QAE@PAUCResourceWorld@@@Z` |  |
| 0x00C362F0 | caller | `?AllocateForAll@CResourceWorld@@QAEXXZ` |  |
| 0x00C36690 | descriptive | `??1CAllocateVisitor@@UAE@XZ` | called by the deleting destructor 0x00C366A0, slot 1 of the vtable 0x012B50CC, whose slot 0 0x00C36260 is CAllocateVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C366A0 | descriptive | `??_GCAllocateVisitor@@UAEPAXI@Z` | slot 1 of the vtable 0x012B50CC, whose slot 0 0x00C36260 is CAllocateVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C46360 | descriptive | `?Visit@CRegionCopier@@UAEXABUSRegionEntry@@@Z` | slot 0 of the two-slot vtable 0x012B7D58 (slot 1 its scalar deleting destructor 0x00C46500); CRegionSnapshot's constructor 0x00C46400 builds the visitor |
| 0x00C46400 | caller | `??0CRegionSnapshot@@QAE@ABVCRegionMap@@@Z` |  |
| 0x00C464F0 | descriptive | `??1CRegionCopier@@UAE@XZ` | called by the deleting destructor 0x00C46500, slot 1 of the vtable 0x012B7D58, whose slot 0 0x00C46360 is CRegionCopier::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C46500 | descriptive | `??_GCRegionCopier@@UAEPAXI@Z` | slot 1 of the vtable 0x012B7D58, whose slot 0 0x00C46360 is CRegionCopier::Visit. libpk has no PDB or RTTI; the class name is descriptive. |
| 0x00C46520 | descriptive | `??_GCRegionVisitor@@UAEPAXI@Z` | slot 1 of the vtable 0x012B7D50 (slot 0 _purecall), the abstract base of the region visitors: CRegionSnapshot's constructor 0x00C46400 stores the table |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 40 rows, none new.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

**Names still open at the link.** 10 row(s): the callers in this kit take the right name, and the row's own source still defines a made-up one. The name did not resolve before the kit either.
| row | who changes it | callers in this kit |
|---|---|---|
| 0x01210B36 | CX1 | 0x01210B36 |
| 0x012115DE | CX1 | 0x012115DE |
| 0x012116A1 | - | 0x012116A1 |
| 0x00C13620 | - | 0x00C12140 |
| 0x01212AF0 | CX1 | 0x01212AF0 |
| 0x01212B02 | CX1 | 0x01212B02 |
| 0x01212B14 | CX1 | 0x01212B14 |
| 0x01212B38 | CX1 | 0x01212B38 |
| 0x01213320 | CX1 | 0x01213320 |
| 0x01213F90 | CX1 | 0x01213F90 |

## Landing
- Queue subject: `land: seven libpk visitors, the bank release and the stream buffer rows take real names, 57 tracker moves (kit NE3_VIS_B)`
- Body: `Visitors of the script hosts, pooled resources, loading buffers, load log, region map and resource world; bank release, stream completion and ~CStreamBuffer. All names descriptive.`
