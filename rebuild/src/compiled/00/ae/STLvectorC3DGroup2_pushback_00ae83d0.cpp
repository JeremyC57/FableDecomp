// std::vector<C3DGroup2>::push_back(const C3DGroup2& x) -- append one 16-byte skinning group (CArray<C3DGroup2>): copy-construct it at the finish pointer, or grow into a size + max(size, 1) block (the inlined _M_insert_overflow) when the storage is full
// Leaf: ?push_back@?$vector@VC3DGroup2@@V?$allocator@VC3DGroup2@@@std@@@std@@QAEXABVC3DGroup2@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE83D0, 187 bytes, __fastcall `ret 4`.
// Callers: CParticleProgram::AddGroup 0x00AE37D0 (landed), CArray<C3DGroup2>::push_back() 0x00AE8490, the program
//   loader 0x00AE39BF.
// Callees: vector<C3DVertexBlend2> copy ctor 0x00AE5D80 (the group's VertexBlends), malloc 0x00BFEA0E (allocator::allocate),
//   __uninitialized_copy 0x00AE7480 (landed), _M_clear 0x00AE7FA0 (destroy the old groups, free the block).
// Layout: retail CArray<T> is an STLport vector {_M_start, _M_finish, _M_end_of_storage}; C3DGroup2 is {long BoneIndex,
//   CArray<C3DVertexBlend2> VertexBlends} = 16 bytes with the implicit copy constructor (the word, then the CArray copy).
// Label: catalog "Vector_PushBackExpand" is descriptive.
// Shape: the shared STLport 4.6 vector's push_back; its _M_insert_overflow (0x00AE81F0 is the out-of-line copy) is expanded here, the growth copy
//   0x00AE7480 stays a call, whose tag is homed on the x argument slot.
// Pick-any: ??0?$CArray@VC3DVertexBlend2@@@@QAE@ABV0@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00AE7480's copy; the implicit copy constructor of the shared CArray.h, expanded in place.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY             // 0x00AE5D80
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY                    // 0x00AE7480
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N                  // 0x00AE74C0
#define FABLE_RETAIL_C3DGROUP2
#include "stlport/fable_containers.h"
#include "engine/C3DGroup2.h"
template void std::vector<C3DGroup2>::push_back(const C3DGroup2&);
