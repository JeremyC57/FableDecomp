# CX_D8_PKCTRIndexes_1

Base: d120534d9764b07adeed875296f7c6ebdc8af543

## Evidence

| Address | Name | Basis | Evidence |
| --- | --- | --- | --- |
| 00c0f680 | `CDriverSampleComparator::LessBySampleThenAddress` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 1 at 012b2350 and 012b2488 compares unsigned keys and breaks ties by address. CScriptHost.h places the driver list at +0x50. CCustomDriver.h puts its sample pointer at driver +4. The list looks up drivers by sample. |
| 00c15540 | `CEventIndex::TransferAllFrom` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 16 at 012b28d8 and 012b2968 reserves the combined count and moves each item using list slots 11, 8 and 9. PKCDeferredBank 00c14e40 builds this index at +0x40. The forwarded methods in slots 11 to 15 match the CEvent table 012b2848. |
| 00c23220 | `CBusyBufferList::LessByUsersThenAddress` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 1 at 012b38a8 and 012b3e38 compares unsigned keys and breaks ties by address. CSoundEventSet.h places BusyBuffers at +0x2b8. CStreamBuffer.h identifies the +0x10 word as the number of users. |
| 00c24480 | `PKCTRList<CSoundEvent>::ForEach` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 10 at 012b3ac8 and 012b3cd0 wraps the typed visitor and passes it to implementation slot 13. CSoundEventSet 00c222d0 uses this list for three event queues. Initialise 00c21c20 adds the event to +0x198. Slot 1 orders the Priority at event +0x14. |
| 00c24570 | `CEventPriorityList::TransferAllFrom` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 16 at 012b3ac8 and 012b3cd0 reserves the combined count and moves each item using list slots 11, 8 and 9. CSoundEventSet 00c222d0 uses this list for three event queues. Initialise 00c21c20 adds the event to +0x198. Slot 1 orders the Priority at event +0x14. |
| 00c24620 | `CEventPriorityList::LessByPriorityThenAddress` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 1 at 012b3ac8 and 012b3cd0 compares unsigned keys and breaks ties by address. CSoundEventSet 00c222d0 uses this list for three event queues. Initialise 00c21c20 adds the event to +0x198. Slot 1 orders the Priority at event +0x14. |
| 00c246d0 | `CListeningEventList::TransferAllFrom` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 16 at 012b3b10 and 012b3d18 reserves the combined count and moves each item using list slots 11, 8 and 9. CSoundEventSet.h places ListeningEvents at +0x1c8. Initialise 00c21c20 adds the event there, with CSampleRef at +0x18 compared by 00c24760. |
| 00c24830 | `CSoundEventEntryQueue::TransferAllFrom` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 16 at 012b3b58 and 012b3d60 reserves the combined count and moves each item using list slots 11, 8 and 9. FindEntry 00c21eb0 gets the first CSoundEventEntry at set +0x228 and compares its +0x1c key against the supplied limit. Constructor 00c222d0 builds the queue. |
| 00c248e0 | `CSoundEventEntryQueue::LessByEntryKeyThenAddress` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 1 at 012b3b58 and 012b3d60 compares unsigned keys and breaks ties by address. FindEntry 00c21eb0 gets the first CSoundEventEntry at set +0x228 and compares its +0x1c key against the supplied limit. Constructor 00c222d0 builds the queue. |
| 00c24940 | `PKCTRList<CSoundEventEntry>::ForEach` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 10 at 012b3b58 and 012b3d60 wraps the typed visitor and passes it to implementation slot 13. FindEntry 00c21eb0 gets the first CSoundEventEntry at set +0x228 and compares its +0x1c key against the supplied limit. Constructor 00c222d0 builds the queue. |
| 00c24a30 | `CCachedBufferList::TransferAllFrom` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 16 at 012b3ba8 and 012b3da8 reserves the combined count and moves each item using list slots 11, 8 and 9. CSoundEventSet.h models CachedBuffers at +0x258. Constructor 00c222d0 installs this list there and CStreamBuffer::Release 00c26390 removes the buffer. |
| 00c24c80 | `CPooledResourceList::TransferAllFrom` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 16 at 012b3bf8 and 012b3ec8 reserves the combined count and moves each item using list slots 11, 8 and 9. CSoundEventSet.h types the first list as PKCTRList<CPooledResource>. Activate 00c26560 inserts into it, with GetIndexSlot 00c26740 supplying the key. |
| 00c24de0 | `CSoundControlList::TransferAllFrom` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 16 at 012b3c40 and 012b3f10 reserves the combined count and moves each item using list slots 11, 8 and 9. At set +0xd8, CSoundEvent 00c21c20 and CSoundEventGroup 00c29f70 insert into the same list. CSoundControl describes the shared slot getter used by the comparator 00c24e70. |
| 00c24f40 | `CEventSampleList::TransferAllFrom` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 16 at 012b3c88 and 012b3f58 reserves the combined count and moves each item using list slots 11, 8 and 9. CSoundEventSet.h places WaitingForData at +0x108, built at 00c222d0. The comparator uses the sample pointer at event +0x18 and StopWaitingForData 00c20920 removes the event. |
| 00c24ff0 | `CEventSampleList::LessBySampleThenAddress` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 1 at 012b3c88 and 012b3f58 compares unsigned keys and breaks ties by address. CSoundEventSet.h places WaitingForData at +0x108, built at 00c222d0. The comparator uses the sample pointer at event +0x18 and StopWaitingForData 00c20920 removes the event. |
| 00c2b270 | `CResourceSoundList::TransferAllFrom` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 16 at 012b4268 and 012b4388 reserves the combined count and moves each item using list slots 11, 8 and 9. Registry constructor 00c2a8c0 installs the table at +0x38. Slots 10 to 15 match 012b7ce8, used at 00c44ce0 for CSoundResource pointers returned by the bank. |
| 00c2b3d0 | `CResourceKeyIndex::TransferAllFrom` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 16 at 012b42b0 and 012b43d0 reserves the combined count and moves each item using list slots 11, 8 and 9. Registry constructor 00c2a8c0 installs this index at +0x68. SetEntryValue 00c2a300 looks up an entry by key here and writes its +0x160 value. |
| 00c2b530 | `CResourceOwnerIndex::TransferAllFrom` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 16 at 012b42f8 and 012b4418 reserves the combined count and moves each item using list slots 11, 8 and 9. Registry constructor 00c2a8c0 installs this index at +0x98. ReleaseOwnerEntries 00c2a640 repeatedly finds and releases the entries for one owner. |
| 00c2b5e0 | `CResourceOwnerIndex::LessByOwnerThenAddress` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 1 at 012b42f8 and 012b4418 compares unsigned keys and breaks ties by address. Registry constructor 00c2a8c0 installs this index at +0x98. ReleaseOwnerEntries 00c2a640 repeatedly finds and releases the entries for one owner. |
| 00c2fee0 | `CRecordList<SSampleHeader>::TransferAllFrom` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 16 at 012b4a70 and 012b4b48 reserves the combined count and moves each item using list slots 11, 8 and 9. CBankData 00c2eed0 builds the sample list at +0 through 00c304f0. AddSamples 00c2e270 iterates the SSampleHeader records with slots 13 and 15. |
| 00c30030 | `CRecordList<SDriverRecord>::TransferAllFrom` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 16 at 012b4ab8 and 012b4b90 reserves the combined count and moves each item using list slots 11, 8 and 9. CBankData 00c2eed0 builds the driver list at +0x10 through 00c305e0. AddDrivers 00c2e480 iterates its SDriverRecord records. |
| 00c30d50 | `CLoadMessageComparator::LessBySequenceThenAddress` | `string:0x012B1D14 "d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h"` | Slot 1 at 012b4c78 and 012b4cc0 compares unsigned keys and breaks ties by address. CScriptHost.h places Sequence at +8 in CLoadMessage. The log constructor 00c308f0 and message insertion 00c307e0 use this list. |

## Scope and ownership

The 22 decisions cover 13 transfers, seven comparisons and two visitor calls within the PKCTRList module. All 22 class or method names are descriptive. Retail's PKCTRList.h path at 0x012B1D14 identifies the module. The evidence table ties each target to two vftable slots checked against the owner's executable. The path itself does not prove the names.

The Codex queue assigns these records to route D. All 22 edited sources are reserved. The two unwind rows 01212fd0 and 01213050 include the sources at 00c24480 and 00c24940, respectively. They keep their parent's symbol and their existing address sets per PLAN5 §0.4. OPTION_S.tsv records these relationships. The kit leaves the separate PKCTRList<> owner unit untouched.

The prior pass 33 placeholders were replaced with names based on list behavior and item type. Each ForEach specialization uses the shared list header and retains the original local parameter adapter, preserving the emitted copies. The two functions and their cleanup rows carry LEAFEQ entries for the local EH labels. None of the targets has a relocation table binding at the base. The self records carry the spellings, and RENAMED.tsv lists the old symbols for the residual scan.

Unlisted rows: 01212fd0 and 01213050 are reserved addresses outside the physical row list. Both are unchanged includers of the reserved parent sources. No other lane or pending kit claims them.

Header claims: none. No test, file path or header changes. LEFT.tsv has no entries.

## Checks

- The pending decision check passed for 22 decisions. Searches under rebuild/src and rebuild/tests found the old tokens in the 22 sources only.
- The branch tools checked all 24 objects against HEAD, including the two unchanged includers. Whole-object equality passed for all 24, along with the four additional EH leaf checks.
- Strict regrade gave 20 MATCH and 4 RELOCATION_MATCH results. All 24 behavior tests passed.
- The preflight census found no outside definitions or references for the 22 new spellings across 491 candidate objects.
- The stock landing gate carried both includers, found no flag differences between them and their parents, and added no header warnings or placeholder identifiers. The two existing catalog-only /EHsc flags remain. No header changed, so header equivalence checking was unnecessary.
- The gate confirmed 24 of 24 strict regrades with passing tests. It verified 20 objects by OBJEQ_RENAME and the two visitors and two cleanup rows by LEAFEQ. Each of those four leaf comparisons covered 76 bytes and five relocations.
- Pass 33 rejected 00c24480 and 00c24940 for one gained reachable, unequal pick-any copy each. These specializations retain the original CParam_012b3abc and CParam_012b3ba0 adapters. The new comparison against HEAD found 14 NOADDR entries, zero gained NEQ copies and zero gained no-home copies. The 11 earlier placeholder refusals now have descriptive names tied to the list operations above.
- All four objects that emit vftables retained their HEAD verdict. For both the parent and cleanup objects, vtgate2 still reports GATE2 BAD because it cannot locate the retail vftable for the corresponding CParam adapter. The gate accepted the unchanged results without a VT_ACCEPT exception. The retail identities of those adapter tables remain unresolved.
- Step 6b found no strong-definition clashes, changed selections or outside definitions of the new selves. The owner link succeeded with no duplicate definitions. The HEAD comparison had two duplicate parent definitions from the cleanup objects.
- The residual binder and orphan checks were clear. The multi-target binding count stayed at 43, and no self address set widened. The gate reproduced all 24 expected moves, with 22 from standin to agree_descriptive and two from standin to agree_std. No other address gained a spelling, no split appeared and no agreement regressed.

The stock gate finished in 655 seconds. Its full output is in `logs/gate.log`.

```
KIT_CX_D8_PKCTRINDEXES_1_GATES_PASS
```

## Landing

Queue subject: `land: Name libpk list transfers, comparisons and sound event visitors (Codex kit CX_D8_PKCTRIndexes_1)`

Body: Name 13 transfer methods, seven comparison functions and two sound event visitors. Keep the visitor parameter adapters and update both cleanup records with their parent symbols. The 24 owners pass strict grading and behavior tests, yielding 22 descriptive and two standard agreements without header or relocation binding edits.
