// std::vector<PKCHandleBasedMemoryPool::CHeader*>::_Ufill(first, count, value) -- fill count uninitialised pointers with value and return the first element after them
// Leaf: ?_Ufill@?$vector@PAVCHeader@PKCHandleBasedMemoryPool@@V?$allocator@PAVCHeader@PKCHandleBasedMemoryPool@@@std@@@std@@IAEPAPAVCHeader@PKCHandleBasedMemoryPool@@PAPAV34@IABQAV34@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C29580, 42 bytes, thiscall (this unused).
// Identity: its only caller, _Insert_n of the same vector 0x00C295B0 (calls at 0x00C29698 and 0x00C29732), binds it under this name; _Xlen 0x00C28E50 and
//   0x00C28FC0 are the same vector.
// Flags: /EHsc /Gr /MD
// Toolset: rtm-vs2003 (the genuine VS .NET 2003 Vc7/include set, SHA-1 tools/decomp_pipeline/libsig/vs2003_include.sha1); in the lane
//   default's WinDDK 3790.1830 <vector> the member returns void.
// Shape: libpk uses the Dinkumware std::vector of VC7.1; explicit instantiation of the member, as the landed _Xlen 0x00C28E50.
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#include "libpk/PKCHandleBasedMemoryPool.h"

template PKCHandleBasedMemoryPool::CHeader** std::vector<PKCHandleBasedMemoryPool::CHeader*>::_Ufill(
    PKCHandleBasedMemoryPool::CHeader**, unsigned int, PKCHandleBasedMemoryPool::CHeader* const&);
