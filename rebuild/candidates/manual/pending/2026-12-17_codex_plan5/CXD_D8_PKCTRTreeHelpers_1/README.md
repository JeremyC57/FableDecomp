# CXD_D8_PKCTRTreeHelpers_1

Base: e93d723b189456782dec0ed8fb84b1af8589651d

The pending checker accepted these thirteen decisions. The stock header check rejected all thirteen proposed local models before compilation because the shared libpk/PKCTRRedblackTree.h declaration is available. These rows are decisions only. They have no source edits or passing landing gate claim.

## Integration

Use the shared 40-byte tree declaration and the 20-byte node. The implementation string is at 012b2e98. The virtuals are slots 7 through 13 of 012b2f0c, with opaque comparison context for slots 7 and 8. Add the helper declarations to the shared model only after coordinating the existing users. Keep the public helper access recorded by the landed binders.

- Pair 00c18d50 with 00c19110, 00c18d90 with 00c190f0, and 00c18df0 with 00c19130. The recursive self-relocations and external callers must agree. The second pair includes 00c18d90, previously unlisted in the kit roster and part of the Codex assignment.
- The definer check found that 00c18c00 already emits both new rotation symbols. The 00c18b20 insertion fixup also defines the two helpers under older spellings. Resolve the strong definitions in the caller translation units together with the rotation homes. The declarations alone do not establish object equivalence.
- The virtuals already referenced in 00c19250 need the public signatures from PKCTRRedblackTree.h. Coordinate these with the separate Add and Remove owners in CX_D8_PKCTROperations_1.

## Evidence

- **00c18a80**  `public: void __thiscall PKCTRRedblackTree::RotateLeft(struct PKCTRRedblackNode *)`  
  Promotes the right child and repairs parent links. The existing relocation table uses this spelling. The tree layout follows libpk/PKCTRRedblackTree.h.
- **00c18ad0**  `public: void __thiscall PKCTRRedblackTree::RotateRight(struct PKCTRRedblackNode *)`  
  Promotes the left child and repairs parent links. The existing relocation table uses this spelling. The tree layout follows libpk/PKCTRRedblackTree.h.
- **00c18b20**  `public: void __thiscall PKCTRRedblackTree::InsertFixup(struct PKCTRRedblackNode *)`  
  Repairs colours and rotates after insertion at 00c18e20. The existing relocation table uses this spelling. The tree layout follows libpk/PKCTRRedblackTree.h.
- **00c18d50**  `public: void __thiscall PKCTRRedblackTree::VisitInOrder(struct PKCTRRedblackNode *, class PKCTRVisitor *)`  
  Recurses left, visits the key at +0x10 and continues right. Called by 00c19110. The tree layout follows libpk/PKCTRRedblackTree.h.
- **00c18d90**  `public: void * __thiscall PKCTRRedblackTree::FindNth(struct PKCTRRedblackNode *, long, long *)`  
  Walks the tree in order and compares the running index. Called by 00c190f0. The tree layout follows libpk/PKCTRRedblackTree.h.
- **00c18df0**  `public: void __thiscall PKCTRRedblackTree::CountNodes(struct PKCTRRedblackNode *, long *)`  
  Increments the caller counter once per non-sentinel node. Called by 00c19130. The tree layout follows libpk/PKCTRRedblackTree.h.
- **00c19010**  `public: virtual void * __thiscall PKCTRRedblackTree::FindByKey(void *, void const *)`  
  Slot 8 at 012b2f0c. Searches by the key comparison pair in slots 2 and 3. The declaration follows libpk/PKCTRList.h.
- **00c19080**  `public: virtual void * __thiscall PKCTRRedblackTree::Find(void *, void const *)`  
  Slot 7 at 012b2f0c. Searches by the value comparison pair in slots 0 and 1. The declaration follows libpk/PKCTRList.h.
- **00c190f0**  `public: virtual void * __thiscall PKCTRRedblackTree::GetItemByIndex(long)`  
  Slot 9 at 012b2f0c. Starts FindNth at the root with a zero counter. The declaration follows libpk/PKCTRList.h.
- **00c19110**  `public: virtual void __thiscall PKCTRRedblackTree::ForEach(void *)`  
  Slot 13 at 012b2f0c. Calls VisitInOrder from the root. The declaration follows libpk/PKCTRList.h.
- **00c19130**  `public: virtual long __thiscall PKCTRRedblackTree::GetCount(void)`  
  Slot 10 at 012b2f0c. Counts all nodes from the root at +0x20. The declaration follows libpk/PKCTRList.h.
- **00c19150**  `public: virtual void * __thiscall PKCTRRedblackTree::GetFirst(void)`  
  Slot 11 at 012b2f0c. Follows left links to the minimum. The declaration follows libpk/PKCTRList.h.
- **00c19180**  `public: virtual void * __thiscall PKCTRRedblackTree::GetLast(void)`  
  Slot 12 at 012b2f0c. Follows right links to the maximum. The declaration follows libpk/PKCTRList.h.
