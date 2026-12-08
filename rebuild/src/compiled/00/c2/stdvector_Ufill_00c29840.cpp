// std::vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Ufill(CHandleInfo* _Ptr, unsigned int _Count, const CHandleInfo& _Val) -- VC7.1
//   Dinkumware vector helper (protected): copy-construct _Count copies of _Val into raw storage at _Ptr through the allocator and return
//   _Ptr + _Count
// Leaf: ?_Ufill@?$vector@VCHandleInfo@PKCHandleBasedMemoryPool@@V?$allocator@VCHandleInfo@PKCHandleBasedMemoryPool@@@std@@@std@@IAEPAVCHandleInfo@PKCHandleBasedMemoryPool@@PAV34@IABV34@@Z
// Flags: /EHsc /Gr
// Toolset: rtm-vs2003 (the genuine VS .NET 2003 Vc7/include set, SHA-1 tools/decomp_pipeline/libsig/vs2003_include.sha1); the lane
//   default's WinDDK 3790.1830 <vector> has another _Ufill (iterator-based, no _Uninitialized_fill_n).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C29840, 38 bytes, thiscall `ret 0Ch` (libpk middleware: Dinkumware STL in namespace std).
// Callees: std::_Uninit_fill_n(_First, _Count, _Val, _Al, _Nonscalar_ptr_iterator_tag) 0x00C294B0 (landed; __fastcall under /Gr:
//   _First ecx, _Count edx, the rest on the stack).
// Identity: genuine VS 2003 <vector>: `pointer _Ufill(pointer _Ptr, size_type _Count, const _Ty& _Val) {
//   _Uninitialized_fill_n(_Ptr, _Count, _Val, this->_Alval); return (_Ptr + _Count); }` (protected, IAE); the 0x00C298D0 object built
//   on the same headers calls this spelling where retail calls 0x00C29840. Ego_r.pdb PKCHandleBasedMemoryPool::CHandleInfo is a 4-byte
//   union of the block header pointer and the free-handle link.
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#include "libpk/PKCHandleBasedMemoryPool.h"

template PKCHandleBasedMemoryPool::CHandleInfo* std::vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Ufill(
    PKCHandleBasedMemoryPool::CHandleInfo*, unsigned int, const PKCHandleBasedMemoryPool::CHandleInfo&);
