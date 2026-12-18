# CXD_C8_BankIndexes_1

Base: ba029e26313eaf0b70acb744ba082ee798e1d442

## Scope

The two maps and the CBankProcessor constructor account for 25 rows. The pending check accepted 15 decisions against 35 ledger lines. Ten unwind rows inherit their parent spelling under RP-1. The reservation check returned RESERVED_OK. No staged files or header changes.

## Ownership

At 00c2e0c0 the processor constructs its driver and sample maps after storing CBankData, CScriptHost and CLoadLog. The caller 00c16ce0 and libpk/CBankProcessor.h establish the struct tag for CBankData. The processor uses the no-argument CDriverMap and CSampleMap constructors. Each initializes its tree with a null allocator. Each outer destructor drains its entries via slots 11 and 8 before resetting the index table and destroying the tree.

| Member | Outer constructor and destructor | Index constructor and destructor | Table | Slot 4 | Slot 17 |
|---|---|---|---|---|---|
| +0ch driver | 00c3abf0, 00c3ac40 | 00c3aff0, 00c3b040 | 012b5578 | 00c3b090 | 00c3af20 |
| +3ch sample | 00c3b180, 00c3b1d0 | 00c3b580, 00c3b5d0 | 012b5650 | 00c3b620 | 00c3b4b0 |

The index constructors pass an explicit PKCTRAllocator to the tree at +8. Both slot 4 wrappers call their corresponding tree-only destructor at +3. These distinct teardown paths support the proposed outer and index owner names. No additional outer table is assumed. CSampleIndexMap::Add at 00c3b0e0 and the driver GetCount at 00c3adb0 anchor the index and node vocabulary.

## Application boundary

The D4 deleting wrappers are parked. Coordinate the shared header, list bases and processor cleanup at 00c2e140 with their owners before applying these decisions. Reconcile the generic index node declaration with its typed consumers.

Carry 01214d30 with 00c3aff0, 01214d50 with 00c3b040, 01214d70 with 00c3abf0 and both 01214d82 and 01214d8a with 00c3ac40. Carry 01214dc0 with 00c3b580, 01214de0 with 00c3b5d0, 01214e00 with 00c3b180 and both 01214e12 and 01214e1a with 00c3b1d0.

## Additional address references

- 00c3ab30  `??0SDriverIndexNode@@QAE@PAXK@Z`  
  one-source:libpk/CBankProcessor.h and 00c2e0c0 driver and sample maps. The 00c3ab50 Add path allocates this eight-byte pair with a pointer at +0 and the driver index at +4. The landed GetCount at 00c3adb0 names SDriverIndexNode.
- 00c3ab50  `?Add@CDriverIndexMap@@QAEXPAVCLoadLog@@PAXK@Z`  
  one-source:libpk/CBankProcessor.h and 00c2e0c0 driver and sample maps. CBankProcessor::AddDriver at 00c2e2b0 calls this on the +0ch driver index. Slot 17 checks for duplicates. The 00c3ab30 constructor creates the node for slot 9. This follows CSampleIndexMap::Add at 00c3b0e0.
- 00c3abd0  `?Get@CDriverIndexMap@@QAEPAXK@Z`  
  one-source:libpk/CBankProcessor.h and 00c2e0c0 driver and sample maps. Both 00c2e5a0 and 00c2e610 use the driver map. Slot 17 finds the driver index node by number. The lookup returns its first pointer or null. Keep the shared header's void pointer return.
- 00c3b160  `?Get@CSampleIndexMap@@QAEPAXK@Z`  
  one-source:libpk/CBankProcessor.h and 00c2e0c0 driver and sample maps. The sample map's slot 17 at 012b5650 is 00c3b4b0. The method returns the first word of the SSampleIndexNode or null, complementing the existing CSampleIndexMap::Add at 00c3b0e0.
