// CDynamicObjectHeap<56,16>::Alloc(long debug_check_size) -- take the first entry of the free list; an empty heap grows first, or gives 0 when it may not grow
// Leaf: ?Alloc@?$CDynamicObjectHeap@$0DI@$0BA@@@QAEPAXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B49660, 46 bytes, thiscall, `ret 4` (the argument is not used). Callee: CreateMoreBlocks 0x00B49010.
// Identity (proven): it tests AllowHeapToGrow at +0x39C; FableWin.pdb and Ego_r.pdb name it. No direct caller: the operator new of the class expands it.
#include "../src/compiled/00/b4/CDynamicObjectHeap5616_CDynamicObjectHeap_00b48d80.cpp"
