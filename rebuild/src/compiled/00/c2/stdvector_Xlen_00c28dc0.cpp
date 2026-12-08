// std::vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Xlen() const -- VC7.1 Dinkumware vector's length-overflow thrower (protected):
//   `_THROW(length_error, "vector<T> too long")` from the genuine VS .NET 2003 RTM <vector> (the message becomes a std::string
//   temporary built through the MSVCP71 import, the logic_error base copies it into its _Str)
// Bounds: int3-after-noreturn row, landed against the N+1 span: int3-after-noreturn: every instruction matches (relocations masked); VC7.1 emits the 0xCC after the final `call _CxxThrowException` that the chunk cutter stripped, land against the N+1 span
// Leaf: ?_Xlen@?$vector@VCHandleInfo@PKCHandleBasedMemoryPool@@V?$allocator@VCHandleInfo@PKCHandleBasedMemoryPool@@@std@@@std@@IBEXXZ
// Flags: /EHsc /Gr /MD
// Toolset: rtm-vs2003 (the genuine VS .NET 2003 Vc7/include set, SHA-1 tools/decomp_pipeline/libsig/vs2003_include.sha1); the lane
//   default's WinDDK 3790.1830 <vector> has no _Xlen.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C28DC0, 112 bytes + the int3 after the noreturn call, thiscall (`this` unused),
//   EH-framed (handler 0x01213462).
// Identity: vector<PKCHandleBasedMemoryPool::CHandleInfo> -- the pool's handle table (+0x43c): its _Buy @ 0x00C293A0 and
//   _Insert_n @ 0x00C298D0 (called from push_back @ 0x00C29C30, which InternalAllocateHandle 0x00C28A80 calls) are the only callers;
//   the 0x00C298D0 object built on the same headers calls this spelling where retail calls 0x00C28DC0. libpk uses VC7.1's own
//   Dinkumware STL against the DLL runtime: /MD (_DLL) makes basic_string<char> the MSVCP71 import (0x0143FF98
//   `basic_string(const char*)`, 0x0143FFA0 `basic_string(const basic_string&)`) and exception() the MSVCR71 import 0x0143FFF8;
//   without /MD the string constructor is compiled inline (105 bytes, NEQ). _Xlen is protected in the genuine <vector> (IBE).
//   Twin: 0x00C28E50 (vector<PKCHandleBasedMemoryPool::CHeader*>).
// Shape: EH state 0 = the message string, 1 = the exception base built (the logic_error vtable store), back to 0 with the
//   length_error vtable store before the throw; the string temporary lives at esp+0, the 0x28-byte length_error at esp+0x1c.
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#include "libpk/PKCHandleBasedMemoryPool.h"

template void std::vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Xlen() const;
