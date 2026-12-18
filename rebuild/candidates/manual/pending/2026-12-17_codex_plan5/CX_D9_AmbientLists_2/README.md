# CX_D9_AmbientLists_2

Base: 961bce656300107fc4796507accfbd8c008f42f7

## Scope

These four ambient lists cover 20 assigned stand-ins. The thirteen list methods become agree_descriptive and the seven existing unwind records become agree_std. Thirteen parent files change. The existing cleanup wrappers keep their parent links under Option S. No source path, calling convention at a call site or relocation table entry changes.

Header claims: none. The list declarations use libpk/PKCTRList.h.

Unlisted rows: 01215400, 01215420, 01215440, 012156d0, 012156f0, 01215710, 01215730.

LEFT: none. The separate region-index unit is outside this kit.

## Naming evidence

The retail table slots and the list construction sites identify element types. The names describe those operations. Six comparator methods now use the const virtual signature from the list interface. Two former static order helpers take the established IsLess spelling. The four unkeyed key tests are the diagnostic methods in slots 2 and 3. Earlier placeholder transfer targets are replaced by the concrete list types.

| Address | Name | Evidence |
|---|---|---|
| 00c45220 | `PKCTRList<CAmbientEvent>::ForEach` | Slot 10 at 012b7ca0 wraps the visitor in a stack adapter and calls implementation slot 13, the ForEach pair in libpk/PKCTRList.h. 00c44eb0 builds this list at emitter +0x20 via 00c45660. 00c44ce0 models pending CAmbientEvent records here. |
| 00c452f0 | `CAmbientEventList::TransferAllFrom` | Slot 16 at 012b7ca0 reserves the combined count, drains the source through slots 11 and 8 and adds each item through slot 9. 00c44eb0 builds this list at emitter +0x20 via 00c45660. 00c44ce0 models pending CAmbientEvent records here. |
| 00c453a0 | `CAmbientEventList::IsLess` | Slot 1 at 012b7ca0 orders the unsigned schedule time at +4, breaking ties by pointer. 00c44eb0 builds this list at emitter +0x20 via 00c45660. 00c44ce0 models pending CAmbientEvent records here. In libpk/PKCTRList.h, CTypedListBase slot 1 declares virtual int IsLess(const void*, const void*) const. The retail function consumes two pointers and returns a full EAX. |
| 00c45440 | `CAmbientSoundList::TransferAllFrom` | Slot 16 at 012b7ce8 reserves the combined count, drains the source through slots 11 and 8 and adds each item through slot 9. 00c44eb0 installs this table at emitter +0x50. 00c44ce0 adds CSoundResource pointers returned by the bank. |
| 00c454e0 | `CAmbientSoundList::IsKeyEqual` | Unkeyed list slot 2 at 012b7ce8 logs PKCTRList.h line 39 at 012b1cdc, breaks and returns zero. 00c44eb0 installs this table at emitter +0x50. 00c44ce0 adds CSoundResource pointers returned by the bank. In libpk/PKCTRList.h, CTypedListBase slot 2 declares virtual int IsKeyEqual(const void*, const void*) const. The retail function consumes two pointers and returns a full EAX. |
| 00c45590 | `CAmbientSoundList::IsKeyLess` | Unkeyed list slot 3 at 012b7ce8 logs PKCTRList.h line 44 at 012b1cdc, breaks and returns zero. 00c44eb0 installs this table at emitter +0x50. 00c44ce0 adds CSoundResource pointers returned by the bank. In libpk/PKCTRList.h, CTypedListBase slot 3 declares virtual int IsKeyLess(const void*, const void*) const. The retail function consumes two pointers and returns a full EAX. |
| 00c47830 | `PKCTRList<CAmbientTrigger>::ForEach` | Slot 10 at 012b7f88 wraps the visitor in a stack adapter and calls implementation slot 13, the ForEach pair in libpk/PKCTRList.h. 00c47340 creates this list at source +8. 00c47050 constructs and schedules CAmbientTrigger records here. |
| 00c478e0 | `PKCTRList<CAmbientChannel>::ForEach` | Slot 10 at 012b7fd0 wraps the visitor in a stack adapter and calls implementation slot 13, the ForEach pair in libpk/PKCTRList.h. 00c47340 creates this list at source +0x38. 00c470e0 adds CAmbientChannel records here. |
| 00c479a0 | `CAmbientTriggerList::TransferAllFrom` | Slot 16 at 012b7f88 reserves the combined count, drains the source through slots 11 and 8 and adds each item through slot 9. 00c47340 creates this list at source +8. 00c47050 constructs and schedules CAmbientTrigger records here. |
| 00c47a50 | `CAmbientTriggerList::IsLess` | Slot 1 at 012b7f88 orders the unsigned schedule time at +4, breaking ties by pointer. 00c47340 creates this list at source +8. 00c47050 constructs and schedules CAmbientTrigger records here. In libpk/PKCTRList.h, CTypedListBase slot 1 declares virtual int IsLess(const void*, const void*) const. The retail function consumes two pointers and returns a full EAX. |
| 00c47af0 | `CAmbientChannelList::TransferAllFrom` | Slot 16 at 012b7fd0 reserves the combined count, drains the source through slots 11 and 8 and adds each item through slot 9. 00c47340 creates this list at source +0x38. 00c470e0 adds CAmbientChannel records here. |
| 00c47b90 | `CAmbientChannelList::IsKeyEqual` | Unkeyed list slot 2 at 012b7fd0 logs PKCTRList.h line 39 at 012b1cdc, breaks and returns zero. 00c47340 creates this list at source +0x38. 00c470e0 adds CAmbientChannel records here. In libpk/PKCTRList.h, CTypedListBase slot 2 declares virtual int IsKeyEqual(const void*, const void*) const. The retail function consumes two pointers and returns a full EAX. |
| 00c47c40 | `CAmbientChannelList::IsKeyLess` | Unkeyed list slot 3 at 012b7fd0 logs PKCTRList.h line 44 at 012b1cdc, breaks and returns zero. 00c47340 creates this list at source +0x38. 00c470e0 adds CAmbientChannel records here. In libpk/PKCTRList.h, CTypedListBase slot 3 declares virtual int IsKeyLess(const void*, const void*) const. The retail function consumes two pointers and returns a full EAX. |

## Proof

All 20 objects passed whole-object equality, including the seven cleanup blocks compiled with the corresponding parent at the identical path. The additional 14 leaf comparisons use each renamed method and the associated exception section. Strict header and leaf checks passed for 16 owners with six MATCH and ten RELOCATION_MATCH results. Four owners with inherited CString warnings passed RELOCATION_MATCH under HDR_AS_HEAD. All 20 behavior tests passed. Their class declarations are byte-identical to the original source. No new warnings are requested.

The prior g21/g13 holds at 00c45220, 00c454e0 and 00c45590 concerned new reachable copies. The staged list and callback changes leave the existing helper bodies intact. The precheck found no NEQ or NEQ_AMBIG on any of the 20 new objects. The three NOREAD reports are also present on their HEAD objects. Six vtable checks carry identical baseline diagnostics about unrecovered parameter tables. See the comparison in logs/preproofvt.log. The g31 and g32 naming holds are addressed with the typed list owner and explicit template elements. A scan of 491 outside candidate objects found no definitions or references to any of the 13 proposed methods. The tracker replay reproduced exactly 20 moves without changing any other record.

## Local landing gate

`KIT_CX_D9_AMBIENTLISTS_2_GATES_PASS`

All 20 owners passed. No old binder remained. Step 6b read 3,132 candidates, compiled 2,766 landed objects, found no clashes and found no other definition of the new names. Step 7 proved whole-object equality for six rows and leaf equality for fourteen. The owner link succeeded with no duplicate definitions. The comparison link at HEAD logged eight LNK2005 or LNK1169 lines. The final tracker reported 20 expected moves, 20 actual moves, zero outside gains and no entries added to the signature queue. The complete log is in logs/gate.log.

## Landing

Queue subject: `land: Name ambient event, resource, trigger and channel lists (Codex kit CX_D9_AmbientLists_2)`

Body: Use the typed list interface and the retail vtable slots for transfers, traversal and comparisons. Keep the existing unwind records with their parents.
