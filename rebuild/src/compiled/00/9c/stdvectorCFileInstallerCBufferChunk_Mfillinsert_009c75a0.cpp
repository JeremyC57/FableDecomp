// std::vector<CFileInstaller::CBufferChunk>::_M_fill_insert(CFileInstaller::CBufferChunk* position, unsigned int n, const CFileInstaller::CBufferChunk& x) -- STLport insert of n copies of an 8-byte buffer chunk: slide the tail inside the spare capacity, or grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCBufferChunk@CFileInstaller@@V?$allocator@VCBufferChunk@CFileInstaller@@@std@@@std@@QAEXPAVCBufferChunk@CFileInstaller@@IABV34@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C75A0, 274 bytes, thiscall `ret 0Ch`.
// Identity: called by the landed vector<CFileInstaller::CBufferChunk>::resize 0x009C7850 (the CFileInstaller::BufferChunks
//   array behind CFileInstaller::InitBuffers); the frame local's destructor is the landed ~CBufferChunk 0x009C6020.
//   Catalog label "std::vector_resize_8byte" is descriptive.
// Callees (the /Gr TU's `__fastcall` STLport helpers): __uninitialized_copy(first, last, result, const __false_type&)
//   0x009C6510 (twice, `ret 8`), __copy_backward_ptrs(first, last, result, const __false_type&) 0x009C6540 (`ret 8`),
//   uninitialized_fill_n(first, n, x) 0x009C6570 (`ret 4`: the tag helper inlined into the wrapper), fill(first, last,
//   val) 0x009C5EC0 (`ret 4`), _M_insert_overflow 0x009C73E0 (thiscall, atend defaulted false: `push 0`),
//   ~CBufferChunk 0x009C6020.
// Shape: the 0x0098D360 STLport `_M_fill_insert` model; `__x_copy` (two dword moves, the implicit copy) is the only
//   frame local and is destroyed after the shared fill tail; `__elems_after` is homed in the dead `__x` slot.
// Flags: /Gr
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CFileInstaller.h"

template void std::vector<CFileInstaller::CBufferChunk>::_M_fill_insert(CFileInstaller::CBufferChunk*, unsigned int, const CFileInstaller::CBufferChunk&);
