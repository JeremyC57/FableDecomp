# CXD_D8_PKCTRListSlots_1

Base: 184e8cd590ffecc720fd4e347b77c04ea5ee67d0

These 40 decisions for PLAN6 order 11 passed the pending checker. The unit spans 84 tracker records. The two slot groups keep each specialization together. The region map and its three related list records are handled separately.

The shared libpk/PKCTRList.h model has pending work on its visitor adapters and list declarations. Apply these template ports after reconciling those changes. No header edits or compiler results accompany these decisions. Each new spelling needs a descriptive line with the basis given in DECISIONS.tsv. No PDB or RTTI name was found.

## Type evidence

I checked the indicated slots in both the abstract and concrete tables against retail executable SHA-1 39fd416ba23a91a89713ec80c789f57ddb22e2c8. Each pair also shares the typed visitor at slot 10. These item types follow the owner evidence used for PKCTRIndexes, PKCTRVisitors and AmbientLists. The tables distinguish byte-identical functions that a body comparison alone cannot place. No earlier package already claims one of these target addresses.

| Item | Abstract | Concrete | Visitor | Owner evidence |
| --- | --- | --- | --- | --- |
| `class CScriptHost` | 012b1c00 | 012b1c98 | 00c0a3b0 | CSoundSystem 00c094a0 installs the registry at +4. The bank constructor 00c0edf0 adds this CScriptHost to its owner at +4 through slot 9. |
| `struct CQueuedEvent` | 012b22c8 | 012b23a0 | 00c0f8e0 | CScriptHost 00c0edf0 installs this list at +0x60. QueueEvent 00c0e9e0 adds 12-byte CQueuedEvent records, and GetQueuedEvent 00c0e6b0 retrieves one by type. |
| `class CPooledResource` | 012b3938 | 012b3ec8 | 00c24320 | CSoundEventSet constructs this list at 00c222d0. Activate 00c26560 inserts a CPooledResource, indexed by GetIndexSlot 00c26740. |
| `class CSoundControl` | 012b3978 | 012b3f10 | 00c243d0 | CSoundEventSet.h places this table at +0xd8. CSoundEvent 00c21c20 and CSoundEventGroup 00c29f70 both use that index. CSoundControl describes their shared slot getter. |
| `struct CSoundEvent` | 012b39b8 | 012b3ac8 | 00c24480 | CSoundEventSet 00c222d0 uses this list for three event queues. Initialise 00c21c20 adds the event to +0x198. Slot 1 orders the Priority at event +0x14. |
| `struct CSoundEventEntry` | 012b39f8 | 012b3b58 | 00c24940 | FindEntry 00c21eb0 gets the first CSoundEventEntry at set +0x228 and compares its +0x1c key against the supplied limit. Constructor 00c222d0 builds the queue. |
| `struct CStreamBuffer` | 012b3a38 | 012b38f0 | 00c24b40 | CStreamBuffer::Attach 00c262e0 adds the buffer to CSoundEventSet::LoadingBuffers at +0x2e8. ApplyFilter 00c22260 visits this list through slot 10. |

## Decisions

The method names and signatures follow the declarations in libpk/PKCTRList.h. The owner's item type determines both the specialization and each item pointer type.

| Retail | Name | List slot | Target in implementation at +4 |
| --- | --- | --- | --- |
| 00c09ec0 | `?GetFirst@?$PKCTRList@VCScriptHost@@@@UAEPAVCScriptHost@@XZ` | 11 | 11 |
| 00c09ed0 | `?GetLast@?$PKCTRList@VCScriptHost@@@@UAEPAVCScriptHost@@XZ` | 12 | 12 |
| 00c09ee0 | `?GetItemByIndex@?$PKCTRList@VCScriptHost@@@@UAEPAVCScriptHost@@J@Z` | 13 | 9 |
| 00c09ef0 | `?Reserve@?$PKCTRList@VCScriptHost@@@@UAEXJ@Z` | 14 | 4 |
| 00c09f00 | `?GetCount@?$PKCTRList@VCScriptHost@@@@UAEJXZ` | 15 | 10 |
| 00c0f330 | `?GetFirst@?$PKCTRList@UCQueuedEvent@@@@UAEPAUCQueuedEvent@@XZ` | 11 | 11 |
| 00c0f340 | `?GetLast@?$PKCTRList@UCQueuedEvent@@@@UAEPAUCQueuedEvent@@XZ` | 12 | 12 |
| 00c0f350 | `?GetItemByIndex@?$PKCTRList@UCQueuedEvent@@@@UAEPAUCQueuedEvent@@J@Z` | 13 | 9 |
| 00c0f360 | `?Reserve@?$PKCTRList@UCQueuedEvent@@@@UAEXJ@Z` | 14 | 4 |
| 00c0f370 | `?GetCount@?$PKCTRList@UCQueuedEvent@@@@UAEJXZ` | 15 | 10 |
| 00c22f40 | `?MorphToArray@?$PKCTRList@UCStreamBuffer@@@@UAEXXZ` | 5 | 2 |
| 00c22f50 | `?MorphToTree@?$PKCTRList@UCStreamBuffer@@@@UAEXXZ` | 6 | 3 |
| 00c22f60 | `?Find@?$PKCTRList@UCStreamBuffer@@@@UAEPAUCStreamBuffer@@PBU2@@Z` | 7 | 7 |
| 00c22f80 | `?Remove@?$PKCTRList@UCStreamBuffer@@@@UAEXPAUCStreamBuffer@@@Z` | 8 | 6 |
| 00c22fa0 | `?Add@?$PKCTRList@UCStreamBuffer@@@@UAEXPAUCStreamBuffer@@@Z` | 9 | 5 |
| 00c22fc0 | `?GetFirst@?$PKCTRList@UCStreamBuffer@@@@UAEPAUCStreamBuffer@@XZ` | 11 | 11 |
| 00c22fd0 | `?GetLast@?$PKCTRList@UCStreamBuffer@@@@UAEPAUCStreamBuffer@@XZ` | 12 | 12 |
| 00c22fe0 | `?GetItemByIndex@?$PKCTRList@UCStreamBuffer@@@@UAEPAUCStreamBuffer@@J@Z` | 13 | 9 |
| 00c22ff0 | `?Reserve@?$PKCTRList@UCStreamBuffer@@@@UAEXJ@Z` | 14 | 4 |
| 00c23000 | `?GetCount@?$PKCTRList@UCStreamBuffer@@@@UAEJXZ` | 15 | 10 |
| 00c235d0 | `?GetFirst@?$PKCTRList@VCPooledResource@@@@UAEPAVCPooledResource@@XZ` | 11 | 11 |
| 00c235e0 | `?GetLast@?$PKCTRList@VCPooledResource@@@@UAEPAVCPooledResource@@XZ` | 12 | 12 |
| 00c235f0 | `?GetItemByIndex@?$PKCTRList@VCPooledResource@@@@UAEPAVCPooledResource@@J@Z` | 13 | 9 |
| 00c23600 | `?Reserve@?$PKCTRList@VCPooledResource@@@@UAEXJ@Z` | 14 | 4 |
| 00c23610 | `?GetCount@?$PKCTRList@VCPooledResource@@@@UAEJXZ` | 15 | 10 |
| 00c236e0 | `?GetFirst@?$PKCTRList@VCSoundControl@@@@UAEPAVCSoundControl@@XZ` | 11 | 11 |
| 00c236f0 | `?GetLast@?$PKCTRList@VCSoundControl@@@@UAEPAVCSoundControl@@XZ` | 12 | 12 |
| 00c23700 | `?GetItemByIndex@?$PKCTRList@VCSoundControl@@@@UAEPAVCSoundControl@@J@Z` | 13 | 9 |
| 00c23710 | `?Reserve@?$PKCTRList@VCSoundControl@@@@UAEXJ@Z` | 14 | 4 |
| 00c23720 | `?GetCount@?$PKCTRList@VCSoundControl@@@@UAEJXZ` | 15 | 10 |
| 00c237f0 | `?GetFirst@?$PKCTRList@UCSoundEvent@@@@UAEPAUCSoundEvent@@XZ` | 11 | 11 |
| 00c23800 | `?GetLast@?$PKCTRList@UCSoundEvent@@@@UAEPAUCSoundEvent@@XZ` | 12 | 12 |
| 00c23810 | `?GetItemByIndex@?$PKCTRList@UCSoundEvent@@@@UAEPAUCSoundEvent@@J@Z` | 13 | 9 |
| 00c23820 | `?Reserve@?$PKCTRList@UCSoundEvent@@@@UAEXJ@Z` | 14 | 4 |
| 00c23830 | `?GetCount@?$PKCTRList@UCSoundEvent@@@@UAEJXZ` | 15 | 10 |
| 00c23900 | `?GetFirst@?$PKCTRList@UCSoundEventEntry@@@@UAEPAUCSoundEventEntry@@XZ` | 11 | 11 |
| 00c23910 | `?GetLast@?$PKCTRList@UCSoundEventEntry@@@@UAEPAUCSoundEventEntry@@XZ` | 12 | 12 |
| 00c23920 | `?GetItemByIndex@?$PKCTRList@UCSoundEventEntry@@@@UAEPAUCSoundEventEntry@@J@Z` | 13 | 9 |
| 00c23930 | `?Reserve@?$PKCTRList@UCSoundEventEntry@@@@UAEXJ@Z` | 14 | 4 |
| 00c23940 | `?GetCount@?$PKCTRList@UCSoundEventEntry@@@@UAEJXZ` | 15 | 10 |

## LEFT

Five rows use the abstract table at 012b2248. Constructor 00c0edf0 installs 012b2560 at host +0x38 and the comparator 00c0fc90 reads +0x28 of each item. CScriptHost.h still marks the list opaque. Neither offset identifies the item type, so the five specializations remain open.

## Later evidence in this run

The counts above describe the original screening. The following LEFT entries have newer evidence. Use the listed folder for each current disposition.

- 00c0f110, 00c0f120, 00c0f130, 00c0f140, 00c0f150  CX_D8_BufferedSampleList_1 (local gate passed).
