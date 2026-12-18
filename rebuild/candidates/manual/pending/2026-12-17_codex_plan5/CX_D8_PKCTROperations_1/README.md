# CX_D8_PKCTROperations_1

Base: e93d723b189456782dec0ed8fb84b1af8589651d

## Scope and evidence

The array and tree implement the same slot sequence in libpk/PKCTRList.h. The retail tables at 012b4e80 and 012b2f0c confirm each virtual slot below. The file strings at 012b4e4c and 012b2e98 identify the implementations. These are descriptive names. Slots 5 through 8 take the opaque comparator argument declared by the common container interface. Each implementation uses its existing comparator internally. The private comparison helpers and their local copies keep their current names and bodies.

The initial AudioStorage review called 00c19640 FreeSoundBlock and 00c19650 CSoundBlockAllocator::AllocateBlock based on the delete call and the 20-byte allocation. The retail pointers at 012b2f60 and 012b2f64 select these exact two functions. The allocator in PKCTRRedblackTree_AddValue_00c18e20.cpp, lines 53–57, declares Free and Allocate at these slots. The node passed to the allocator occupies 20 bytes. The Free declaration also occurs in the removal path at 00c19340. This identifies both as virtual PKCTRAllocator methods. Neither preliminary spelling was submitted.

| Address | Name | Evidence |
| --- | --- | --- |
| 00c18e20 | `PKCTRRedblackTree::Add` | Slot 5 at 012b2f0c. Inserts a new value at its sorted position. The declaration follows libpk/PKCTRList.h. |
| 00c19340 | `PKCTRRedblackTree::Remove` | Slot 6 at 012b2f0c. Searches by value and removes the matching entry. The declaration follows libpk/PKCTRList.h. |
| 00c19640 | `PKCTRAllocator::Free` | Slot 0 at 012b2f60. Deletes the supplied block. The allocator in 00c18e20 and 00c19340 declares this slot. |
| 00c19650 | `PKCTRAllocator::Allocate` | Slot 1 at 012b2f60. Allocates 20 bytes, the size of one tree node. The allocator in 00c18e20 declares this slot. |
| 00c322e0 | `PKCTRArray::Remove` | Slot 6 at 012b4e80. Searches by value and removes the matching entry. The declaration follows libpk/PKCTRList.h. |
| 00c32470 | `PKCTRArray::Find` | Slot 7 at 012b4e80. Searches by the value comparison pair in slots 0 and 1. The declaration follows libpk/PKCTRList.h. |
| 00c324b0 | `PKCTRArray::FindByKey` | Slot 8 at 012b4e80. Searches by the key comparison pair in slots 2 and 3. The declaration follows libpk/PKCTRList.h. |
| 00c32cd0 | `PKCTRArray::Add` | Slot 5 at 012b4e80. Inserts a new value at its sorted position. The declaration follows libpk/PKCTRList.h. |

| Unwind | Parent |
| --- | --- |
| 01212080 | 00c18e20 |
| 01212088 | 00c18e20 |
| 012120c6 | 00c19340 |
| 012141e0 | 00c322e0 |
| 012141e8 | 00c322e0 |
| 012142a2 | 00c32cd0 |
| 012142aa | 00c32cd0 |
| 012142b2 | 00c32cd0 |

## Header claims

None. The two shared rows 00c19340 and 00c322e0 have no competing pending claim, decision or recent landing.

## Unlisted rows

01212080, 01212088, 012120c6, 012141e0, 012141e8, 012142a2, 012142aa, 012142b2. Each is in the Codex assignment. The pending file lists and other lane assignments contain no competing claim.

## Scope after header review

The stock header check rejected thirteen proposed local PKCTRRedblackTree models before compilation because libpk/PKCTRRedblackTree.h is available. Those addresses are separate decisions only. This kit keeps only the eight parents that passed the header check and their eight unwind records. The four existing HDR_AS_HEAD rows introduce no additional warning.

## Checks

The stock landing gate ended in `KIT_CX_D8_PKCTROPERATIONS_1_GATES_PASS` on the base above.

- All 8 naming decisions passed the pending ledger and reservation checks. All 16 owners passed behavior tests, with 0 MATCH and 16 RELOCATION_MATCH grades. Every row used strict leaf grading. 12 rows used strict headers and 4 retained the header policy at HEAD.
- The gate verified 4 whole objects under the rename map and 12 leaf comparisons. PROOF.tsv records the per-row results.
- The include, assembly policy and placeholder checks passed. No new header warning appeared. No header changed, so header equivalence was unnecessary.
- The pick-any census recorded 11 equal copies, 43 entries without mapped addresses and zero gained differing copies. No owner object defined a vtable. The before and after vtable reports were identical.
- The residual binder and orphan checks passed. The gate found no strong-definition clash or new duplicate at link time. The gate found no new multi-target relocation symbol. The eight parent spellings have no changed relocation targets. TABLE_CHANGES.tsv is empty.
- The tracker reproduced all 16 expected changes, 8 from standin to agree_descriptive, 8 from standin to agree_std. No record entered a split status.

LEFT.tsv records the constructor-dependent vtable, the destructor rejected by the ledger, and the resize call whose receiver belongs to another lane.

## Landing

Queue subject: `land: Name libpk tree and array operations (Codex kit CX_D8_PKCTROperations_1)`

Body: Apply the common container slots to the two implementations. Name the add and remove slots, two array searches, the allocator operations and their eight unwind records. All 16 rows pass the landing gate. The kit leaves shared headers unchanged.
