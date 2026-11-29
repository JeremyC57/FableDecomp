// CLoadingMemoryFailureHandler::`scalar deleting destructor'(unsigned int) -- delete the critical section, free the bank list, the inlined CFailedAllocationHandler destructor stores its vtable, flag-tested delete
// Leaf: ??_GCLoadingMemoryFailureHandler@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D8140, 63 bytes (+1 int3 padding), thiscall, `ret 4`; slot 0 of the CLoadingMemoryFailureHandler
//   vtable 0x0129B8C4 (rtti-vtables.tsv); same retail object as 0x009D5EE0 (Ego_r / FableWin object lists: lib_bank_file_async.obj).
// TU (Option S, owner 0x009D5EE0; NF509 item 2, R508-4 sub-shape D-e / R496-1): the owner row's translation unit defines
//   ~CLoadingMemoryFailureHandler (??1CLoadingMemoryFailureHandler@@UAE@XZ, strong) and VC7.1 emits this scalar deleting destructor
//   there with the destructor inlined (pick-any COMDAT, pk EQ at 0x009D8140, NF508 D8); this row's former standalone copy of the same
//   retail TU defined the destructor strongly a second time (LNK4006 once the owner self is respelled), so this row is a thin member
//   that includes the owner below with no code of its own.
#include "../src/compiled/00/9d/CLoadingMemoryFailureHandler_CLoadingMemoryFailureHandler_009d5ee0.cpp"
