// CDynamicObjectHeap<72,16>::Alloc(long debug_check_size) -- take the first entry of the free list; an empty heap grows first, or gives 0 when it may not grow
// Leaf: ?Alloc@?$CDynamicObjectHeap@$0EI@$0BA@@@QAEPAXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B49610, 46 bytes, thiscall, `ret 4` (the argument is not used). Callee: CreateMoreBlocks 0x00B48F90.
// Identity (proven): it tests AllowHeapToGrow at +0x49C; FableWin.pdb and Ego_r.pdb name it. No direct caller: the operator new of the class expands it.
#include "../src/compiled/00/b4/CDynamicObjectHeap7216_CDynamicObjectHeap_00b48cb0.cpp"
