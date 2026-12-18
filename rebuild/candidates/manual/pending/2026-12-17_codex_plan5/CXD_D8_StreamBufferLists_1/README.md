# CXD_D8_StreamBufferLists_1

Base: facaa7c9690491b1b445ba6164a25c54ad4b69f7

## Scope

The pooled resource and buffer lists account for 38 records. The pending check accepted 28 decisions against 48 ledger lines, covering 15 split_unknown and 13 standin addresses. The reservation check returned RESERVED_OK. Ten exception cleanups inherit their parent spellings under RP-1. No staged changes or header claims.

The set begins with the pooled resource list. libpk/CSoundEventSet.h identifies its four consecutive CStreamBuffer queues at +258h, +288h, +2b8h and +2e8h under FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33. The aggregate layout gives the concrete table at each offset. All four use 00c24b40 for typed traversal. The resource list uses 00c24320.

The idle queue's first four slots compare the field at +0ch. Its transfer and lookup slots are 00c23010 and 00c23080. The busy queue compares user counts at 00c23220 and uses 00c23170 and 00c231e0. The cached and loading queues use the transfer names at 00c24a30 and 00c232d0. Keep the const void pointer comparison and lookup declarations from the shared list header. The new names replace the stand-in table spellings that caused the earlier g26 rejection at 00c22520.

## Retail ownership evidence

| Concrete list | Set member | Concrete table | Intermediate table | Item table | Constructor | Destructor | Base destructor | Constructor and destructor cleanups |
|---|---|---|---|---|---|---|---|---|
| CPooledResourceList | +000h | 012b3ec8 | 012b3bf8 | 012b3938 | 00c25230 | 00c25280 | 00c24310 | 012130b0, 012130d0 |
| CCachedBufferList | +258h | 012b3ba8 | 012b3da8 | 012b3a38 | 00c25500 | 00c249e0 | 00c22ee0 | 012131d0, 01213070 |
| CIdleBufferList | +288h | 012b3860 | 012b3df0 | 012b3a38 | 00c25550 | 00c22ef0 | 00c227d0 | 012131f0, 01212e40 |
| CBusyBufferList | +2b8h | 012b38a8 | 012b3e38 | 012b3a38 | 00c255a0 | 00c23120 | 00c227e0 | 01213210, 01212e60 |
| CLoadingBufferList | +2e8h | 012b38f0 | 012b3e80 | 012b3a38 | 00c255f0 | 00c23280 | 00c227f0 | 01213230, 01212e80 |

I compared all three retail tables in each row. All share slots 5 through 15. The concrete and intermediate tables additionally share the four comparators and slot 16. Both have their own slot 4 deleting wrappers. The relative call at +3 in each wrapper targets the corresponding destructor above. Both cleanup branches at +3 target the same intermediate destructor. The item table has a third deleting wrapper reaching a separate destructor. The duplicate seven-byte bodies that restore 012b1ab0 therefore have distinct roles. The proposed Base suffix identifies the intermediate owner. Its additional comparators distinguish it from the shared PKCTRList item type.

Each concrete constructor installs its table at function offset +30h and calls 00c194f0 at +36h. libpk/PKCTRRedblackTree.h gives the argument as PKCTRAllocator*. Each concrete destructor restores the table and tears down the tree at +8. The first cleanup in each row belongs to the constructor and the second belongs to the destructor.

## Application boundary

The old T destructor spelling has 175 homes across multiple lanes. The set teardown at 00c22520 is a TRUTH row and the deleting wrappers include parked rows. Coordinate these names with the set constructor, the teardown and the other CSoundEventSet list decisions. No new virtual declaration or table is emitted here. Recheck the shared header, all callers, deleting wrappers and emitted copies at application.

## Additional address references

- 00c230a0  `?IsEqual@CIdleBufferList@@UBEHPBX0@Z`  
  one-source:libpk/CSoundEventSet.h and the stream queue slots. Slot 0 of 012b3860 and 012b3df0 compares both buffer words at +0ch for equality. This is the idle list at set +288h.
- 00c230c0  `?IsLess@CIdleBufferList@@UBEHPBX0@Z`  
  one-source:libpk/CSoundEventSet.h and the stream queue slots. Slot 1 of 012b3860 and 012b3df0 orders two buffers by the unsigned word at +0ch. The shared header defines a const comparator returning int.
- 00c230e0  `?IsKeyEqual@CIdleBufferList@@UBEHPBX0@Z`  
  one-source:libpk/CSoundEventSet.h and the stream queue slots. Slot 2 of 012b3860 and 012b3df0 compares the supplied unsigned key with buffer +0ch for equality.
- 00c23100  `?IsKeyLess@CIdleBufferList@@UBEHPBX0@Z`  
  one-source:libpk/CSoundEventSet.h and the stream queue slots. Slot 3 of 012b3860 and 012b3df0 tests the supplied unsigned key against buffer +0ch for strict ordering.
