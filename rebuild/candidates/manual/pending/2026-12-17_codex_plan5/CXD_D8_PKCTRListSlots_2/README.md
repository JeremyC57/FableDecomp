# CXD_D8_PKCTRListSlots_2

Base: 184e8cd590ffecc720fd4e347b77c04ea5ee67d0

These 36 decisions for PLAN6 order 11 passed the pending checker. The unit spans 84 tracker records. The two slot groups keep each specialization together. The region map and its three related list records are handled separately.

The shared libpk/PKCTRList.h model has pending work on its visitor adapters and list declarations. Apply these template ports after reconciling those changes. No header edits or compiler results accompany these decisions. Each new spelling needs a descriptive line with the basis given in DECISIONS.tsv. No PDB or RTTI name was found.

## Type evidence

I checked the indicated slots in both the abstract and concrete tables against retail executable SHA-1 39fd416ba23a91a89713ec80c789f57ddb22e2c8. Each pair also shares the typed visitor at slot 10. These item types follow the owner evidence used for PKCTRIndexes, PKCTRVisitors and AmbientLists. The tables distinguish byte-identical functions that a body comparison alone cannot place. No earlier package already claims one of these target addresses.

| Item | Abstract | Concrete | Visitor | Owner evidence |
| --- | --- | --- | --- | --- |
| `struct CSoundResource` | 012b4190 | 012b7ce8 | 00c2b030 | CAmbientEmitter 00c44eb0 installs the table at +0x50. AcquireSounds 00c44ce0 adds CSoundResource pointers from the bank. |
| `struct CResourceEntry` | 012b41d0 | 012b51f0 | 00c2b0d0 | CResourceMap 00c372c0 owns this list at +0x10. Entry construction 00c364a0 registers the entry, and ReleaseEntry 00c2a5c0 checks the surviving count. |
| `struct CGridCursor` | 012b4210 | 012b4340 | 00c2b180 | Constructor 00c2a8c0 installs the list at +8. SendState 00c2a7a0 dispatches through +8 with 012b4178. Its adapter 00c2a470 takes CGridCursor* and binds CGridCursor::Update at 00c371c0. CGridCursor.h gives the struct type and float key at +4. |
| `class CSoundEmitter` | 012b44c8 | 012b4510 | 00c2c0d0 | Constructor 00c2bd90 builds this two-word index at +0x34. The emitter 00c37c90 registers here, and the 00c2c250 comparator reads the key at emitter +8 constructed at 00c38330. The class key follows all five siblings 00c2c050 through 00c2c090 at 012b44c8, 012b4510 and 012b4558. The type name is descriptive. |
| `class CAmbientEmitter` | 012b50f0 | 012b5138 | 00c368c0 | Resource entry constructor 00c364a0 installs 012b5180 at +0x14. Its destructor 00c36590 releases the entries through FreeAllocation 00c36290, which queries this list and deletes a CAmbientEmitter. |
| `class CAmbientSource` | 012b5298 | 012b52e0 | 00c38070 | Emitter constructor 00c37c90 installs 012b5328 at +0x28. CreateEntry 00c37990 creates the 0x68-byte object at 00c47340 and registers it here. The constructor starts CAmbientSource::CreateTriggers at 00c47050. |
| `class CAmbientEvent` | 012b7bc8 | 012b7ca0 | 00c45220 | 00c44eb0 builds this list at emitter +0x20 via 00c45660. 00c44ce0 models pending CAmbientEvent records here. |

## Decisions

The method names and signatures follow the declarations in libpk/PKCTRList.h. The owner's item type determines both the specialization and each item pointer type.

| Retail | Name | List slot | Target in implementation at +4 |
| --- | --- | --- | --- |
| 00c2ada0 | `?GetFirst@?$PKCTRList@UCSoundResource@@@@UAEPAUCSoundResource@@XZ` | 11 | 11 |
| 00c2adb0 | `?GetLast@?$PKCTRList@UCSoundResource@@@@UAEPAUCSoundResource@@XZ` | 12 | 12 |
| 00c2adc0 | `?GetItemByIndex@?$PKCTRList@UCSoundResource@@@@UAEPAUCSoundResource@@J@Z` | 13 | 9 |
| 00c2add0 | `?Reserve@?$PKCTRList@UCSoundResource@@@@UAEXJ@Z` | 14 | 4 |
| 00c2ade0 | `?GetCount@?$PKCTRList@UCSoundResource@@@@UAEJXZ` | 15 | 10 |
| 00c2aeb0 | `?GetFirst@?$PKCTRList@UCResourceEntry@@@@UAEPAUCResourceEntry@@XZ` | 11 | 11 |
| 00c2aec0 | `?GetLast@?$PKCTRList@UCResourceEntry@@@@UAEPAUCResourceEntry@@XZ` | 12 | 12 |
| 00c2aed0 | `?GetItemByIndex@?$PKCTRList@UCResourceEntry@@@@UAEPAUCResourceEntry@@J@Z` | 13 | 9 |
| 00c2aee0 | `?Reserve@?$PKCTRList@UCResourceEntry@@@@UAEXJ@Z` | 14 | 4 |
| 00c2aef0 | `?GetCount@?$PKCTRList@UCResourceEntry@@@@UAEJXZ` | 15 | 10 |
| 00c2afc0 | `?GetFirst@?$PKCTRList@UCGridCursor@@@@UAEPAUCGridCursor@@XZ` | 11 | 11 |
| 00c2afd0 | `?GetLast@?$PKCTRList@UCGridCursor@@@@UAEPAUCGridCursor@@XZ` | 12 | 12 |
| 00c2afe0 | `?GetItemByIndex@?$PKCTRList@UCGridCursor@@@@UAEPAUCGridCursor@@J@Z` | 13 | 9 |
| 00c2aff0 | `?Reserve@?$PKCTRList@UCGridCursor@@@@UAEXJ@Z` | 14 | 4 |
| 00c2b000 | `?GetCount@?$PKCTRList@UCGridCursor@@@@UAEJXZ` | 15 | 10 |
| 00c2c050 | `?GetFirst@?$PKCTRList@VCSoundEmitter@@@@UAEPAVCSoundEmitter@@XZ` | 11 | 11 |
| 00c2c060 | `?GetLast@?$PKCTRList@VCSoundEmitter@@@@UAEPAVCSoundEmitter@@XZ` | 12 | 12 |
| 00c2c070 | `?GetItemByIndex@?$PKCTRList@VCSoundEmitter@@@@UAEPAVCSoundEmitter@@J@Z` | 13 | 9 |
| 00c2c080 | `?Reserve@?$PKCTRList@VCSoundEmitter@@@@UAEXJ@Z` | 14 | 4 |
| 00c2c090 | `?GetCount@?$PKCTRList@VCSoundEmitter@@@@UAEJXZ` | 15 | 10 |
| 00c36840 | `?GetFirst@?$PKCTRList@VCAmbientEmitter@@@@UAEPAVCAmbientEmitter@@XZ` | 11 | 11 |
| 00c36850 | `?GetLast@?$PKCTRList@VCAmbientEmitter@@@@UAEPAVCAmbientEmitter@@XZ` | 12 | 12 |
| 00c36860 | `?GetItemByIndex@?$PKCTRList@VCAmbientEmitter@@@@UAEPAVCAmbientEmitter@@J@Z` | 13 | 9 |
| 00c36870 | `?Reserve@?$PKCTRList@VCAmbientEmitter@@@@UAEXJ@Z` | 14 | 4 |
| 00c36880 | `?GetCount@?$PKCTRList@VCAmbientEmitter@@@@UAEJXZ` | 15 | 10 |
| 00c37ff0 | `?GetFirst@?$PKCTRList@VCAmbientSource@@@@UAEPAVCAmbientSource@@XZ` | 11 | 11 |
| 00c38000 | `?GetLast@?$PKCTRList@VCAmbientSource@@@@UAEPAVCAmbientSource@@XZ` | 12 | 12 |
| 00c38010 | `?GetItemByIndex@?$PKCTRList@VCAmbientSource@@@@UAEPAVCAmbientSource@@J@Z` | 13 | 9 |
| 00c38020 | `?Reserve@?$PKCTRList@VCAmbientSource@@@@UAEXJ@Z` | 14 | 4 |
| 00c38030 | `?GetCount@?$PKCTRList@VCAmbientSource@@@@UAEJXZ` | 15 | 10 |
| 00c451a0 | `?GetFirst@?$PKCTRList@VCAmbientEvent@@@@UAEPAVCAmbientEvent@@XZ` | 11 | 11 |
| 00c451b0 | `?GetLast@?$PKCTRList@VCAmbientEvent@@@@UAEPAVCAmbientEvent@@XZ` | 12 | 12 |
| 00c451c0 | `?GetItemByIndex@?$PKCTRList@VCAmbientEvent@@@@UAEPAVCAmbientEvent@@J@Z` | 13 | 9 |
| 00c451d0 | `?Reserve@?$PKCTRList@VCAmbientEvent@@@@UAEXJ@Z` | 14 | 4 |
| 00c451e0 | `?GetCount@?$PKCTRList@VCAmbientEvent@@@@UAEJXZ` | 15 | 10 |

## Event destructor

At 00c2cd90 keep the registered virtual PKCTRList<CEvent> destructor. The deleting thunk 00c2cfc0 still calls it under the landscape proxy spelling. The registry cites the event container cleanup in 012139e3. Review the related 01213a29 and 01213a80 rows. Reuse the existing descriptive entry for this name.

No rows in this group were left unresolved.
