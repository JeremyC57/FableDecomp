# CXD_D8_SoundEventLists_1

Base: facaa7c9690491b1b445ba6164a25c54ad4b69f7

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 26 proposed names. No earlier source patch is included.

The following previous self names are excluded. Their prior evidence is retained here only to explain the hold. Do not apply them from these notes.

- 00c25c60 (g19). The old group still emitted placeholder identities. Resolve the whole listening-list class and its operators before a new port.

**Changed proposals**

- 00c24760. The current target differs from the previous g19 leaf. The type or signature changed. The supporting evidence is listed below. Recheck all callers before implementation.
- 00c24780. The current target differs from the previous g19 leaf. The type or signature changed. The supporting evidence is listed below. Recheck all callers before implementation.
- 00c247a0. The current target differs from the previous g19 leaf. The type or signature changed. The supporting evidence is listed below. Recheck all callers before implementation.
- 00c247c0. The current target differs from the previous g19 leaf. The type or signature changed. The supporting evidence is listed below. Recheck all callers before implementation.

## Original review

## Scope

The event lists and sample reference comparisons account for 37 records. The pending check accepted 27 decisions against 47 ledger lines, covering 23 split_unknown and four standin addresses. The reservation check returned RESERVED_OK. Ten exception cleanups inherit their parent spellings under RP-1. No staged changes or header claims.

The names follow the typed transfer methods at 00c24de0, 00c24f40, 00c24570, 00c246d0 and 00c24830. The aggregate layout of libpk/CSoundEventSet.h places the priority list at +138h, +168h and +198h, all using the same table. The constructor at 00c222d0 supplies separate node pools. The concrete event lists share the traversal at 00c24480. The sound controls and entries use 00c243d0 and 00c24940 respectively.

## Listening event key

The four comparators at 00c24760 through 00c247c0 occupy slots 0 through 3 of both listening tables. They compare the member at +18h, identified by the CSoundEvent offset assertion in libpk/CSoundEventGroup.h as CSampleRef. libpk/CSoundEventList.h uses a CSampleRef key. The four-word reference and the existing GetSample declaration under FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33 in libpk/CSampleRef.h support the three decisions at 00c25c60, 00c25ce0 and 00c25d50. Keep the two-word SEventKey from libpk/CSoundEventStartParams.h separate.

The comparator signature follows the shared list's const int methods taking two const void pointers. The free operators use two const references in registers and return bool. An isolated VC71 declaration probe verified the manglings. The old g19 attempt moved between placeholder owners. These decisions use CListeningEventList, CSoundEvent and CSampleRef throughout.

## Retail ownership evidence

| Concrete list | Set member | Concrete table | Intermediate table | Item table | Constructor | Destructor | Base destructor | Constructor and destructor cleanups |
|---|---|---|---|---|---|---|---|---|
| CSoundControlList | +0d8h | 012b3f10 | 012b3c40 | 012b3978 | 00c252d0 | 00c25320 | 00c243c0 | 012130f0, 01213110 |
| CEventSampleList | +108h | 012b3f58 | 012b3c88 | 012b39b8 | 00c25370 | 00c253c0 | 00c24470 | 01213130, 01213150 |
| CEventPriorityList | +138h | 012b3ac8 | 012b3cd0 | 012b39b8 | 00c25410 | 00c24520 | 00c22eb0 | 01213170, 01212ff0 |
| CListeningEventList | +1c8h | 012b3b10 | 012b3d18 | 012b39b8 | 00c25460 | 00c24680 | 00c22ec0 | 01213190, 01213010 |
| CSoundEventEntryQueue | +228h | 012b3b58 | 012b3d60 | 012b39f8 | 00c254b0 | 00c247e0 | 00c22ed0 | 012131b0, 01213030 |

I compared all three retail tables in each row. All share slots 5 through 15. The concrete and intermediate tables additionally share the four comparators and slot 16. Both have their own slot 4 deleting wrappers. The relative call at +3 in each wrapper targets the corresponding destructor above. Both cleanup branches at +3 target the same intermediate destructor. The item table has a third deleting wrapper reaching a separate destructor. The duplicate seven-byte bodies that restore 012b1ab0 therefore have distinct roles. The proposed Base suffix identifies the intermediate owner. Its additional comparators distinguish it from the shared PKCTRList item type.

Each concrete constructor installs its table at function offset +30h and calls 00c194f0 at +36h. libpk/PKCTRRedblackTree.h gives the argument as PKCTRAllocator*. Each concrete destructor restores the table and tears down the tree at +8. The first cleanup in each row belongs to the constructor and the second belongs to the destructor.

## Application boundary

The old T destructor spelling has 175 homes across multiple lanes. The set teardown at 00c22520 is a TRUTH row and the deleting wrappers include parked rows. Coordinate these names with the set constructor, the teardown and the other CSoundEventSet list decisions. No new virtual declaration or table is emitted here. Recheck the shared header, all callers, deleting wrappers and emitted copies at application.

## Additional address references

- 00c24780  `?IsLess@CListeningEventList@@UBEHPBX0@Z`  
  one-source:libpk/CSoundEventGroup.h at +18h and 012b3b10. Slot 1 at 012b3b10 and 012b3d18 passes both event +18h CSampleRef members to the strict ordering at 00c25d50.
- 00c247a0  `?IsKeyEqual@CListeningEventList@@UBEHPBX0@Z`  
  one-source:libpk/CSoundEventGroup.h at +18h and 012b3b10. Slot 2 at 012b3b10 and 012b3d18 compares an external key to the second event's CSampleRef at +18h via 00c25ce0.
