// std::vector<unsigned char>::erase(unsigned char*) -- STLport single-element erase for a vector of bytes: shifts the tail down over the erased slot (trivial memmove copy) unless it was the last one, drops the finish pointer by one element and returns the position
// Leaf: ?erase@?$vector@_NV?$allocator@_N@std@@@std@@QAEPA_NPA_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0053C7EF, length 34 bytes. Caller: 0x0053B400 (the 4-byte twin is 0x00485468).
// Callees: the trivial copy std::__copy_trivial @ 0x00405BA0 (`__fastcall` first/last in ecx/edx, the
// destination on the stack; memmove + returns the end; manifest "Std_Move_Backward").
// Label: the catalog name "CThreadedFile::FinishAndGetFileHandle" is propagated; the body is the STLport
// `vector<unsigned char>::erase(iterator)` (_M_start +0, _M_finish +4, _M_end_of_storage +8).
// Shape: `pos + 1 != end()` compares the incremented position against the finish pointer read first, the
// copy reuses both registers as its fastcall arguments, `--_M_finish` is a `dec [esi+4]` and the
// position comes back in eax.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
template bool* std::vector<bool>::erase(bool*);
