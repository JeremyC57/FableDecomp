// std::vector<PKCHandleBasedMemoryPool::CHeader*>::_Xlen() const -- VC7.1 Dinkumware vector's length-overflow thrower (protected):
//   `_THROW(length_error, "vector<T> too long")` from the genuine VS .NET 2003 RTM <vector> (the message becomes a std::string
//   temporary built through the MSVCP71 import, the logic_error base copies it into its _Str)
// Bounds: int3-after-noreturn row, landed against the N+1 span: int3-after-noreturn: every instruction matches (relocations masked); VC7.1 emits the 0xCC after the final `call _CxxThrowException` that the chunk cutter stripped, land against the N+1 span
// Leaf: ?_Xlen@?$vector@PAVCHeader@PKCHandleBasedMemoryPool@@V?$allocator@PAVCHeader@PKCHandleBasedMemoryPool@@@std@@@std@@IBEXXZ
// Flags: /EHsc /Gr /MD
// Toolset: rtm-vs2003 (the genuine VS .NET 2003 Vc7/include set, SHA-1 tools/decomp_pipeline/libsig/vs2003_include.sha1); the lane
//   default's WinDDK 3790.1830 <vector> has no _Xlen.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C28E50, 112 bytes + the int3 after the noreturn call, thiscall (`this` unused),
//   EH-framed (handler 0x01213482).
// Name (DEF60 2026-12-08, run c298; was ?_Xlen@...@QBEXXZ, public, on a row-local Dinkumware model): _Xlen is under protected: in the
//   genuine <vector> (line 882), so the spelling is IBE; the landed caller 0x00C295B0 (_Insert_n) already calls the IBE spelling
//   (reloc_bindings ?_Xlen@...IBEXXZ 00c28e50 00c295b0), so the address had two spellings. Ported onto libpk/PKCHandleBasedMemoryPool.h
//   with its existing FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE opt-in, the twin 0x00C28DC0's form token for token.
// Identity: vector<PKCHandleBasedMemoryPool::CHeader*> -- the defragment block stack: its _Buy @ 0x00C29400 and _Insert_n @ 0x00C295B0
//   (called from push_back @ 0x00C29B30, which PartialDefragment 0x00C28870 calls) are the only callers (retail E8 scan: 0x00C29425,
//   0x00C295FC). libpk uses VC7.1's own Dinkumware STL against the DLL runtime: /MD makes basic_string<char> the MSVCP71 import
//   (0x0143FF98 / 0x0143FFA0) and exception() the MSVCR71 import 0x0143FFF8; the logic_error / length_error vtables 0x012B263C /
//   0x012B2644 and the ThrowInfo 0x0136AA24 are shared with the byte-identical 0x00C13840 / 0x00C138F0.
//   Twin: 0x00C28DC0 (vector<PKCHandleBasedMemoryPool::CHandleInfo>).
// Shape: EH state 0 = the message string, 1 = the exception base built (the logic_error vtable store), back to 0 with the
//   length_error vtable store before the throw; the string temporary lives at esp+0, the 0x28-byte length_error at esp+0x1c.
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#include "libpk/PKCHandleBasedMemoryPool.h"

template void std::vector<PKCHandleBasedMemoryPool::CHeader*>::_Xlen() const;
