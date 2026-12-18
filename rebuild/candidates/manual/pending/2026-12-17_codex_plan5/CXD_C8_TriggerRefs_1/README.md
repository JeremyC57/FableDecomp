# CXD_C8_TriggerRefs_1

Base: ba029e26313eaf0b70acb744ba082ee798e1d442

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 27 proposed names. No earlier source patch is included.


**Changed proposals**

- 00c11950. The current target differs from the previous CSOUNDEVENT_LANDED leaf. The method changes from ResumeWaitingEvents to ResumeEventsForSample. The supporting evidence is listed below. Recheck all callers before implementation.

## Original review

Twenty-seven decisions across 37 records including six dependent unwinds and four unresolved parents. Pending check passed against 204 ledger lines. Kit reservation check passed. Three of the 54 addresses in the wider scan are parked D4 deleting wrappers. No edits, builds, header claims or measured moves.

## Evidence

The numerical trigger constructor, two packed type changes and dispatcher lookup follow libpk/CBankProcessor.h and libpk/CItem.h. BankLists identifies the bank and system dispatchers by the two GetScope paths. The relanded 00c11950 now binds CSoundEvent::ResumeAfterData. That callee, the sample from the buffer completion path and the typed WaitingForData lookup are the basis for this decision. The earlier port predates that body.

The retail engine table at 012b2748 binds StopEmitterEvents at slot 20 and StopEventsWithUserData at slot 21 in libpk/CSoundEventManager.h. Both event loops compare their own keys. Their separate pooled-resource searches at 00c21fa0 and 00c21ff0 both install 012b3848 and compare +40h. CPooledResource holds CPKVoiceParams at +24h and EmitterId is at +1ch within it. The second query name describes the calling operation. Preserve the shared +40h comparison even on the user-data path.

Bank release calls 00c22260 on the manager's event set, passing its bank pointer. The set's LoadingBuffers collection at +2e8h runs the 012b3858 visitor. A matching sample loses one reference and the buffer's sample pointer is cleared. The CSampleRef destructor is separately bound at 00c25ca0. The caller then uses 00c21f50 to deactivate each matching pooled resource and clear its +20h bank pointer. Coordinate CStreamSoundBank and CScriptHost views of the bank key before porting.

## Dependencies

- Coordinate visitors with parked D4 wrappers 00c242b0, 00c242d0 and 00c242f0 and the multi-address T destructor issue. The two distinct tables 012b3840 and 012b3848 currently share CFileVisitor. Keep both and all three factory sites together.
- Keep UpdatePlaybacks at 00c11f50 pending truth-owned 0121167d. Do not repeat g30 at 00c12cd0 or g12 at 00c12d50. Slot 15 is PlayEvent(LHA::CDriver*,float,const LHA::CEventPlayOptions&) per the shared engine header. The existing 00c11230 declaration and 00c12940 argument types must be reconciled with their shared sample and driver models.
- Retain the CSOUNDEVENT_WINDOW hold on 00c222d0 pending a shared owner proof. The body doubles one count and constructs tables with integer capacities, as in the three-long libpk/CSoundEventSet.h branch. The manager at 00c11d00 still binds three floats. Coordinate that proof with HandlePool. The 00c12140 and 00c1c110 callers are identified in SoundSystem. No PDB / RTTI name found for the private methods. Insufficient naming evidence for proven spellings.

## Additional address references

- 00c10140  `?FindItem@CItemDispatcher@@QAEPAUCItem@@J@Z`  
  one-source:libpk/CItem.h and 00c1ee60. The shared declaration and existing self agree. Type zero of the scoped lookup calls this id-keyed slot 17 wrapper on the first list.
- 00c10cd0  `?AssignPendingItems@CSoundEventManager@@QAEXXZ`  
  one-source:libpk/CSoundEventManager.h and 00c11f50. After updating the playbacks, allocates available physical slots to waiting events and retries the placed items. Also called after an event stop at 00c11330.
- 00c1ee60  `??0CEventTriggerRef@@QAE@PAUCItemDispatcher@@J@Z`  
  one-source:libpk/CBankProcessor.h and 00c2e4d0. The bank processor constructs a trigger reference with a dispatcher and numeric key. Calls FindItem or creates and attaches a CKeyedItem.
- 00c1f380  `?SetVariant2@CEventTriggerRef@@QAEXXZ`  
  one-source:libpk/CBankProcessor.h and 00c1f4e0. InsertDriver binds this shared declaration. Sets the variant byte of the packed factory type to 2 and rebuilds only if needed.
- 00c1f3c0  `?SetFamily2@CEventTriggerRef@@QAEXXZ`  
  one-source:libpk/CBankProcessor.h and 00c1f4e0. The other InsertDriver failure path sets the family byte of the packed type to 2. Matches the shared trigger declaration.
- 00c21ee0  `?FindWaitingForData@CSoundEventSet@@QAEPAVCSoundEvent@@PAUCSample@@@Z`  
  one-source:libpk/CSoundEventSet.h and 00c11950. Shared declaration and self agree. Looks up the sample pointer through WaitingForData at +108h for the event resume loop.
- 00c21f00  `?Visit@CReleaseBankSamplesVisitor@@UAEXPAUCStreamBuffer@@@Z`  
  one-source:00c22260 and libpk/CStreamBuffer.h. Slot 0 of 012b3858 checks the stream buffer sample and its owner at +4 against the bank, then calls 00c26060 on the buffer.
- 00c22240  `??0CReleaseBankSamplesVisitor@@QAE@PAVCScriptHost@@@Z`  
  one-source:00c12140 and 00c22260. Constructs a visitor with table 012b3858 and the bank supplied by the teardown routine as its only member.
- 00c22d90  `?Visit@CFindBankResourceVisitor@@UAEXPAVCPooledResource@@@Z`  
  one-source:libpk/CPooledResource.h and 00c21f50. Slot 0 of 012b3840 compares the bank at resource +20h with the visitor key and stores a matching pointer at visitor +4.
- 00c22dd0  `?Visit@CFindEmitterResourceVisitor@@UAEXPAVCPooledResource@@@Z`  
  one-source:libpk/CPKVoiceParams.h and 00c266e0. Slot 0 of 012b3848 compares resource +40h. The voice parameters start at +24h and EmitterId is at +1ch within them.
- 00c22df0  `??1CFindBankResourceVisitor@@UAE@XZ`  
  one-source:012b3840 and 00c242b0. The deleting wrapper for the bank visitor calls this teardown, restoring the abstract pooled-resource visitor table at 012b3804.
- 00c22e00  `??_GCPooledResourceVisitor@@UAEPAXI@Z`  
  compiler. Second slot of 012b3804 restores that table and conditionally frees storage.
- 00c22e20  `??1CFindEmitterResourceVisitor@@UAE@XZ`  
  one-source:012b3848 and 00c242d0. The deleting wrapper for the emitter visitor calls this teardown, which restores 012b3804 like its bank sibling.
- 00c22e50  `??1CReleaseBankSamplesVisitor@@UAE@XZ`  
  one-source:012b3858 and 00c242f0. Deleting wrapper calls this teardown, which restores the abstract stream buffer visitor table at 012b380c.
- 00c22e60  `??_GCStreamBufferVisitor@@UAEPAXI@Z`  
  compiler. Second slot of 012b380c restores that table and conditionally frees storage.
- 00c26060  `?ReleaseSample@CStreamBuffer@@QAEXXZ`  
  one-source:00c21f00 and libpk/CStreamBuffer.h. The LoadingBuffers visitor calls this on a buffer whose sample belongs to the requested bank. Releases the first pointer through 00c1ea40 and nulls it.
- 012b3804  `??_7CPooledResourceVisitor@@6B@`  
  one-source:00c22df0 and 00c22e20. Restored by both resource search visitors. The two slots are purecall and 00c22e00.
- 012b380c  `??_7CStreamBufferVisitor@@6B@`  
  one-source:00c22e50 and 00c22e60. Abstract table restored by the loading buffer visitor. The slots are purecall and 00c22e60.
