// std::vector<CCardDef>::operator=(const vector&) -- STLport 4.6 _vector.c: vector assignment for the card definitions
// Leaf: ??4?$vector@VCCardDef@@V?$allocator@VCCardDef@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EBF32, 234 bytes, thiscall, `ret 4`, compiled for size with a frame pointer; one call, at 0x004EBC9D in CTavernGameCardBaseDef::operator= 0x004EBC16. The element has 0x44 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: _M_allocate_and_copy 0x004EC10F, _M_clear 0x004EC01C, __copy_ptrs 0x004EC03F, __destroy_aux 0x004DA636, _Construct 0x004EC08A.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
#include "engine/CCardDef.h"

template std::vector<CCardDef>& std::vector<CCardDef>::operator=(const std::vector<CCardDef>&);
