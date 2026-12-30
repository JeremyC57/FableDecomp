// PKCTRAllocator::FreeAndClear(PKCTRRedblackNode**) -- frees the node with slot 0 of the allocator and clears the caller's pointer.
// Leaf: ?FreeAndClear@PKCTRAllocator@@QAEXPAPAUPKCTRRedblackNode@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C19610.
// TU: PKCTRRedblackTree::Remove 0x00C19340 needs this body in sight (it keeps a local in a register), so both stand in its file, which is included below
//   with no code of its own (Option S).
#include "../src/compiled/00/c1/PKCTRRedblackTree_RemoveValue_00c19340.cpp"
