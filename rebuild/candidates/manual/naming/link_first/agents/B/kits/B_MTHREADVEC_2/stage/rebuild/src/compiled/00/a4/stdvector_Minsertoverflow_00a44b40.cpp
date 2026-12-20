// std::vector<CSuspendableProcessMicrothread*>::_M_insert_overflow(pos, x, const __true_type&, fill_len, atend) -- STLport POD
//   growth insert: allocate size + max(size, fill_len) elements, memmove the head, write fill_len copies of x, memmove the tail
//   unless atend, free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@PAVCSuspendableProcessMicrothread@@V?$allocator@PAVCSuspendableProcessMicrothread@@@std@@@std@@IAEXPAPAVCSuspendableProcessMicrothread@@ABQAV3@ABU__true_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A44B40, 216 bytes (+ int3 padding), thiscall, ret 14h. Called by push_back
//   0x00A44C20 (malloc 0x00BFEA0E, memmove 0x00BFEAE6, free 0x00BFEA14 through the header's __malloc_alloc opt-in).
// Identity: STLport 4.6 member of std::vector<CSuspendableProcessMicrothread*>, the type of
//   CSuspendableProcessMicrothread::ProcessStack (engine/CSuspendableProcessMicrothread.h), spelt as its binder
//   CSuspendableProcessMicrothread::RunSuspendableProcess 0x00A44880 binds it (reloc_bindings) and emits it as a pick-any COMDAT
//   of its own. In no PDB name set (DESCRIPTIVE, one-source:caller-binding).
// Shape: the shared header under the binder's opt-ins, explicitly instantiated: this row's pick-any home, comdat_cmp IDENTICAL
//   to the binder's copies.
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_OVERFLOW_SCOPE
#define FABLE_RETAIL_STLP_MICROTHREAD_MALLOC_PASS30
#define FABLE_RETAIL_MICROTHREAD_PROCESS_STACK_PASS30
#define FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27
#include "engine/CSuspendableProcessMicrothread.h"
template void std::vector<CSuspendableProcessMicrothread*>::_M_insert_overflow(CSuspendableProcessMicrothread**, CSuspendableProcessMicrothread* const&, const std::__true_type&, size_t, bool);
