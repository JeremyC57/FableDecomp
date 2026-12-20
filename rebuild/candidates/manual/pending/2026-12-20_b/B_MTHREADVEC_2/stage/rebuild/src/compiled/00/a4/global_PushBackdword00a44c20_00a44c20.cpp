// std::vector<CSuspendableProcessMicrothread*>::push_back(const value_type&) -- store at finish when there is room, else
//   _M_insert_overflow 0x00A44B40 for one element at the end
// Leaf: ?push_back@?$vector@PAVCSuspendableProcessMicrothread@@V?$allocator@PAVCSuspendableProcessMicrothread@@@std@@@std@@QAEXABQAVCSuspendableProcessMicrothread@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A44C20, 50 bytes, thiscall, ret 4.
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
template void std::vector<CSuspendableProcessMicrothread*>::push_back(CSuspendableProcessMicrothread* const&);
