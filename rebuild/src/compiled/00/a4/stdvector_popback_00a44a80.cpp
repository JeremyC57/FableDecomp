// std::vector<CSuspendableProcessMicrothread*>::pop_back() -- drop the top entry of the scheduler's process stack (--finish)
// Leaf: ?pop_back@?$vector@PAVCSuspendableProcessMicrothread@@V?$allocator@PAVCSuspendableProcessMicrothread@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A44A80, 5 bytes, thiscall.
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
template void std::vector<CSuspendableProcessMicrothread*>::pop_back();
